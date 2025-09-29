#pragma once
#include <vector>
#include <map>
#include <mutex>
#include <string>
#include "block.h"
#include "tx.h"
#include "../config/config.h"

/**
 * ChainLedger tracks all blocks and UTXOs in the chain.
 * Provides thread-safe APIs for block/UTXO management.
 */
class ChainLedger {
public:
    ChainLedger(const Config& cfg);

    bool AddBlock(const Block& block);
    Block GetBlockByHash(const std::string& hash) const;
    Block GetBlockByHeight(uint64_t height) const;
    uint64_t CurrentHeight() const;

    bool IsUTXOUnspent(const std::string& utxoId) const;
    bool SpendUTXO(const std::string& utxoId);

    bool ValidateChain() const;
    std::vector<Transaction> GetTransactionsByAddress(const std::string& address) const;
    uint64_t GetBalance(const std::string& address) const;
    std::vector<Block> GetRecentBlocks(size_t n) const;
    void PruneOldBlocks(uint64_t keepHeight);

private:
    std::vector<Block> blocks;
    std::map<std::string, UTXO> utxoSet;
    Config config;
    mutable std::mutex mtx;
};