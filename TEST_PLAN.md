# Tests
## Executed
Portable rule suite: compile with C++17, strict warnings; covers mass gate boundaries, invalid tiers, monotonic stats, capacity, failed purchases, exact payment, negative credit and integer overflow.
## Pending Unreal PIE
1. Compile Development Editor, launch basic level; confirm sixteen scrap cubes and recycler.
2. Aim at 2kg scrap; tether, release, reacquire, launch only when close; wall and range break tether.
3. Hold 9kg scrap at tier 1: no claim. Recycle six 15-credit pieces at the station, host upgrades to tier 2. Confirm exact balance and 9kg acquisition.
4. Two players approach same cube: one claim, no duplicate sale. Guest cannot buy upgrade. Both see credits and tier; late join receives state.
5. Disconnect while holding: remaining player can acquire. Test obstructed recycler and distant sale rejection.
6. Repeat with packet lag/loss and 4 players. Record frame rate, jitter, input response, repro and logs.
No engine-side results have been observed.
