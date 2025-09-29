#include "CyrianCoin.h"
#include <iostream>

/**
 * Construct main class, wire up all modules.
 */
CyrianCoin::CyrianCoin(const std::string& configPath)
    : network(configPath), ledger(configPath), wallet(), miner(), governance(), staking(), explorer(), contracts(), consensus(configPath, ledger), totalSupply(0), supplyCap(15000000000ULL) {}

/**
 * Launch node (sync peers, print status).
 */
void CyrianCoin::launchNode() {
    network.SyncPeers();
    std::cout << "[Node] Decentralized node launched. Peers: " << network.GetPeerList().size() << "\n";
}

/**
 * Discover peers (DHT).
 */
void CyrianCoin::discoverPeers() { network.RunDHTDiscovery(); }

/**
 * Broadcast block to network.
 */
void CyrianCoin::broadcastBlock(const Block& block) { network.BroadcastBlock(block); }

/**
 * Broadcast transaction to network.
 */
void CyrianCoin::broadcastTransaction(const Transaction& tx) { network.RelayTransaction(tx); }

/**
 * Receive block from peer and validate.
 */
void CyrianCoin::receiveBlock() {
    Block block;
    if (network.ReceiveBlock(block)) {
        if (validateBlock(block)) ledger.AddBlock(block);
    }
}

/**
 * Receive transaction (stub).
 */
void CyrianCoin::receiveTransaction() { Transaction tx; /* TODO: Implement network receive logic */ }

/**
 * Validate block.
 */
bool CyrianCoin::validateBlock(const Block& block) { return consensus.ValidateBlock(block); }

/**
 * Validate transaction (signatures, ring sig, zk).
 */
bool CyrianCoin::validateTransaction(const Transaction& tx) { return tx.VerifySignatures() && tx.VerifyRingSignature() && tx.VerifyZKProofs(); }

/**
 * Validate whole chain.
 */
bool CyrianCoin::validateChain() { return ledger.ValidateChain(); }

/**
 * Send transaction (build, sign, broadcast).
 */
bool CyrianCoin::sendTransaction(const std::string& from, const std::string& to, uint64_t amount, std::string& txid) {
    Transaction tx;
    tx.outputs.push_back({ "utxo_" + to, to, amount, "", {}, "", false, "", "", 0 });
    wallet.SignTransaction(tx);
    txid = tx.txHash();
    broadcastTransaction(tx);
    return true;
}

/**
 * Get recent transactions for address.
 */
std::vector<Transaction> CyrianCoin::getRecentTransactions(const std::string& address) { return ledger.GetTransactionsByAddress(address); }

/**
 * Create stealth address.
 */
std::string CyrianCoin::createStealthAddress(const std::string& label) {
    std::string addr; wallet.CreateStealthAddress(label, addr); return addr;
}

/**
 * Use ring signature.
 */
bool CyrianCoin::useRingSignature(const Transaction& tx) { return tx.VerifyRingSignature(); }

/**
 * Generate zero-knowledge proof.
 */
std::string CyrianCoin::generateZKProof(const std::string& statement, const std::string& witness) { return Crypto::CreateZKProof(statement, witness); }

/**
 * Deploy smart contract.
 */
bool CyrianCoin::deploySmartContract(const std::string& code, std::string& contractAddress) { return contracts.DeployContract(wallet.GetAddress(), code, contractAddress); }

/**
 * Call smart contract.
 */
bool CyrianCoin::callSmartContract(const std::string& contractAddress, const std::string& method, const std::vector<std::string>& args, std::string& result) {
    return contracts.CallContract(contractAddress, method, args.empty() ? "" : args[0], result);
}

/**
 * Get total supply.
 */
uint64_t CyrianCoin::getTotalSupply() const { return totalSupply; }

/**
 * Check supply cap.
 */
bool CyrianCoin::checkSupplyCap() { return totalSupply <= supplyCap; }

/**
 * Create wallet.
 */
bool CyrianCoin::createWallet(const std::string& passphrase) { return wallet.GenerateNew(passphrase); }

/**
 * Load wallet from file.
 */
bool CyrianCoin::loadWallet(const std::string& path, const std::string& passphrase) { return wallet.LoadFromFile(path, passphrase); }

/**
 * Get wallet address.
 */
std::string CyrianCoin::getWalletAddress() const { return wallet.GetAddress(); }

/**
 * Export wallet to encrypted file.
 */
bool CyrianCoin::exportWallet(const std::string& outfile, const std::string& passphrase) { return wallet.ExportEncrypted(outfile, passphrase); }

/**
 * Import wallet from file.
 */
bool CyrianCoin::importWallet(const std::string& infile, const std::string& passphrase) { return wallet.LoadFromFile(infile, passphrase); }

/**
 * Vote on governance proposal.
 */
bool CyrianCoin::voteProposal(const std::string& proposalId, bool support) { return governance.VoteProposal(proposalId, wallet.GetAddress(), support); }

/**
 * Start staking.
 */
bool CyrianCoin::startStaking() { staking.setWallet(&wallet); staking.startStaking(); return true; }

/**
 * Stop staking.
 */
bool CyrianCoin::stopStaking() { staking.stopStaking(); return true; }

/**
 * Query block by height.
 */
std::string CyrianCoin::queryBlock(uint64_t height) const { return explorer.QueryBlock(height); }

/**
 * Query transaction by txid.
 */
std::string CyrianCoin::queryTransaction(const std::string& txid) const { return explorer.QueryTx(txid); }

/**
 * List recent transactions.
 */
std::vector<std::string> CyrianCoin::listRecentTxs(uint64_t count) const { return explorer.ListRecentTxs(count); }

/**
 * Enable mobile access (stub).
 */
bool CyrianCoin::enableMobileAccess() { return true; }

/**
 * Enable web access (stub).
 */
bool CyrianCoin::enableWebAccess() { return true; }