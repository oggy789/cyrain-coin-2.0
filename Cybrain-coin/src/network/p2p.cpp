// Final, fully decentralized P2P implementation (no static seeds, auto peer exchange)

#include "p2p.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <algorithm>
#include <cstring>
#include <netdb.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <fcntl.h>
#include <errno.h>
#include <netinet/in.h>
#include <regex>
#include <jsoncpp/json/json.h>
#include <thread>
#include <mutex>
#include <chrono>
#include <unordered_map>
#include <unordered_set>

static inline std::string makeEndpoint(const std::string& host, uint16_t port) {
    return host + ":" + std::to_string(port);
}

P2PNetwork::P2PNetwork(const std::string& cfgPath)
    : configPath(cfgPath), listenSock(-1), listenPort(9000),
      running(false), maxPeers(60), acceptBacklog(16),
      useTor(false), socks5Host("127.0.0.1"), socks5Port(9050) {
    // Optionally load Tor config (not required for decentralized operation)
    std::string torCfg = (configPath.empty() ? "configs/tor.json" : configPath + "/tor.json");
    std::ifstream fi(torCfg);
    if (fi.is_open()) {
        try {
            std::string content((std::istreambuf_iterator<char>(fi)), std::istreambuf_iterator<char>());
            fi.close();
            Json::Value root;
            Json::CharReaderBuilder b;
            std::string errs;
            std::istringstream s(content);
            if (Json::parseFromStream(b, s, &root, &errs)) {
                if (root.isMember("use_tor")) useTor = root["use_tor"].asBool();
                if (root.isMember("socks5_host")) socks5Host = root["socks5_host"].asString();
                if (root.isMember("socks5_port")) socks5Port = (uint16_t)root["socks5_port"].asUInt();
                if (root.isMember("listen_port")) listenPort = (uint16_t)root["listen_port"].asUInt();
            }
        } catch (...) {}
    }
}

P2PNetwork::~P2PNetwork() {
    Stop();
}

bool P2PNetwork::Start() {
    if (running) return true;

    listenSock = CreateListenSocket(listenPort);
    if (listenSock < 0) {
        std::cerr << "[P2P] Failed to create listen socket on port " << listenPort << "\n";
        return false;
    }

    running = true;
    acceptThread = std::thread(&P2PNetwork::AcceptLoop, this);
    maintThread = std::thread(&P2PNetwork::PeriodicMaintenanceLoop, this);

    std::cout << "[P2P] Started (listen port " << listenPort << "), useTor=" << (useTor ? "true" : "false")
              << ", socks=" << socks5Host << ":" << socks5Port << "\n";
    return true;
}

void P2PNetwork::Stop() {
    if (!running) return;
    running = false;
    if (listenSock >= 0) {
        close(listenSock);
        listenSock = -1;
    }
    if (acceptThread.joinable()) acceptThread.join();
    if (maintThread.joinable()) maintThread.join();

    std::lock_guard<std::mutex> lk(peersMutex);
    for (auto &kv : peers) {
        if (kv.second.sockfd >= 0) close(kv.second.sockfd);
    }
    peers.clear();
    {
        std::lock_guard<std::mutex> lk2(seenMutex);
        seenMessages.clear();
    }
}

int P2PNetwork::CreateListenSocket(uint16_t port) {
    int s = socket(AF_INET, SOCK_STREAM, 0);
    if (s < 0) {
        std::cerr << "[P2P] socket() fail: " << strerror(errno) << "\n";
        return -1;
    }
    int opt = 1;
    setsockopt(s, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));
    struct sockaddr_in srv{};
    srv.sin_family = AF_INET;
    srv.sin_addr.s_addr = htonl(INADDR_ANY); // listen on all interfaces for public connectivity
    srv.sin_port = htons(port);
    if (bind(s, (struct sockaddr*)&srv, sizeof(srv)) < 0) {
        std::cerr << "[P2P] bind() fail: " << strerror(errno) << "\n";
        close(s);
        return -1;
    }
    if (listen(s, acceptBacklog) < 0) {
        std::cerr << "[P2P] listen() fail: " << strerror(errno) << "\n";
        close(s);
        return -1;
    }
    return s;
}

