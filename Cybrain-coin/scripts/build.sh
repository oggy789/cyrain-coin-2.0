#!/bin/bash
set -e

CXX=g++
CXXFLAGS="-std=c++17 -O2"
LDFLAGS="-lssl -lcrypto -lsodium"
QTFLAGS="-lQt5Widgets -lQt5Core"

echo "Checking for required libraries..."
for lib in ssl crypto sodium; do
    ldconfig -p | grep "lib$lib" > /dev/null || { echo "Missing library: $lib"; exit 1; }
done

echo "Creating build directory..."
mkdir -p build

echo "Building Cyrian-Core node..."
$CXX $CXXFLAGS -o build/cyriand \
    src/node/main.cpp src/chain/block.cpp src/chain/ledger.cpp src/chain/tx.cpp \
    src/consensus/consensus.cpp src/consensus/pow.cpp src/consensus/pos.cpp src/consensus/adaptive.cpp \
    src/network/p2p.cpp src/governance/governance.cpp src/explorer/explorer.cpp \
    src/wallet/wallet.cpp src/wallet/encryption.cpp src/crypto/hash.cpp src/vm/vm.cpp \
    src/miner/miner.cpp src/contract/contract.cpp src/staking/staking.cpp src/core/CyrianCoin.cpp \
    $LDFLAGS

echo "Building Cyrian Wallet GUI..."
$CXX $CXXFLAGS -o build/cyrian-wallet \
    src/wallet/wallet.cpp src/wallet/encryption.cpp src/chain/tx.cpp src/crypto/hash.cpp \
    src/gui/WalletWindow.cpp src/gui/main.cpp \
    $LDFLAGS $QTFLAGS

echo "Building Cyrian Miner..."
$CXX $CXXFLAGS -o build/cyrian-miner \
    src/miner/miner.cpp src/chain/block.cpp src/consensus/pow.cpp src/network/p2p.cpp src/wallet/wallet.cpp \
    $LDFLAGS

echo "Build complete! Binaries are in the build/ directory."