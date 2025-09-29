#include "miner.h"

/**
 * Construct miner.
 */
Miner::Miner() : wallet(nullptr), mining(false) {}

/**
 * Destroy miner, stop mining thread.
 */
Miner::~Miner() { stopMining(); }

/**
 * Set mining wallet.
 */
void Miner::setWallet(Wallet* w) { wallet = w; }

/**
 * Start mining thread.
 */
void Miner::startMining() {
    if (!wallet || mining) return;
    mining = true;
    miningThread = std::thread(&Miner::miningLoop, this);
}

/**
 * Stop mining thread.
 */
void Miner::stopMining() {
    mining = false;
    if (miningThread.joinable()) miningThread.join();
}

/**
 * Refresh miner status (stub).
 */
void Miner::refreshStatus() {}

/**
 * Mining loop (stub).
 */
void Miner::miningLoop() {
    // TODO: Implement mining logic with wallet, PoW, block construction.
}