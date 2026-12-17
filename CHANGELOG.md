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
