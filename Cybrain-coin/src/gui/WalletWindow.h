#pragma once
#include <QMainWindow>
#include <QTabWidget>
#include <QTableWidget>
#include <QTimer>
#include <QPushButton>
#include <QLineEdit>
#include <QLabel>
#include "../wallet/wallet.h"
#include "../miner/miner.h"
#include "../explorer/explorer.h"
#include "../staking/staking.h"
#include "../governance/governance.h"
#include "../contract/contract.h"

/**
 * WalletWindow: Qt GUI wallet, miner, staking, governance, contract, explorer.
 */
class WalletWindow : public QMainWindow {
    Q_OBJECT
public:
    WalletWindow(QWidget* parent = nullptr);
    ~WalletWindow();
    void updateWalletInfo();

private slots:
    void onSendCoins();
    void onMineStart();
    void onMineStop();
    void onStakeStart();
    void onStakeStop();
    void onDeployContract();
    void onVoteProposal();
    void onUpdateBalance();
    void onUpdateHistory();
    void onRefreshNetwork();

private:
    void setupUI();
    void loadWallet();

    Wallet wallet;
    Miner miner;
    Explorer explorer;
    Staking staking;
    Governance governance;
    ContractEngine contract;

    QTabWidget* tabWidget;
    QWidget* tabOverview;
    QWidget* tabSend;
    QWidget* tabHistory;
    QWidget* tabMine;
    QWidget* tabStake;
    QWidget* tabGov;
    QWidget* tabContract;
    QLabel* lblBalance;
    QLabel* lblAddress;
    QTableWidget* tblHistory;
    QLineEdit* txtSendTo;
    QLineEdit* txtAmount;
    QPushButton* btnSend;
    QPushButton* btnMineStart;
    QPushButton* btnMineStop;
    QPushButton* btnStakeStart;
    QPushButton* btnStakeStop;
    QLineEdit* txtProposalId;
    QPushButton* btnVote;
    QLineEdit* txtContractCode;
    QPushButton* btnDeployContract;
    QTimer* balanceTimer;
    QTimer* historyTimer;
    QTimer* minerTimer;
};