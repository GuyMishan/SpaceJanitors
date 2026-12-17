# First engine session — release gate for the prototype

This is an unexecuted acceptance runbook, not test evidence. Run only after the owner explicitly authorizes local workloads or a compatible cloud engine is available. Use the provisional UE 5.6 version and record the actual version. Do not install or purchase anything automatically.

## Evidence header
Record commit SHA, engine version, OS, compiler, map, player count, network mode, frame cap, and whether execution was local or cloud. Store sanitized logs outside Git; commit only a concise result summary. Never include machine usernames, tokens or absolute personal paths.

## Ordered gates
| Gate | Procedure | Pass condition |
|---|---|---|
| G0 | Run bash Tests/validate_cloud.sh --ubsan | Exit 0; record actual output |
| G1 / MP-01 | Generate project files and build Development Editor | Exit 0, no unresolved reflection/link errors |
| G2 / MP-07 | Run Tools/create_prototype_yard.py in a clean editor; reload map; open unrelated map | Yard has four starts and fixture; unrelated map has no fixture; existing map not overwritten |
| G3 / MP-02a,b | Solo: acquire, release, launch out of bounds, recover, fill cargo, sell twice, upgrade | Same scrap returns; no duplicate credit; rejected deposit preserves scrap; tier 4 reachable with 160 credits remaining under fixture assumptions |
| G4 / MP-03,10 | Two-player listen server: contest same scrap; rapid press-release-press; release and disconnect | Single claim; final held intent activates after guard window; no orphan claim |
| G5 / MP-04,05 | Drone warning, dodge, down in air, rescue and auto-recover | No frozen midair pawn; visible target pursuit; recovery and damage protection match TEST_PLAN |
| G6 / MP-08,09 | Late join and packet lag/loss; inspect mass, cargo, tier and action feedback | Replicated state converges; record any misleading transient feedback |
| G7 / MP-06 | Four-player admission and fifth connection attempt | First four admitted, fifth rejected; disconnected seat reusable |
| G8 | Import prototype vacuum, drone, recycler and audio | Record actual import warnings, scale, materials, attachment and playback; owner review remains separate |

Stop on a failed prerequisite; mark downstream gates BLOCKED rather than PASS. Repeat failed cases with the smallest player count that reproduces the issue. Do not start four-player testing until two-player gates pass. Keep one heavy process at a time and use a 30 FPS editor cap where supported; these are targets, not resource guarantees.

## Result record (copy per gate)
- Gate / ticket:
- Commit:
- Status: NOT RUN / PASS / FAIL / BLOCKED
- Steps and observed result:
- Expected result:
- Sanitized evidence location:
- Follow-up ticket / isolated fix scope:
- Retest result:

No engine-dependent ticket is closed by portable tests alone. Keep all art prototype-only until owner approval. Do not merge this branch or publish builds automatically.
