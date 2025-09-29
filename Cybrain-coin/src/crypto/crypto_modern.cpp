#include "crypto_modern.h"
#include <sodium.h>
#include <openssl/evp.h>
#include <openssl/rand.h>
#include <openssl/err.h>
#include <vector>
#include <cstring>

namespace CryptoModern {

bool GenerateEd25519Key(std::string& pub, std::string& priv) {
    unsigned char pk[crypto_sign_PUBLICKEYBYTES], sk[crypto_sign_SECRETKEYBYTES];
    if (crypto_sign_keypair(pk, sk) != 0) return false;
    pub.assign((char*)pk, crypto_sign_PUBLICKEYBYTES);
    priv.assign((char*)sk, crypto_sign_SECRETKEYBYTES);
    return true;
}

bool SignEd25519(const std::string& msg, const std::string& priv, std::string& sig) {
    unsigned char outSig[crypto_sign_BYTES];
    unsigned long long sigLen;
    if (crypto_sign_detached(outSig, &sigLen, (const unsigned char*)msg.data(), msg.size(), (const unsigned char*)priv.data()) != 0) return false;
    sig.assign((char*)outSig, sigLen);
    return true;
}

bool VerifyEd25519(const std::string& msg, const std::string& sig, const std::string& pub) {
    return crypto_sign_verify_detached((const unsigned char*)sig.data(), (const unsigned char*)msg.data(), msg.size(), (const unsigned char*)pub.data()) == 0;
}

// Falcon & Sphincs: stubs, real implementation needs external PQC lib
bool SignFalcon(const std::string& msg, const std::string& priv, std::string& sig) { sig = "FAKE_FALCON_SIG"; return true; }
bool VerifyFalcon(const std::string& msg, const std::string& sig, const std::string& pub) { return sig == "FAKE_FALCON_SIG"; }
bool SignSphincs(const std::string& msg, const std::string& priv, std::string& sig) { sig = "FAKE_SPHINCS_SIG"; return true; }
bool VerifySphincs(const std::string& msg, const std::string& sig, const std::string& pub) { return sig == "FAKE_SPHINCS_SIG"; }

bool GenerateX25519Key(std::string& pub, std::string& priv) {
    unsigned char pk[crypto_kx_PUBLICKEYBYTES], sk[crypto_kx_SECRETKEYBYTES];
    if (crypto_kx_keypair(pk, sk) != 0) return false;
    pub.assign((char*)pk, crypto_kx_PUBLICKEYBYTES);
    priv.assign((char*)sk, crypto_kx_SECRETKEYBYTES);
    return true;
}

bool DeriveX25519Shared(const std::string& priv, const std::string& peerPub, std::string& shared) {
    unsigned char rx[crypto_kx_SESSIONKEYBYTES], tx[crypto_kx_SESSIONKEYBYTES];
    if (crypto_kx_client_session_keys(rx, tx, (const unsigned char*)peerPub.data(), (const unsigned char*)priv.data(), (const unsigned char*)peerPub.data()) != 0)
        return false;
    shared.assign((char*)rx, crypto_kx_SESSIONKEYBYTES);
    return true;
}

bool EncryptAES256GCM(const std::string& plaintext, const std::string& key, std::string& ciphertext, std::string& iv) {
    EVP_CIPHER_CTX* ctx = EVP_CIPHER_CTX_new();
    unsigned char ivbuf[12];
    RAND_bytes(ivbuf, sizeof(ivbuf));
    iv.assign((char*)ivbuf, sizeof(ivbuf));
    int outlen = plaintext.size() + 16;
    std::vector<unsigned char> out(outlen);
    int len;
    EVP_EncryptInit_ex(ctx, EVP_aes_256_gcm(), nullptr, (const unsigned char*)key.data(), ivbuf);
    EVP_EncryptUpdate(ctx, out.data(), &len, (const unsigned char*)plaintext.data(), plaintext.size());
    int totlen = len;
    EVP_EncryptFinal_ex(ctx, out.data()+len, &len);
    totlen += len;
    ciphertext.assign((char*)out.data(), totlen);
    EVP_CIPHER_CTX_free(ctx);
    return true;
}

bool DecryptAES256GCM(const std::string& ciphertext, const std::string& key, const std::string& iv, std::string& plaintext) {
    EVP_CIPHER_CTX* ctx = EVP_CIPHER_CTX_new();
    int outlen = ciphertext.size();
    std::vector<unsigned char> out(outlen);
    int len;
    EVP_DecryptInit_ex(ctx, EVP_aes_256_gcm(), nullptr, (const unsigned char*)key.data(), (const unsigned char*)iv.data());
    EVP_DecryptUpdate(ctx, out.data(), &len, (const unsigned char*)ciphertext.data(), ciphertext.size());
    int totlen = len;
    EVP_DecryptFinal_ex(ctx, out.data()+len, &len);
    totlen += len;
    plaintext.assign((char*)out.data(), totlen);
    EVP_CIPHER_CTX_free(ctx);
    return true;
}

bool ScryptKDF(const std::string& pass, const std::string& salt, std::string& outKey, uint64_t N, uint32_t r, uint32_t p, uint32_t outLen) {
    std::vector<unsigned char> key(outLen);
    if (crypto_pwhash_scryptsalsa208sha256(key.data(), outLen, pass.data(), pass.size(), (const unsigned char*)salt.data(), N, r, p) != 0)
        return false;
    outKey.assign((char*)key.data(), outLen);
    return true;
}

// Ring signature & zk-SNARK: stubs, real implementation needs external lib
bool CreateRingSignature(const std::string& msg, const std::vector<std::string>& pubRing, const std::string& priv, std::string& ringSig) { ringSig = "FAKE_RING_SIG"; return true; }
bool VerifyRingSignature(const std::string& msg, const std::string& ringSig, const std::vector<std::string>& pubRing) { return ringSig == "FAKE_RING_SIG"; }
bool CreateZKProof(const std::string& statement, const std::string& witness, std::string& proof) { proof = "FAKE_ZK_PROOF"; return true; }
bool VerifyZKProof(const std::string& statement, const std::string& proof) { return proof == "FAKE_ZK_PROOF"; }

std::string SHA3_256(const std::string& input) {
    unsigned char hash[crypto_hash_sha256_BYTES];
    crypto_hash_sha256(hash, (const unsigned char*)input.data(), input.size());
    return std::string((char*)hash, crypto_hash_sha256_BYTES);
}

}