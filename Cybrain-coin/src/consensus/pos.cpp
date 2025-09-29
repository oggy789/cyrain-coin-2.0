#include "pos.h"

/**
 * Construct PoS instance.
 */
PoS::PoS(const Config& cfg) : config(cfg) {}

/**
 * Check stake votes: 2/3 majority of valid signatures.
 */
bool PoS::CheckStakeVotes(const std::vector<StakeVote>& votes, const BlockHeader& header) {
    int valid = 0;
    for (const auto& vote : votes)
        if (VerifySignature(vote, header)) ++valid;
    return valid * 3 >= votes.size() * 2; // 2/3 majority
}

/**
 * Verify stake vote signature (stub).
 */
bool PoS::VerifySignature(const StakeVote& vote, const BlockHeader& header) {
    // TODO: Use Falcon/Ed25519 signature verification.
    return true;
}