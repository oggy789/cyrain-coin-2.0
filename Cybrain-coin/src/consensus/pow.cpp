#include "pow.h"
#include "../crypto/hash.h"

/**
 * Construct PoW with initial difficulty.
 */
PoW::PoW(const Config& cfg) : config(cfg), difficultyTarget(100000) {}

/**
 * Validate PoW: hash must be < difficulty target.
 */
bool PoW::CheckProofOfWork(const BlockHeader& header) {
    std::string hash = Crypto::SHA3_256(header.prevBlockHash + std::to_string(header.nonce));
    return hash < std::to_string(CurrentDifficultyTarget());
}

/**
 * Return current difficulty.
 */
uint32_t PoW::CurrentDifficultyTarget() const { return difficultyTarget; }

/**
 * Adjust difficulty according to recent block times (stub).
 */
void PoW::AdjustDifficulty(const ChainLedger& ledger) {
    // TODO: Implement dynamic difficulty adjustment.
    difficultyTarget += 1;
}