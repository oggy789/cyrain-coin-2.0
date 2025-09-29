# Cyrian-Core (C++ Edition)

**Privacy, quantum-resilience, hybrid PoW/PoS, Bitcoin-inspired security.**

## Features
- Stealth addresses, ring signatures, zk-proofs, FALCON, Ed25519
- UTXO model, hard supply cap, adaptive difficulty, anti-replay, time-warp proof
- Bitcoin-style P2P networking, DHT, encrypted channels, sybil resistance
- WASM smart contracts, on-chain governance
- CLI wallet, miner, node, explorer, Qt GUI wallet
- All code memory-safe, thread-safe, no magic keys

## Build
See `scripts/build.sh`  
Requires: g++, Qt5, libsodium, openssl

## Run
- Node: `./cyriand`
- Wallet: `./cyrian-wallet`
- Miner: `./cyrian-miner`
- Explorer: `./cyrian-explorer`

## Security
Formal verification/fuzzing recommended.  
**Replace cryptography/networking stubs for production.**

## License
MIT