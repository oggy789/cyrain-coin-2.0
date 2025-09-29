#pragma once
#include <string>
#include <vector>
#include <map>
#include <mutex>
#include "../network/p2p.h"
#include "../chain/block.h"
#include "../chain/ledger.h"
#include "../wallet/wallet.h"
#include "../miner/miner.h"
#include "../governance/governance.h"
#include "../staking/staking.h"
#include "../explorer/explorer.h"
#include "../contract/contract.h"
#include "../consensus/consensus.h"
#include "../crypto/hash.h"

/**
 * CyrianCoin: Main app class, integrates all modules, provides APIs for node/wallet/miner/contract/explorer.
 */
class CyrianCoin {
public:
    CyrianCoin(const std::string& configPath);

    void launchNode();
    void discoverPeers();
    void broadcastBlock(const Block& block);
    void broadcastTransaction(const Transaction& tx);
    void receiveBlock();
    void receiveTransaction();

    bool validateBlock(const Block& block);
    bool validateTransaction(const Transaction& tx);
    bool validateChain();

    bool sendTransaction(const std::string& from, const std::string& to, uint64_t amount, std::string& txid);
    std::vector<Transaction> getRecentTransactions(const std::string& address);

    std::string createStealthAddress(const std::string& label);
    bool useRingSignature(const Transaction& tx);
    std::string generateZKProof(const std::string& statement, const std::string& witness);

    bool deploySmartContract(const std::string& code, std::string& contractAddress);
    bool callSmartContract(const std::string& contractAddress, const std::string& method, const std::vector<std::string>& args, std::string& result);

    uint64_t getTotalSupply() const;
    bool checkSupplyCap();

    bool createWallet(const std::string& passphrase);
    bool loadWallet(const std::string& path, const std::string& passphrase);
    std::string getWalletAddress() const;
    bool exportWallet(const std::string& outfile, const std::string& passphrase);
    bool importWallet(const std::string& infile, const std::string& passphrase);

    bool voteProposal(const std::string& proposalId, bool support);
    bool startStaking();
    bool stopStaking();

    std::string queryBlock(uint64_t height) const;
    std::string queryTransaction(const std::string& txid) const;
    std::vector<std::string> listRecentTxs(uint64_t count) const;

    bool enableMobileAccess();
    bool enableWebAccess();

private:
    P2PNetwork network;
    ChainLedger ledger;
    Wallet wallet;
    Miner miner;
    Governance governance;
    Staking staking;
    Explorer explorer;
    ContractEngine contracts;
    ConsensusEngine consensus;

    uint64_t totalSupply;
    uint64_t supplyCap;
    std::mutex mtx;
};