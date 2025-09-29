#pragma once
#include <string>
#include <vector>
#include "../chain/tx.h"

/**
 * Wallet: Key management, transaction signing, stealth address, balance, send.
 */
class Wallet {
public:
    Wallet();

    bool GenerateNew(const std::string& passphrase);
    bool LoadFromFile(const std::string& path, const std::string& passphrase);

    std::string GetAddress() const;
    std::string GetStealthAddress() const;

    bool SignTransaction(Transaction& tx);
    bool ExportEncrypted(const std::string& outfile, const std::string& passphrase);

    std::vector<UTXO> ListUnspent() const;

    bool CreateStealthAddress(const std::string& label, std::string& outAddress);

    uint64_t GetBalance() const;

    bool Send(const std::string& to, uint64_t amount, std::string& outTxId);
};