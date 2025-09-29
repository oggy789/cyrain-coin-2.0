#include "p2p_secure.h"
#include <arpa/inet.h>
#include <unistd.h>
#include <iostream>
#include <sodium.h>

AdvancedP2PNetwork::AdvancedP2PNetwork(const std::string& configPath)
    : running(false), listenSock(-1), listenPort(9000) {
    // Generate X25519 keys for this node
    unsigned char pk[crypto_kx_PUBLICKEYBYTES], sk[crypto_kx_SECRETKEYBYTES];
    crypto_kx_keypair(pk, sk);
    nodePubKey.assign((char*)pk, crypto_kx_PUBLICKEYBYTES);
    nodePrivKey.assign((char*)sk, crypto_kx_SECRETKEYBYTES);
}

AdvancedP2PNetwork::~AdvancedP2PNetwork() {
    stop();
}

void AdvancedP2PNetwork::start() {
    running = true;
    srvThread = std::thread(&AdvancedP2PNetwork::serverThread, this);
}

void AdvancedP2PNetwork::stop() {
    running = false;
    if (srvThread.joinable()) srvThread.join();
    if (listenSock != -1) close(listenSock);
}

void AdvancedP2PNetwork::serverThread() {
    listenSock = socket(AF_INET, SOCK_STREAM, 0);
    sockaddr_in addr{};
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = INADDR_ANY;
    addr.sin_port = htons(listenPort);
    bind(listenSock, (sockaddr*)&addr, sizeof(addr));
    listen(listenSock, 16);

    while (running) {
        int clientSock = accept(listenSock, nullptr, nullptr);
        if (clientSock > 0) {
            std::thread(&AdvancedP2PNetwork::handleIncoming, this, clientSock, "peer_ip").detach();
        }
    }
}

void AdvancedP2PNetwork::handleIncoming(int clientSockfd, const std::string& peerIp) {
    std::string sharedSecret;
    if (!performHandshake(clientSockfd, sharedSecret)) {
        close(clientSockfd);
        return;
    }
    SecurePeer peer{peerIp, listenPort, clientSockfd, "", sharedSecret, true};
    {
        std::lock_guard<std::mutex> lock(peerMutex);
        peers.push_back(peer);
    }
    // Receive messages
    while (running) {
        std::string msg;
        if (!recvEncrypted(clientSockfd, msg, sharedSecret)) break;
        // Handle block/tx messages...
    }
    close(clientSockfd);
}

void AdvancedP2PNetwork::connectToPeer(const std::string& ip, uint16_t port) {
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    sockaddr_in addr{};
    addr.sin_family = AF_INET;
    addr.sin_port = htons(port);
    inet_pton(AF_INET, ip.c_str(), &addr.sin_addr);
    if (connect(sockfd, (sockaddr*)&addr, sizeof(addr)) == 0) {
        std::string sharedSecret;
        if (performHandshake(sockfd, sharedSecret)) {
            SecurePeer peer{ip, port, sockfd, "", sharedSecret, true};
            std::lock_guard<std::mutex> lock(peerMutex);
            peers.push_back(peer);
        } else {
            close(sockfd);
        }
    }
}

bool AdvancedP2PNetwork::performHandshake(int sockfd, std::string& outSharedSecret) {
    // Send nodePubKey, receive peerPubKey
    unsigned char peerPk[crypto_kx_PUBLICKEYBYTES];
    send(sockfd, nodePubKey.data(), crypto_kx_PUBLICKEYBYTES, 0);
    if (recv(sockfd, peerPk, crypto_kx_PUBLICKEYBYTES, MSG_WAITALL) != crypto_kx_PUBLICKEYBYTES) return false;

    unsigned char rx[crypto_kx_SESSIONKEYBYTES], tx[crypto_kx_SESSIONKEYBYTES];
    if (crypto_kx_client_session_keys(rx, tx, (const unsigned char*)nodePubKey.data(), (const unsigned char*)nodePrivKey.data(), peerPk) != 0)
        return false;
    outSharedSecret.assign((char*)rx, crypto_kx_SESSIONKEYBYTES); // Use receive key as shared secret
    return true;
}

bool AdvancedP2PNetwork::sendEncrypted(int sockfd, const std::string& msg, const std::string& sharedSecret) {
    unsigned char nonce[crypto_aead_chacha20poly1305_NPUBBYTES] = {};
    unsigned char ciphertext[msg.size() + crypto_aead_chacha20poly1305_ABYTES];
    unsigned long long clen;
    crypto_aead_chacha20poly1305_encrypt(ciphertext, &clen,
        (const unsigned char*)msg.data(), msg.size(),
        nullptr, 0, nullptr, nonce, (const unsigned char*)sharedSecret.data());
    return send(sockfd, ciphertext, clen, 0) == clen;
}

bool AdvancedP2PNetwork::recvEncrypted(int sockfd, std::string& outMsg, const std::string& sharedSecret) {
    unsigned char nonce[crypto_aead_chacha20poly1305_NPUBBYTES] = {};
    unsigned char buf[4096];
    ssize_t len = recv(sockfd, buf, sizeof(buf), MSG_WAITALL);
    if (len <= 0) return false;
    unsigned char decrypted[4096];
    unsigned long long dlen;
    if (crypto_aead_chacha20poly1305_decrypt(decrypted, &dlen, nullptr, buf, len, nullptr, 0, nonce, (const unsigned char*)sharedSecret.data()) != 0)
        return false;
    outMsg.assign((char*)decrypted, dlen);
    return true;
}

void AdvancedP2PNetwork::broadcastBlock(const Block& block) {
    // Serialize block, send to all peers
    std::lock_guard<std::mutex> lock(peerMutex);
    for (const auto& peer : peers)
        sendEncrypted(peer.sockfd, "BLOCK:"+block.blockHash(), peer.sharedSecret);
}

void AdvancedP2PNetwork::relayTransaction(const Transaction& tx) {
    std::lock_guard<std::mutex> lock(peerMutex);
    for (const auto& peer : peers)
        sendEncrypted(peer.sockfd, "TX:"+tx.txHash(), peer.sharedSecret);
}

void AdvancedP2PNetwork::dhtDiscoverPeers() {
    // TODO: Implement DHT UDP-based peer discovery as per Kademlia spec
}

void AdvancedP2PNetwork::banPeer(const std::string& ip) {
    std::lock_guard<std::mutex> lock(peerMutex);
    peers.erase(std::remove_if(peers.begin(), peers.end(), [&](const SecurePeer& p) { return p.ip == ip; }), peers.end());
}

std::vector<std::string> AdvancedP2PNetwork::getPeerList() const {
    std::lock_guard<std::mutex> lock(peerMutex);
    std::vector<std::string> out;
    for (const auto& p : peers) out.push_back(p.ip);
    return out;
}