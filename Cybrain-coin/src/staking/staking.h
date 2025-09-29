#pragma once
#include "../wallet/wallet.h"

/**
 * Staking: PoS staking APIs for wallet.
 */
class Staking {
public:
    Staking();

    void setWallet(Wallet* w);
    void startStaking();
    void stopStaking();
    bool isStaking() const;

private:
    Wallet* wallet;
    bool stakingActive;
};