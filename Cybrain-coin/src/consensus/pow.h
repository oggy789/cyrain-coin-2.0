#pragma once
#include "../chain/block.h"
#include "../config/config.h"

/**
 * PoW: Proof of Work validation, difficulty adjustment.
 */
class PoW {
public:
    PoW(const Config& cfg);

    bool CheckProofOfWork(const BlockHeader& header);
    uint32_t CurrentDifficultyTarget() const;
    void AdjustDifficulty(const ChainLedger& ledger);

private:
    Config config;
    uint32_t difficultyTarget;
};