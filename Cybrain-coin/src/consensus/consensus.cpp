#include "consensus.h"
#include <ctime>

/**
 * Construct consensus engine.
 */
ConsensusEngine::ConsensusEngine(const Config& cfg, ChainLedger& l)
    : pow(cfg), pos(cfg), adaptive(cfg), ledger(l), config(cfg) {}

/**
 * Validate block according to PoW, PoS, adaptive, replay, doublespend, merkle.
 */
bool ConsensusEngine::ValidateBlock(const Block& block) {
    if (!pow.CheckProofOfWork(block.header)) return false;
    if (!pos.CheckStakeVotes(block.stakeVotes, block.header)) return false;
    if (!adaptive.CheckAdaptiveRules(block)) return false;
    if (!block.VerifyMerkleRoot()) return false;
    if (!CheckDoubleSpend(block, ledger)) return false;
    if (!CheckTimeWarp(block, ledger)) return false;
    if (!CheckReplay(block)) return false;
    return true;
}

/**
 * Validate fork chain (stub).
 */
bool ConsensusEngine::ValidateFork(const std::vector<Block>& forkChain) {
    // TODO: Implement fork chain validation.
    return true;
}

/**
 * Prefer chain with most stake/work, then latest timestamp.
 */
std::string ConsensusEngine::ForkResolution(const Block& blockA, const Block& blockB) {
    if (blockA.CumulativeStake() > blockB.CumulativeStake())
        return blockA.blockHash();
    if (blockB.CumulativeStake() > blockA.CumulativeStake())
        return blockB.blockHash();
    return (blockA.header.timestamp > blockB.header.timestamp) ? blockA.blockHash() : blockB.blockHash();
}

/**
 * Time warp protection: block timestamp must be > median of recent blocks and < now + 1hr.
 */
bool ConsensusEngine::CheckTimeWarp(const Block& block, const ChainLedger& ledger) {
    auto recent = ledger.GetRecentBlocks(10);
    uint64_t median = 0;
    for (const auto& b : recent) median += b.header.timestamp;
    if (!recent.empty()) median /= recent.size();
    return block.header.timestamp > median && block.header.timestamp < std::time(nullptr) + 3600;
}

/**
 * Replay protection: chainID, salt checks.
 */
bool ConsensusEngine::CheckReplay(const Block& block) {
    // TODO: Implement chainID/salt check.
    return true;
}

/**
 * Double spend protection: all tx inputs must be unspent.
 */
bool ConsensusEngine::CheckDoubleSpend(const Block& block, const ChainLedger& ledger) {
    for (const auto& tx : block.transactions)
        for (const auto& in : tx.inputs)
            if (!ledger.IsUTXOUnspent(in.id))
                return false;
    return true;
}