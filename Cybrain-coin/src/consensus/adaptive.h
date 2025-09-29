#pragma once
#include "../chain/block.h"
#include "../config/config.h"

/**
 * AdaptiveConsensus: Adjusts chain parameters dynamically.
 */
class AdaptiveConsensus {
public:
    AdaptiveConsensus(const Config& cfg);

    bool CheckAdaptiveRules(const Block& block);
    void AdjustParameters(const ChainLedger& ledger);

private:
    Config config;
};