#include "vm.h"

/**
 * Construct WASM VM (stub).
 */
SmartContractVM::SmartContractVM() {}

/**
 * Deploy WASM contract (stub).
 */
bool SmartContractVM::DeployContract(const std::string& codeWASM) {
    // TODO: Compile and save WASM contract.
    return true;
}

/**
 * Execute WASM contract method (stub).
 */
bool SmartContractVM::ExecuteContract(const std::string& contractAddr, const std::string& method, const std::vector<std::string>& args) {
    // TODO: Run WASM code with args.
    return true;
}