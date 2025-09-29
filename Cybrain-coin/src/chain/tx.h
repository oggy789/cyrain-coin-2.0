#pragma once
#include <string>
#include <vector>
#include <cstdint>

/**
 * UTXO: Unspent Transaction Output.
 * Contains stealth, ring, zk, asset, commitment info.
 */
struct UTXO {
    std::string id;
    std::string ownerPubKey;
    uint64_t amount;
    std::string stealthPubKey;
    std::vector<std::string> ringDecoys;
    std::string zkProof;
    bool spent;
    std::string assetType;
    std::string commitment;
    uint64_t timelock;
};

/**
 * Transaction: Inputs, outputs, signatures, privacy proofs.
 */
struct Transaction {
    std::vector<UTXO> inputs;
    std::vector<UTXO> outputs;
    std::string signature;
    std::string ringSignature;
    std::vector<std::string> zkProofs;
    std::string memo;
    uint64_t fee;
    std::string txType;

    std::string txHash() const;
    bool VerifySignatures() const;
    bool VerifyRingSignature() const;
    bool VerifyZKProofs() const;
    // More transaction APIs
};