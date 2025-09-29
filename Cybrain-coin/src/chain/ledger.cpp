#include "ledger.h"
#include <stdexcept>

/**
 * Construct ChainLedger from config.
 */
ChainLedger::ChainLedger(const Config& cfg) : config(cfg) {}

/**
 * Add block, verify Merkle root, update UTXO set.
 */
bool ChainLedger::AddBlock(const Block& block) {
    std::lock_guard<std::mutex> lock(mtx);
    if (!block.VerifyMerkleRoot()) return false;
    blocks.push_back(block);
    // UTXO update logic
    for (const auto& tx : block.transactions) {
        for (const auto& in : tx.inputs) utxoSet[in.id].spent = true;
        for (const auto& out : tx.outputs) utxoSet[out.id] = out;
    }
    return true;
}

/**
 * Get block by hash.
 */
Block ChainLedger::GetBlockByHash(const std::string& hash) const {
    std::lock_guard<std::mutex> lock(mtx);
    for (const auto& b : blocks)
        if (b.blockHash() == hash)
            return b;
    throw std::runtime_error("Block not found");
}

/**
 * Get block by height.
 */
Block ChainLedger::GetBlockByHeight(uint64_t height) const {
    std::lock_guard<std::mutex> lock(mtx);
    if (height >= blocks.size()) throw std::runtime_error("Height out of range");
    return blocks[height];
}

/**
 * Current block height.
 */
uint64_t ChainLedger::CurrentHeight() const {
    std::lock_guard<std::mutex> lock(mtx);
    return blocks.size();
}

/**
 * Check if UTXO is unspent.
 */
bool ChainLedger::IsUTXOUnspent(const std::string& utxoId) const {
    std::lock_guard<std::mutex> lock(mtx);
    auto it = utxoSet.find(utxoId);
    return it != utxoSet.end() && !it->second.spent;
}

/**
 * Mark UTXO spent.
 */
bool ChainLedger::SpendUTXO(const std::string& utxoId) {
    std::lock_guard<std::mutex> lock(mtx);
    auto it = utxoSet.find(utxoId);
    if (it != utxoSet.end() && !it->second.spent) {
        it->second.spent = true;
        return true;
    }
    return false;
}

/**
 * Validate all blocks (stub).
 */
bool ChainLedger::ValidateChain() const {
    std::lock_guard<std::mutex> lock(mtx);
    // TODO: Implement block validation.
    return true;
}

/**
 * Get all transactions for an address.
 */
std::vector<Transaction> ChainLedger::GetTransactionsByAddress(const std::string& address) const {
    std::lock_guard<std::mutex> lock(mtx);
    std::vector<Transaction> txs;
    for (const auto& b : blocks)
        for (const auto& tx : b.transactions)
            for (const auto& out : tx.outputs)
                if (out.ownerPubKey == address)
                    txs.push_back(tx);
    return txs;
}

/**
 * Get balance for address.
 */
uint64_t ChainLedger::GetBalance(const std::string& address) const {
    std::lock_guard<std::mutex> lock(mtx);
    uint64_t bal = 0;
    for (const auto& kv : utxoSet)
        if (kv.second.ownerPubKey == address && !kv.second.spent)
            bal += kv.second.amount;
    return bal;
}

/**
 * Get n most recent blocks.
 */
std::vector<Block> ChainLedger::GetRecentBlocks(size_t n) const {
    std::lock_guard<std::mutex> lock(mtx);
    std::vector<Block> result;
    if (n > blocks.size()) n = blocks.size();
    result.insert(result.end(), blocks.end()-n, blocks.end());
    return result;
}

/**
 * Prune blocks older than keepHeight.
 */
void ChainLedger::PruneOldBlocks(uint64_t keepHeight) {
    std::lock_guard<std::mutex> lock(mtx);
    if (blocks.size() > keepHeight)
        blocks.erase(blocks.begin(), blocks.begin() + (blocks.size() - keepHeight));
}