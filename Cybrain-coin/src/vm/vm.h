#pragma once
#include <string>
#include <vector>

/**
 * SmartContractVM: WASM execution environment API.
 */
class SmartContractVM {
public:
    SmartContractVM();

    bool DeployContract(const std::string& codeWASM);
    bool ExecuteContract(const std::string& contractAddr, const std::string& method, const std::vector<std::string>& args);
};