#pragma once
#include <string>
#include <vector>
#include <cstdint>

/**
 * Crypto namespace provides hash, signature, zk, commitment, encryption APIs.
 * WARNING: All cryptography must be replaced with real implementations for security.
 */
namespace Crypto {
    std::string SHA3_256(const std::string& input);
    std::string Ed25519Sign(const std::string& msg, const std::string& priv);
    bool Ed25519Verify(const std::string& msg, const std::string& sig, const std::string& pub);
    std::string FalconSign(const std::string& msg, const std::string& priv);
    bool FalconVerify(const std::string& msg, const std::string& sig, const std::string& pub);
    std::string SphincsSign(const std::string& msg, const std::string& priv);
    bool SphincsVerify(const std::string& msg, const std::string& sig, const std::string& pub);

    std::string CreateRingSignature(const std::string& priv, const std::vector<std::string>& pubRing, const std::string& msg);
    bool VerifyRingSignature(const std::string& msg, const std::string& ringSig, const std::vector<std::string>& pubRing);

    std::string CreateZKProof(const std::string& statement, const std::string& witness);
    bool VerifyZKProof(const std::string& statement, const std::string& proof);

    std::string PedersenCommit(const std::string& value, const std::string& blinding);
    bool VerifyCommitment(const std::string& commit, const std::string& value, const std::string& blinding);

    std::string X25519KeyExchange(const std::string& priv, const std::string& pubOther);

    std::string AES256Encrypt(const std::string& plaintext, const std::string& key, const std::string& iv);
    std::string AES256Decrypt(const std::string& ciphertext, const std::string& key, const std::string& iv);

    std::string ScryptKDF(const std::string& pass, const std::string& salt, uint64_t N, uint32_t r, uint32_t p, uint32_t outLen);
}