void P2PNetwork::AcceptLoop() {
    while (running && listenSock >= 0) {
        struct sockaddr_in cli{};
        socklen_t len = sizeof(cli);
        int client = accept(listenSock, (struct sockaddr*)&cli, &len);
        if (client < 0) {
            if (!running) break;
            std::this_thread::sleep_for(std::chrono::milliseconds(100));
            continue;
        }
        char hostbuf[INET_ADDRSTRLEN];
        inet_ntop(AF_INET, &cli.sin_addr, hostbuf, sizeof(hostbuf));
        uint16_t port = ntohs(cli.sin_port);
        std::string ep = makeEndpoint(hostbuf, port);
        std::cout << "[P2P] Accepted connection from " << ep << "\n";
        AddOrUpdatePeer(hostbuf, port, client, true);
        std::thread(&P2PNetwork::PeerRecvLoop, this, client, ep).detach();
    }
}

void P2PNetwork::PeerRecvLoop(int sockfd, std::string peerEndpoint) {
    std::string msg;
    while (running && sockfd >= 0) {
        msg.clear();
        bool ok = RecvFramed(sockfd, msg);
        if (!ok) {
            std::cout << "[P2P] Peer " << peerEndpoint << " disconnected\n";
            RemovePeerBySocket(sockfd);
            close(sockfd);
            return;
        }

        {
            std::lock_guard<std::mutex> lk(seenMutex);
            if (seenMessages.find(msg) != seenMessages.end()) continue;
            seenMessages.insert(msg);
            if (seenMessages.size() > 5000) {
                seenMessages.clear();
            }
        }

        // Handle peer list exchange
        if (msg.find("PEERLIST:") == 0) {
            std::string peersStr = msg.substr(9);
            std::istringstream iss(peersStr);
            std::string peer;
            while (std::getline(iss, peer, ',')) {
                auto pos = peer.rfind(':');
                if (pos != std::string::npos) {
                    std::string host = peer.substr(0, pos);
                    uint16_t port = (uint16_t)std::stoi(peer.substr(pos+1));
                    {
                        std::lock_guard<std::mutex> lk(peersMutex);
                        if (peers.find(makeEndpoint(host, port)) == peers.end()) {
                            ConnectToPeer(host, port);
                        }
                    }
                }
            }
            continue;
        }

        std::cout << "[P2P] Received (" << peerEndpoint << ") len=" << msg.size() << "\n";
        // TODO: Deserialize msg and pass to consensus/ledger here.

        // Rebroadcast to other peers
        std::lock_guard<std::mutex> lk(peersMutex);
        for (auto &kv : peers) {
            if (kv.second.sockfd >= 0 && kv.second.sockfd != sockfd) {
                int outfd = kv.second.sockfd;
                std::string copy = msg;
                std::thread([this, outfd, copy]() { this->PeerSend(outfd, copy); }).detach();
            }
        }
    }
}

void P2PNetwork::PeerSend(int sockfd, const std::string& payload) {
    if (sockfd < 0) return;
    if (!SendFramed(sockfd, payload)) {
        std::cout << "[P2P] send failed on sock " << sockfd << "\n";
        RemovePeerBySocket(sockfd);
        close(sockfd);
    }
}

bool P2PNetwork::SendFramed(int sockfd, const std::string& data) {
    uint32_t len = (uint32_t)data.size();
    uint32_t nlen = htonl(len);
    ssize_t w = send(sockfd, &nlen, sizeof(nlen), MSG_NOSIGNAL);
    if (w != (ssize_t)sizeof(nlen)) return false;
    size_t sent = 0;
    const char* buf = data.data();
    while (sent < data.size()) {
        ssize_t s = send(sockfd, buf + sent, data.size() - sent, MSG_NOSIGNAL);
        if (s <= 0) return false;
        sent += (size_t)s;
    }
    return true;
}

bool P2PNetwork::RecvFramed(int sockfd, std::string &out) {
    uint32_t nlen = 0;
    ssize_t r = recv(sockfd, &nlen, sizeof(nlen), 0);
    if (r <= 0) return false;
    if (r != (ssize_t)sizeof(nlen)) {
        ssize_t need = sizeof(nlen) - r;
        char *p = (char*)&nlen;
        p += r;
        ssize_t got = recv(sockfd, p, need, 0);
        if (got <= 0) return false;
    }
    uint32_t len = ntohl(nlen);
    if (len == 0) { out.clear(); return true; }
    out.resize(len);
    size_t recvd = 0;
    char *buf = &out[0];
    while (recvd < len) {
        ssize_t s = recv(sockfd, buf + recvd, len - recvd, 0);
        if (s <= 0) return false;
        recvd += (size_t)s;
    }
    return true;
}

