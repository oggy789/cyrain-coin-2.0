#include <iostream>
#include <string>
#include <thread>
#include "../network/p2p.h"

int main(int argc, char* argv[]) {
    std::cout << "Cybrain-Coin Node Starting..." << std::endl;

    // Optional: allow user to specify listen port and max peers via CLI
    uint16_t listenPort = 9000;
    size_t maxPeers = 60;
    if (argc > 1) listenPort = static_cast<uint16_t>(std::stoi(argv[1]));
    if (argc > 2) maxPeers = static_cast<size_t>(std::stoi(argv[2]));

    // Initialize P2P network (no seeds required)
    P2PNetwork p2p;
    p2p.SetMaxPeers(maxPeers);

    // Set custom listen port if specified
    p2p.listenPort = listenPort;

    if (!p2p.Start()) {
        std::cerr << "Failed to start P2P network." << std::endl;
        return 1;
    }

    std::cout << "Node running on port " << listenPort << ".\n";
    std::cout << "Peer discovery is fully decentralized.\n";
    std::cout << "Press Ctrl+C to exit.\n";

    // Optionally: allow manual peer connect via CLI
    while (true) {
        std::string cmd;
        std::getline(std::cin, cmd);
        if (cmd == "exit" || cmd == "quit") break;
        if (cmd.rfind("connect ", 0) == 0) {
            std::string peer = cmd.substr(8);
            auto pos = peer.find(':');
            if (pos != std::string::npos) {
                std::string host = peer.substr(0, pos);
                uint16_t port = static_cast<uint16_t>(std::stoi(peer.substr(pos + 1)));
                if (p2p.ConnectToPeer(host, port)) {
                    std::cout << "Connected to " << host << ":" << port << std::endl;
                } else {
                    std::cout << "Failed to connect to " << host << ":" << port << std::endl;
                }
            } else {
                std::cout << "Usage: connect <host>:<port>\n";
            }
        }
        if (cmd == "peers") {
            auto peers = p2p.GetPeerList();
            std::cout << "Connected peers:\n";
            for (const auto& peer : peers) std::cout << "  " << peer << "\n";
        }
    }

    p2p.Stop();
    std::cout << "Node stopped.\n";
    return 0;
}