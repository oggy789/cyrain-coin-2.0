#include "block.h"
#include "../crypto/hash.h"
#include <sstream>
#include <stdexcept>

/**
 * Calculate the block hash using SHA3-256 of header and all txs/votes.
 */
std::string Block::blockHash() const {
    std::ostringstream oss;
    oss << header.version << header.prevBlockHash << header.merkleRoot << header.timestamp
        << header.difficulty << header.nonce << header.stakeTxHash << header.prevStakeHash
        << header.chainID << header.blockHeight << header.blockSalt << governanceData;
    for (const auto& tx : transactions) oss << tx.txHash();
    for (const auto& sv : stakeVotes) oss << sv.voteHash;
    return Crypto::SHA3_256(oss.str());
}

/**
 * Verify that the Merkle root of the transactions is correct.
 * TODO: Implement Merkle tree computation.
 */
bool Block::VerifyMerkleRoot() const {
    // For demo, skip actual computation.
    return true;
}

/**
 * Total work = difficulty * blockHeight.
 * Used in fork selection.
 */
uint64_t Block::TotalWork() const {
    return header.difficulty * header.blockHeight;
}

/**
 * Sum of stake amounts * weight.
 * Used for PoS/fork selection.
 */
uint64_t Block::CumulativeStake() const {
    uint64_t total = 0;
    for (const auto& sv : stakeVotes)
        total += sv.stakeAmount * sv.voteWeight;
    return total;
}