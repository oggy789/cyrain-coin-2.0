#include "contract.h"

/**
 * Construct contract engine.
 */
ContractEngine::ContractEngine() {}

/**
 * Deploy smart contract (stub).
 */
bool ContractEngine::DeployContract(const std::string& from, const std::string& code, std::string& result) {
    // TODO: Compile and deploy WASM contract.
    result = "contractAddr";
    return true;
}

/**
 * Call smart contract method (stub).
 */
bool ContractEngine::CallContract(const std::string& contractAddr, const std::string& method, const std::string& arg, std::string& result) {
    // TODO: Invoke WASM contract method.
    result = "callResult";
    return true;
}