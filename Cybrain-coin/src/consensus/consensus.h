#pragma once
#include "../chain/block.h"
#include "../chain/ledger.h"
#include "pow.h"
#include "pos.h"
#include "adaptive.h"
#include "../config/config.h"

// Adjusted: halving every 4 years -> 210240 blocks (spacing 600s)
static const int64_t SUBSIDY_HALVING_INTERVAL = 210240;

/**
 * ConsensusEngine: Hybrid PoW/PoS/adaptive consensus, fork choice, replay/doublespend protection.
 */
class ConsensusEngine {
public:
    ConsensusEngine(const Config& cfg, ChainLedger& ledger);

    bool ValidateBlock(const Block& block);
    bool ValidateFork(const std::vector<Block>& forkChain);
    std::string ForkResolution(const Block& blockA, const Block& blockB);

    bool CheckTimeWarp(const Block& block, const ChainLedger& ledger);
    bool CheckReplay(const Block& block);
    bool CheckDoubleSpend(const Block& block, const ChainLedger& ledger);

private:
    PoW pow;
    PoS pos;
    AdaptiveConsensus adaptive;
    ChainLedger& ledger;
    Config config;
};
