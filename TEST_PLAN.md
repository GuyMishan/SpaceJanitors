# Tests
## Executed
Crew ledger tests cover capacity limit, failed-operation atomicity, single batch payout, first-contract reward, credit/counter overflow, malformed state, full fixture tier-4 progression, and 10,000 deterministic serialized crew requests with a conservation oracle. Passed C++17 strict warnings and UBSan.

Portable rule suite: compile with C++17, strict warnings; covers mass gate boundaries, invalid tiers, monotonic stats, capacity, failed purchases, exact payment, negative credit and integer overflow.
## Pending Unreal PIE
1. Compile Development Editor, launch basic level; confirm 21 scrap cubes, recycler and stationary combat target.
2. Aim at 2kg scrap; tether, release, reacquire, launch only when close; wall and range break tether.
3. Hold 9kg scrap at tier 1: no claim. Deposit six 15-credit pieces at the station with E, sell with F, host upgrades to tier 2. Confirm exact balance and 9kg acquisition.
4. Two players approach same cube: one claim, no duplicate sale. Guest cannot buy upgrade. Both see credits, tier, cargo, sold count; late join receives state.
5. Disconnect while holding: remaining player can acquire. Test obstructed recycler and distant sale rejection.
6. Repeat with packet lag/loss and 4 players. Record frame rate, jitter, input response, repro and logs.
No engine-side results have been observed.
7. Launch scrap at the stationary sphere target. Confirm intentional first-hit damage only, heavier objects cause more damage, target disappears at zero health, and walls/floor consume the shot. Verify on both clients. No AI or enemy attacks yet.
## Editor tooling check
Python syntax compilation passed for the yard and art generators; yard script has not run in UE. On first UE session, run from a clean Editor, confirm existing-map refusal and dirty-map refusal, verify the new floor, four starts and lights, then check map reload and multiplayer.

## Cargo and contract PIE checks (pending)
- Two players deposit simultaneously into a nearly full cargo: exactly one deposit succeeds if only one slot remains; failed scrap stays in world.
- Deposit alone changes cargo, not wallet. Sell twice: second sale does not add money.
- Sell the first 12 pieces across different load sizes: 100 bonus is granted once, not on subsequent sales.
- Verify host and guests see identical replicated counters, late-join snapshot, and action feedback. Distance/occlusion checks must reject remote deposits and sales.
- Full 21-piece fixture should fund upgrades through tier 4 with 160 credits remaining, assuming every piece is sold and no other spending.

## Hostile drone and suit rescue (pending PIE)
Portable combat math tests passed (strike range, line-of-sight input, damage clamping, recovery and protection). Actual behavior and timing are still untested.
- Drone begins in the rear of the yard, picks a nearby standing player, stops and raises a warning beacon for 0.75 s before an attack.
- Dodge out of 160 cm or break visibility before strike; no damage. An unobstructed strike reduces integrity by 20.
- Five hits disable a full suit; victim releases held scrap, cannot move/use gameplay actions, and self-recovers after 15 s at 40 integrity.
- Another standing player within 300 cm can press R to restore a downed teammate to 65. Check wall rejection and simultaneous rescue. Both recovery modes grant three seconds of damage protection.
- Shoot launched scrap into drone; confirm 60 HP is consumed correctly and drone destruction replicates. Stationary sphere remains independently available.
- Verify actual pawn movement replication, attack beacon replication, and down/recovery on host and guest with lag. The drone currently has no pathfinding; report sticking or excessive collisions.

## Cloud specialist preflight
Run `bash Tests/validate_cloud.sh --ubsan`. Includes all four portable suites, project descriptor, syntax and Git checks. Campaign test checks five-world progression, optional unlocks and invalid-state immutability. See Docs/QA/IssueRegister.md for dedicated multiplayer acceptance tests.

## Campaign economy acceptance
Portable: `bash Tests/run.sh` and `bash Tests/validate_cloud.sh --ubsan`. Economy suite: exact 5-world source pools at all crew sizes, cheapest quota covers preboss gear, 32 coverage scenarios (60/70/80/100%, two orderings, 1–4 crew), 1000 seeded interleaved request runs, minimum path then revisit, recovery recoupment, gross/net receipts, early optional purchases, all upgrades and all direct cosmetic purchases, optional-route gates, capsule exhaustion/duplicate prevention, invalid input and no jump past physical gate. Validate role/module effect math. Existing test yard remains separate.
Engine blocked until UE and campaign map setup: (1) verify compiled reflection, authority paths and explicit opt-in; (2) map setup audit: each required stable source ID once only, ordinary masses/HP accessible before upgrades, proper premium IDs, reusable pulse, correct physical gates; (3) solo then 2/4 crew, simultaneous sale/kill, old/new shop UI, forged calls, downed recovery, shared purchases, no-ammo combat after selling every piece; (4) launch salvage out of map / KillZ, same ID returned, no automatic credit; (5) run world changes and reconnect/save with identity-owned cosmetic wallets and completed source/quest/route masks, no resets or duplication; (6) test direct/capsule displayed odds and price, visual-only skin equip, companions and ship effects; (7) time first upgrade, traversal/combat, total main and completionist runs. Thresholds: no mandatory side tasks or re-farming, no permanent softlock; aim 5–8 min first upgrade, 180 min main and 5–6h completionist, tune after measured gameplay.

## Renewable economy
Portable: verify 60/90/300s server cooldown boundaries, stale/current/future generations, repeat credits/earned-only tokens, fresh-job quotas, post-gate boss replay, distinct first-pass counts and exact unchanged first-pass budget, saturation, return to unlocked worlds, unchanged existing campaign suites. Engine: test dormant actor invisibility/collision/physics, safe spawn restoration and late join, no old windup/damage, high-latency concurrent gather/kill, no early respawn, sell mixed first/repeat cargo with recovery offset. Authored source uniqueness and full generation/deadline/save restoration across travel/reload/reconnect are required before real campaign activation. Measure later-world actual per-minute income vs early-world farming; no mandatory grinding.