void P2PNetwork::AddOrUpdatePeer(const std::string& host, uint16_t port, int sockfd, bool inbound) {
    std::string key = makeEndpoint(host, port);
    std::lock_guard<std::mutex> lk(peersMutex);
    auto it = peers.find(key);
    if (it == peers.end()) {
        PeerInfo pi;
        pi.host = host;
        pi.port = port;
        pi.sockfd = sockfd;
        pi.lastSeen = std::chrono::steady_clock::now();
        pi.inbound = inbound;
        peers.emplace(key, std::move(pi));
        std::cout << "[P2P] Added peer " << key << " sock=" << sockfd << "\n";
        // Send our peer list to the new peer
        SendPeerList(sockfd);
    } else {
        it->second.sockfd = sockfd;
        it->second.lastSeen = std::chrono::steady_clock::now();
        it->second.inbound = inbound;
    }
}

void P2PNetwork::SendPeerList(int sockfd) {
    std::vector<std::string> peerList = GetPeerList();
    std::ostringstream oss;
    oss << "PEERLIST:";
    for (const auto& peer : peerList) {
        oss << peer << ",";
    }
    PeerSend(sockfd, oss.str());
}

void P2PNetwork::RemovePeerBySocket(int sockfd) {
    std::lock_guard<std::mutex> lk(peersMutex);
    for (auto it = peers.begin(); it != peers.end();) {
        if (it->second.sockfd == sockfd) {
            std::cout << "[P2P] Removing peer " << it->first << "\n";
            if (it->second.sockfd >= 0) close(it->second.sockfd);
            it = peers.erase(it);
        } else ++it;
    }
}

bool P2PNetwork::ConnectToPeer(const std::string& host, uint16_t port) {
    if (peers.size() >= maxPeers) {
        std::cout << "[P2P] max peers reached\n";
        return false;
    }

    bool needsProxy = useTor || (host.size() > 6 && host.substr(host.size()-6) == ".onion");
    int sock = -1;
    if (needsProxy) {
        sock = ConnectThroughSocks5(socks5Host, socks5Port, host, port);
        if (sock < 0) {
            std::cout << "[P2P] proxy connect failed to " << host << ":" << port << "\n";
            return false;
        }
        AddOrUpdatePeer(host, port, sock, false);
        std::string ep = makeEndpoint(host, port);
        std::thread(&P2PNetwork::PeerRecvLoop, this, sock, ep).detach();
        std::cout << "[P2P] Connected (via SOCKS5) to " << ep << "\n";
        return true;
    }

    struct addrinfo hints{}, *res = nullptr;
    hints.ai_family = AF_UNSPEC;
    hints.ai_socktype = SOCK_STREAM;
    std::string portstr = std::to_string(port);
    int rv = getaddrinfo(host.c_str(), portstr.c_str(), &hints, &res);
    if (rv != 0) {
        std::cerr << "[P2P] getaddrinfo(" << host << ") failed: " << gai_strerror(rv) << "\n";
        return false;
    }
    for (struct addrinfo* p = res; p; p = p->ai_next) {
        sock = socket(p->ai_family, p->ai_socktype, p->ai_protocol);
        if (sock < 0) continue;
        if (connect(sock, p->ai_addr, p->ai_addrlen) == 0) {
            char hostbuf[NI_MAXHOST];
            getnameinfo(p->ai_addr, p->ai_addrlen, hostbuf, sizeof(hostbuf), nullptr, 0, NI_NUMERICHOST);
            AddOrUpdatePeer(hostbuf, port, sock, false);
            std::string ep = makeEndpoint(hostbuf, port);
            std::thread(&P2PNetwork::PeerRecvLoop, this, sock, ep).detach();
            freeaddrinfo(res);
            std::cout << "[P2P] Connected to " << ep << "\n";
            return true;
        } else {
            close(sock);
            sock = -1;
        }
    }
    freeaddrinfo(res);
    std::cout << "[P2P] Could not connect to " << host << ":" << port << "\n";
    return false;
}

