# Changelog
## 0.0.1 (development)
- UE project/module configuration, first-person input, replicated scrap claiming/tether/launch, recycling and crew upgrade logic.
- Portable tests and debug HUD; manual test yard setup documented.
## 0.0.2 (development)
- Added stationary replicated combat target and server-only launched-scrap damage.
- Added teammate proxy and three mass-dependent scrap sizes.
- Shared fixture config with portable progression simulation; corrected fixture shortfall so tier 4 is achievable.
## 0.0.3 (development)
- Original low-poly Rusty Vacuum procedural mesh generator, Blender headless export and FBX round-trip verified. Not imported into Unreal.
## 0.0.4 (development)
- Added guarded Unreal Editor Python tool to create a test yard (syntax-checked only). Expanded manual floor and start locations for the full fixture.
## 0.0.5 (development)
- Added shared cargo and batch sale, a starter 12-item contract with one-time reward, replicated crew snapshot, action status HUD and distance/occlusion guard.
- Tested cargo capacity, rewards, failure atomicity, overflow, exact progression and deterministic randomized ledger requests.
## 0.0.6 (development)
- Added hostile prototype drone with server-only chase, replicated warning beacon, timed line-of-sight contact attack, and launch damage through existing target class.
- Added replicated suit integrity, downed state, teammate rescue and emergency recovery. Portable combat-rule tests pass; actual gameplay remains untested.
## 0.0.7 (development, multi-agent)
- Added portable five-world progression and eight optional destination gates with validation and exhaustive/randomized tests. Not connected to actual UE travel.
- Added original procedural drone/recycler models and nine synthetic audio effects; generated and technically validated, not imported into Unreal or approved as final style.
- Added vertical slice/boss/optional-area design, art consultation brief, multiplayer audit, and QA-driven issue workflow with a cloud validation script.
- Source hardening: scrap consumption latch and out-of-bounds recovery, vacuum intent guard, gravity-preserving incapacitation, visible-target drone pursuit, explicit four-seat admission, yard-only spawning, mass replication.
- Independent QA discovered rapid vacuum reactivation could drop a final held press; dedicated MP-10 agent implemented deferred last-intent activation and lifecycle cancellation.

## Campaign economy balance
- Added source-based credits, scaled budgets, gate requirements, recovery advance, optional quest/route payouts, gear/modules/companions, 30 direct skins and duplicate-free capsules.
- Added authority-only GameState adapters, opt-in campaign mode, source IDs, sale/kill integration, HUD gross/net/reserve status and functional stat tuning (vacuum/suit/cargo); no-ammo pulse and stable-ID scrap recovery.
- Separated legacy campaign route prototype; tested 32 economic coverage scenarios, 1000 randomized campaign runs, worst-case source quotas, full completion spending, future gate locks, and one-time awards. Five suites, strict warning flags and UBSan.
- Updated design, QA and status; actual UE build, multiplayer, maps, authored objectives, NPC UI, persistence and playtime remain unverified.

## Renewable farming
- Stable source generation, authoritative cooldowns, repeat loot and post-gate boss/job payouts; first-pass balances and story gates preserved.
- 64-bit credit and cosmetic balances; dormant salvage/target restoration code, drone reset, HUD renewable prices and repeat job progress.
- Added 8,000 repeat pair and 400 repeat-job checks; all 5 strict portable suites and UBSan pass. Engine, persistence and authored map verification pending.
