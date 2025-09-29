#pragma once
#include <vector>
#include <string>
#include <cstdint>
#include "tx.h"

/**
 * BlockHeader represents metadata about a block.
 * Includes PoW/PoS fields, chain ID, salt for anti-replay, and more.
 */
struct BlockHeader {
    uint32_t version;
    std::string prevBlockHash;
    std::string merkleRoot;
    uint64_t timestamp;
    uint32_t difficulty;
    uint64_t nonce; // For PoW
    std::string stakeTxHash; // For PoS
    std::string prevStakeHash;
    uint64_t chainID;
    uint64_t blockHeight;
    std::string blockSalt;
};

struct StakeVote {
    std::string voterPubKey;
    std::string signature;
    uint64_t stakeAmount;
    uint32_t voteWeight;
    uint64_t timestamp;
    std::string voteHash;
};

/**
 * Block: A block is a list of transactions, stake votes, plus governance data.
 * Contains APIs for validation, hashing, Merkle roots, work/stake calculation.
 */
struct Block {
    BlockHeader header;
    std::vector<Transaction> transactions;
    std::vector<StakeVote> stakeVotes;
    std::string governanceData;

    std::string blockHash() const;
    bool VerifyMerkleRoot() const;
    uint64_t TotalWork() const;
    uint64_t CumulativeStake() const;
    // More block-level APIs
};