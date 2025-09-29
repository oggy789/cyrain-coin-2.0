#include "staking.h"

/**
 * Construct staking engine.
 */
Staking::Staking() : wallet(nullptr), stakingActive(false) {}

/**
 * Set staking wallet.
 */
void Staking::setWallet(Wallet* w) { wallet = w; }

/**
 * Start staking.
 */
void Staking::startStaking() { stakingActive = true; }

/**
 * Stop staking.
 */
void Staking::stopStaking() { stakingActive = false; }

/**
 * Is staking active?
 */
bool Staking::isStaking() const { return stakingActive; }