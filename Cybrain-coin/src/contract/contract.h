#pragma once
#include <string>
#include <vector>

/**
 * ContractEngine: WASM smart contract deploy/call APIs.
 */
class ContractEngine {
public:
    ContractEngine();

    bool DeployContract(const std::string& from, const std::string& code, std::string& result);
    bool CallContract(const std::string& contractAddr, const std::string& method, const std::string& arg, std::string& result);
};