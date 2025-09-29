#pragma once
#include <thread>
#include <atomic>
#include <string>
#include "../wallet/wallet.h"
#include "../chain/block.h"
#include "../consensus/pow.h"

/**
 * Miner: PoW mining, wallet integration, status.
 */
class Miner {
public:
    Miner();
    ~Miner();

    void setWallet(Wallet* w);
    void startMining();
    void stopMining();
    void refreshStatus();

private:
    void miningLoop();

    Wallet* wallet;
    std::atomic<bool> mining;
    std::thread miningThread;
};