#pragma once

#include <string>
#include <thread>
#include <mutex>
#include <vector>
#include <unordered_map>
#include <unordered_set>
#include <chrono>

struct PeerInfo {
    std::string host;
    uint16_t port;
    int sockfd;
    std::chrono::steady_clock::time_point lastSeen;
    bool inbound;
};

class P2PNetwork {
public:
    P2PNetwork(const std::string& cfgPath = "");
    ~P2PNetwork();

    bool Start();
    void Stop();

    bool IsRunning() const;
    void SetMaxPeers(size_t m);

    bool ConnectToPeer(const std::string& host, uint16_t port);
    void BroadcastMessage(const std::string& payload);
    void RelayMessage(const std::string& payload);

    std::vector<std::string> GetPeerList() const;

private:
    int CreateListenSocket(uint16_t port);
    void AcceptLoop();
    void PeerRecvLoop(int sockfd, std::string peerEndpoint);
    void PeerSend(int sockfd, const std::string& payload);
    bool SendFramed(int sockfd, const std::string& data);
    bool RecvFramed(int sockfd, std::string &out);

    void AddOrUpdatePeer(const std::string& host, uint16_t port, int sockfd, bool inbound);
    void RemovePeerBySocket(int sockfd);

    int ConnectThroughSocks5(const std::string& proxyHost, uint16_t proxyPort,
                             const std::string& destHost, uint16_t destPort);

    void SendPeerList(int sockfd);

    void SyncPeers();         // No-op for full decentralization
    void TryConnectToSeeds(); // No-op for full decentralization

    void PeriodicMaintenanceLoop();

    std::string configPath;
    int listenSock;
    uint16_t listenPort;
    bool running;
    size_t maxPeers;
    size_t acceptBacklog;

    bool useTor;
    std::string socks5Host;
    uint16_t socks5Port;

    std::thread acceptThread;
    std::thread maintThread;

    mutable std::mutex peersMutex;
    std::unordered_map<std::string, PeerInfo> peers;

    mutable std::mutex seenMutex;
    std::unordered_set<std::string> seenMessages;
};