#pragma once
#include <string>
#include <vector>

/**
 * Explorer: Blockchain data queries for node, wallet, UI.
 */
class Explorer {
public:
    Explorer();

    std::string QueryBlock(uint64_t height) const;
    std::string QueryTx(const std::string& txid) const;
    void Update(const std::string& blockData);
    std::vector<std::string> ListRecentTxs(uint64_t count) const;
};