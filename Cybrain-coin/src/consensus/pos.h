#pragma once
#include "../chain/block.h"
#include "../config/config.h"

/**
 * PoS: Proof of Stake validation, signature voting.
 */
class PoS {
public:
    PoS(const Config& cfg);

    bool CheckStakeVotes(const std::vector<StakeVote>& votes, const BlockHeader& header);
    bool VerifySignature(const StakeVote& vote, const BlockHeader& header);

private:
    Config config;
};