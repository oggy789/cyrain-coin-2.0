#pragma once
#include <string>
#include <vector>
#include <sodium.h>
#include <openssl/evp.h>

/**
 * CryptoModern: Real cryptography for keys, signatures, ring sigs, zk, encryption.
 * All functions return true on success, false on error.
 */
namespace CryptoModern {
    // Ed25519
    bool GenerateEd25519Key(std::string& pub, std::string& priv);
    bool SignEd25519(const std::string& msg, const std::string& priv, std::string& sig);
    bool VerifyEd25519(const std::string& msg, const std::string& sig, const std::string& pub);

    // Falcon (stub: usually needs external library)
    bool SignFalcon(const std::string& msg, const std::string& priv, std::string& sig);
    bool VerifyFalcon(const std::string& msg, const std::string& sig, const std::string& pub);

    // Sphincs (stub: external lib)
    bool SignSphincs(const std::string& msg, const std::string& priv, std::string& sig);
    bool VerifySphincs(const std::string& msg, const std::string& sig, const std::string& pub);

    // X25519
    bool GenerateX25519Key(std::string& pub, std::string& priv);
    bool DeriveX25519Shared(const std::string& priv, const std::string& peerPub, std::string& shared);

    // AES-256-GCM
    bool EncryptAES256GCM(const std::string& plaintext, const std::string& key, std::string& ciphertext, std::string& iv);
    bool DecryptAES256GCM(const std::string& ciphertext, const std::string& key, const std::string& iv, std::string& plaintext);

    // Scrypt KDF
    bool ScryptKDF(const std::string& pass, const std::string& salt, std::string& outKey, uint64_t N = 1<<15, uint32_t r = 8, uint32_t p = 1, uint32_t outLen = 32);

    // Ring signature & zk-SNARK: stubs for external lib
    bool CreateRingSignature(const std::string& msg, const std::vector<std::string>& pubRing, const std::string& priv, std::string& ringSig);
    bool VerifyRingSignature(const std::string& msg, const std::string& ringSig, const std::vector<std::string>& pubRing);
    bool CreateZKProof(const std::string& statement, const std::string& witness, std::string& proof);
    bool VerifyZKProof(const std::string& statement, const std::string& proof);

    // Hash
    std::string SHA3_256(const std::string& input);
}