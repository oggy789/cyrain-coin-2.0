#pragma once
#include <string>
#include <vector>
#include <thread>
#include <mutex>
#include <map>
#include <atomic>
#include <netinet/in.h>
#include <sodium.h>
#include "../chain/block.h"
#include "../chain/tx.h"

/**
 * SecurePeer: Represents a connected peer with TLS-like encryption.
 */
struct SecurePeer {
    std::string ip;
    uint16_t port;
    int sockfd;
    std::string pubkey; // X25519 public key
    std::string sharedSecret;
    bool authenticated;
};

/**
 * Advanced P2PNetwork: Threaded TCP+UDP, encrypted channels, DHT, anti-Sybil.
 */
class AdvancedP2PNetwork {
public:
    AdvancedP2PNetwork(const std::string& configPath);
    ~AdvancedP2PNetwork();

    void start();
    void stop();
    void connectToPeer(const std::string& ip, uint16_t port);
    void broadcastBlock(const Block& block);
    void relayTransaction(const Transaction& tx);

    std::vector<std::string> getPeerList() const;
    void dhtDiscoverPeers();
    void banPeer(const std::string& ip);

    // Secure message handling
    bool sendEncrypted(int sockfd, const std::string& msg, const std::string& sharedSecret);
    bool recvEncrypted(int sockfd, std::string& outMsg, const std::string& sharedSecret);

private:
    void serverThread();
    void handleIncoming(int clientSockfd, const std::string& peerIp);
    bool performHandshake(int sockfd, std::string& outSharedSecret);

    std::vector<SecurePeer> peers;
    std::atomic<bool> running;
    std::thread srvThread;
    std::mutex peerMutex;
    int listenSock;
    uint16_t listenPort;
    std::string nodePrivKey; // X25519
    std::string nodePubKey;  // X25519
};