int P2PNetwork::ConnectThroughSocks5(const std::string& proxyHost, uint16_t proxyPort,
                                     const std::string& destHost, uint16_t destPort) {
    struct addrinfo hints{}, *res = nullptr;
    hints.ai_family = AF_UNSPEC;
    hints.ai_socktype = SOCK_STREAM;
    int rv = getaddrinfo(proxyHost.c_str(), std::to_string(proxyPort).c_str(), &hints, &res);
    if (rv != 0) {
        std::cerr << "[P2P] SOCKS getaddrinfo failed: " << gai_strerror(rv) << "\n";
        return -1;
    }
    int sock = -1;
    for (struct addrinfo* p = res; p; p = p->ai_next) {
        sock = socket(p->ai_family, p->ai_socktype, p->ai_protocol);
        if (sock < 0) continue;
        if (connect(sock, p->ai_addr, p->ai_addrlen) == 0) break;
        close(sock);
        sock = -1;
    }
    freeaddrinfo(res);
    if (sock < 0) {
        std::cerr << "[P2P] Failed to connect to SOCKS5 proxy " << proxyHost << ":" << proxyPort << "\n";
        return -1;
    }

    unsigned char greet[3] = {0x05, 0x01, 0x00};
    if (send(sock, greet, 3, 0) != 3) { close(sock); return -1; }

    unsigned char resp[2];
    ssize_t r = recv(sock, resp, 2, 0);
    if (r != 2 || resp[0] != 0x05 || resp[1] == 0xFF) {
        close(sock); return -1;
    }

    std::vector<unsigned char> req;
    req.push_back(0x05);
    req.push_back(0x01);
    req.push_back(0x00);

    if (destHost.size() > 0 && destHost.back() != '\0') {
        req.push_back(0x03);
        if (destHost.size() > 255) { close(sock); return -1; }
        req.push_back((unsigned char)destHost.size());
        req.insert(req.end(), destHost.begin(), destHost.end());
    } else {
        req.push_back(0x01);
        struct in_addr ina;
        if (inet_aton(destHost.c_str(), &ina) == 0) { close(sock); return -1; }
        unsigned char *p = (unsigned char*)&ina.s_addr;
        req.insert(req.end(), p, p+4);
    }
    unsigned short beport = htons(destPort);
    unsigned char *pp = (unsigned char*)&beport;
    req.push_back(pp[0]);
    req.push_back(pp[1]);

    if (send(sock, req.data(), req.size(), 0) != (ssize_t)req.size()) { close(sock); return -1; }

    unsigned char reply_hdr[4];
    r = recv(sock, reply_hdr, 4, 0);
    if (r != 4) { close(sock); return -1; }
    if (reply_hdr[0] != 0x05 || reply_hdr[1] != 0x00) { close(sock); return -1; }
    unsigned char atyp = reply_hdr[3];
    size_t addrlen = 0;
    if (atyp == 0x01) addrlen = 4;
    else if (atyp == 0x04) addrlen = 16;
    else if (atyp == 0x03) {
        unsigned char al;
        if (recv(sock, &al, 1, 0) != 1) { close(sock); return -1; }
        addrlen = al;
    } else { close(sock); return -1; }
    std::vector<unsigned char> skip(addrlen + 2);
    ssize_t got = 0;
    size_t need = skip.size();
    unsigned char *buf = skip.data();
    while (got < (ssize_t)need) {
        ssize_t rr = recv(sock, buf + got, need - got, 0);
        if (rr <= 0) { close(sock); return -1; }
        got += rr;
    }
    return sock;
}

void P2PNetwork::BroadcastMessage(const std::string& payload) {
    {
        std::lock_guard<std::mutex> lk(seenMutex);
        if (seenMessages.find(payload) != seenMessages.end()) return;
        seenMessages.insert(payload);
    }
    std::lock_guard<std::mutex> lk(peersMutex);
    for (auto &kv : peers) {
        if (kv.second.sockfd >= 0) {
            int sock = kv.second.sockfd;
            std::thread([this, sock, payload]() { this->PeerSend(sock, payload); }).detach();
        }
    }
}

void P2PNetwork::RelayMessage(const std::string& payload) {
    BroadcastMessage(payload);
}

std::vector<std::string> P2PNetwork::GetPeerList() const {
    std::vector<std::string> out;
    std::lock_guard<std::mutex> lk(peersMutex);
    for (auto &kv : peers) out.push_back(kv.first);
    return out;
}

void P2PNetwork::SyncPeers() {
    // No-op: fully decentralized, peer exchange only
}

void P2PNetwork::TryConnectToSeeds() {
    // No-op: fully decentralized, no static seeds
}

bool P2PNetwork::IsRunning() const { return running; }
void P2PNetwork::SetMaxPeers(size_t m) { maxPeers = m; }

void P2PNetwork::PeriodicMaintenanceLoop() {
    while (running) {
        {
            std::lock_guard<std::mutex> lk(peersMutex);
            // prune stale peers older than 30 min
            auto now = std::chrono::steady_clock::now();
            for (auto it = peers.begin(); it != peers.end();) {
                auto elapsed = std::chrono::duration_cast<std::chrono::minutes>(now - it->second.lastSeen);
                if (elapsed.count() > 30) {
                    if (it->second.sockfd >= 0) close(it->second.sockfd);
                    it = peers.erase(it);
                } else ++it;
            }
        }
        std::this_thread::sleep_for(std::chrono::seconds(10));
    }
}