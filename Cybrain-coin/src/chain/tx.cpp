#include "tx.h"
#include "../crypto/hash.h"
#include <sstream>

/**
 * Calculate transaction hash.
 */
std::string Transaction::txHash() const {
    std::ostringstream oss;
    for (const auto& in : inputs) oss << in.id << in.amount << in.ownerPubKey;
    for (const auto& out : outputs) oss << out.id << out.amount << out.ownerPubKey;
    oss << signature << ringSignature << fee << txType << memo;
    for (const auto& zk : zkProofs) oss << zk;
    return Crypto::SHA3_256(oss.str());
}

/**
 * Verify transaction signatures.
 * TODO: Use Ed25519, Falcon, etc.
 */
bool Transaction::VerifySignatures() const {
    // Placeholder
    return true;
}

/**
 * Verify ring signature.
 */
bool Transaction::VerifyRingSignature() const {
    // Placeholder
    return true;
}

/**
 * Verify zero-knowledge proofs.
 */
bool Transaction::VerifyZKProofs() const {
    // Placeholder
    return true;
}