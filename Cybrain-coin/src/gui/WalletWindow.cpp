#include "WalletWindow.h"
#include <QVBoxLayout>
#include <QMessageBox>
#include <QFileDialog>
#include <QInputDialog>
#include <QHeaderView>

/**
 * Construct GUI, setup tabs and timers.
 */
WalletWindow::WalletWindow(QWidget* parent) : QMainWindow(parent) {
    setupUI();
    wallet.GenerateNew("default");
    updateWalletInfo();
    balanceTimer = new QTimer(this);
    historyTimer = new QTimer(this);
    minerTimer = new QTimer(this);
    connect(balanceTimer, &QTimer::timeout, this, &WalletWindow::onUpdateBalance);
    connect(historyTimer, &QTimer::timeout, this, &WalletWindow::onUpdateHistory);
    connect(minerTimer, &QTimer::timeout, this, &WalletWindow::onRefreshNetwork);
    balanceTimer->start(3000);
    historyTimer->start(10000);
    minerTimer->start(5000);
}

WalletWindow::~WalletWindow() {}

void WalletWindow::setupUI() {
    tabWidget = new QTabWidget(this);
    tabOverview = new QWidget();
    tabSend = new QWidget();
    tabHistory = new QWidget();
    tabMine = new QWidget();
    tabStake = new QWidget();
    tabGov = new QWidget();
    tabContract = new QWidget();

    // Overview tab
    QVBoxLayout* ovLayout = new QVBoxLayout(tabOverview);
    lblBalance = new QLabel("Balance: ...");
    lblAddress = new QLabel("Address: ...");
    ovLayout->addWidget(lblBalance);
    ovLayout->addWidget(lblAddress);

    // Send tab
    QVBoxLayout* sendLayout = new QVBoxLayout(tabSend);
    txtSendTo = new QLineEdit();
    txtAmount = new QLineEdit();
    btnSend = new QPushButton("Send");
    connect(btnSend, &QPushButton::clicked, this, &WalletWindow::onSendCoins);
    sendLayout->addWidget(new QLabel("To Address:"));
    sendLayout->addWidget(txtSendTo);
    sendLayout->addWidget(new QLabel("Amount:"));
    sendLayout->addWidget(txtAmount);
    sendLayout->addWidget(btnSend);

    // History tab
    QVBoxLayout* histLayout = new QVBoxLayout(tabHistory);
    tblHistory = new QTableWidget();
    tblHistory->setColumnCount(5);
    tblHistory->setHorizontalHeaderLabels({"Date", "TxID", "Type", "Amount", "Status"});
    tblHistory->horizontalHeader()->setStretchLastSection(true);
    histLayout->addWidget(tblHistory);

    // Mining tab
    QVBoxLayout* mineLayout = new QVBoxLayout(tabMine);
    btnMineStart = new QPushButton("Start Mining");
    btnMineStop = new QPushButton("Stop Mining");
    connect(btnMineStart, &QPushButton::clicked, this, &WalletWindow::onMineStart);
    connect(btnMineStop, &QPushButton::clicked, this, &WalletWindow::onMineStop);
    mineLayout->addWidget(btnMineStart);
    mineLayout->addWidget(btnMineStop);

    // Staking tab
    QVBoxLayout* stakeLayout = new QVBoxLayout(tabStake);
    btnStakeStart = new QPushButton("Start Staking");
    btnStakeStop = new QPushButton("Stop Staking");
    connect(btnStakeStart, &QPushButton::clicked, this, &WalletWindow::onStakeStart);
    connect(btnStakeStop, &QPushButton::clicked, this, &WalletWindow::onStakeStop);
    stakeLayout->addWidget(btnStakeStart);
    stakeLayout->addWidget(btnStakeStop);

    // Governance tab
    QVBoxLayout* govLayout = new QVBoxLayout(tabGov);
    txtProposalId = new QLineEdit();
    btnVote = new QPushButton("Vote");
    connect(btnVote, &QPushButton::clicked, this, &WalletWindow::onVoteProposal);
    govLayout->addWidget(new QLabel("Proposal ID:"));
    govLayout->addWidget(txtProposalId);
    govLayout->addWidget(btnVote);

    // Smart contract tab
    QVBoxLayout* contractLayout = new QVBoxLayout(tabContract);
    txtContractCode = new QLineEdit();
    btnDeployContract = new QPushButton("Deploy Contract");
    connect(btnDeployContract, &QPushButton::clicked, this, &WalletWindow::onDeployContract);
    contractLayout->addWidget(new QLabel("Contract Code:"));
    contractLayout->addWidget(txtContractCode);
    contractLayout->addWidget(btnDeployContract);

    tabWidget->addTab(tabOverview, "Overview");
    tabWidget->addTab(tabSend, "Send");
    tabWidget->addTab(tabHistory, "History");
    tabWidget->addTab(tabMine, "Mining");
    tabWidget->addTab(tabStake, "Staking");
    tabWidget->addTab(tabGov, "Governance");
    tabWidget->addTab(tabContract, "Smart Contracts");

    setCentralWidget(tabWidget);
}

void WalletWindow::updateWalletInfo() {
    lblBalance->setText(QString("Balance: %1 CRN").arg(wallet.GetBalance() / 100000000));
    lblAddress->setText(QString("Address: %1").arg(QString::fromStdString(wallet.GetAddress())));
}

void WalletWindow::onSendCoins() {
    std::string to = txtSendTo->text().toStdString();
    uint64_t amt = txtAmount->text().toULongLong();
    std::string txid;
    if (wallet.Send(to, amt, txid)) {
        QMessageBox::information(this, "Send", QString("Transaction sent: %1").arg(QString::fromStdString(txid)));
        onUpdateBalance();
    } else {
        QMessageBox::warning(this, "Send", "Send failed.");
    }
}

void WalletWindow::onMineStart() { miner.setWallet(&wallet); miner.startMining(); }
void WalletWindow::onMineStop() { miner.stopMining(); }
void WalletWindow::onStakeStart() { staking.setWallet(&wallet); staking.startStaking(); }
void WalletWindow::onStakeStop() { staking.stopStaking(); }
void WalletWindow::onDeployContract() {
    std::string code = txtContractCode->text().toStdString();
    std::string result;
    contract.DeployContract(wallet.GetAddress(), code, result);
    QMessageBox::information(this, "Smart Contract", QString::fromStdString(result));
}
void WalletWindow::onVoteProposal() {
    std::string pid = txtProposalId->text().toStdString();
    bool ok = governance.VoteProposal(pid, wallet.GetAddress(), true);
    QMessageBox::information(this, "Governance", ok ? "Voted YES" : "Vote failed");
}
void WalletWindow::onUpdateBalance() { updateWalletInfo(); }
void WalletWindow::onUpdateHistory() {
    auto txs = wallet.ListUnspent();
    tblHistory->setRowCount(0);
    for (const auto& utxo : txs) {
        int r = tblHistory->rowCount();
        tblHistory->insertRow(r);
        tblHistory->setItem(r, 0, new QTableWidgetItem(QString::number(utxo.timelock)));
        tblHistory->setItem(r, 1, new QTableWidgetItem(QString::fromStdString(utxo.id)));
        tblHistory->setItem(r, 2, new QTableWidgetItem("Receive"));
        tblHistory->setItem(r, 3, new QTableWidgetItem(QString::number(utxo.amount / 100000000)));
        tblHistory->setItem(r, 4, new QTableWidgetItem("Unspent"));
    }
}
void WalletWindow::onRefreshNetwork() { miner.refreshStatus(); }