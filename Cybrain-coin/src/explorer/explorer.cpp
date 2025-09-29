#include "explorer.h"

/**
 * Construct explorer (stub).
 */
Explorer::Explorer() {}

/**
 * Update explorer with new block data (stub).
 */
void Explorer::Update(const std::string& blockData) {
    // TODO: Update block/tx database.
}

/**
 * Query block by height (stub).
 */
std::string Explorer::QueryBlock(uint64_t height) const {
    // TODO: Return actual block.
    return "block_stub";
}

/**
 * Query transaction by txid (stub).
 */
std::string Explorer::QueryTx(const std::string& txid) const {
    // TODO: Return actual transaction.
    return "tx_stub";
}

/**
 * List recent transactions (stub).
 */
std::vector<std::string> Explorer::ListRecentTxs(uint64_t count) const {
    // TODO: Return actual tx list.
    return {};
}