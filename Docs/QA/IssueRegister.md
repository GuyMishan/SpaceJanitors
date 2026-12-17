# Issue register — first pre-PIE audit

Evidence: static source audit, portable C++ tests. No in-engine failures or verification have been observed. All engine-dependent tickets remain open for PIE even after a source repair.

| Ticket | Severity | Defect / risk | Status | Acceptance |
|---|---|---|---|---|
| MP-01 | P0 | Unreal build and engine playtest unavailable | Blocked on UE | Build Development Editor, start 1 and 2 players; then 4-player pass |
| MP-02a | P0 | Finite scrap can leave yard, preventing first upgrade | Source repair by lead; pending PIE | Launch three pieces beyond yard; same pieces return; no extra credit or clones |
| MP-02b | P1 | Deposit grants ledger value even if actor destruction refuses | Source repair by lead; pending PIE | Race two deposits; full cargo rejects without losing item; no duplicate payout |
| MP-03 | P1 | Vacuum start spam/redundant toggles | Source repair by lead; pending PIE | Rapid toggles, lost focus, late disconnect; never leave an orphan claim |
| MP-04 | Medium | Downed mid-air can freeze in place | Source repair by dedicated fix agent; pending PIE | Down and revive in air, on ground, and under network latency |
| MP-05 | Medium | Drone may favor obstructed target and stall | Source repair by dedicated fix agent; pending PIE | Put one pawn behind a wall, another visible; dodge attack; observe bounded detours |
| MP-06 | High (external sessions) | Four Player Starts do not impose a four-player admission limit | Source repair by dedicated fix agent; pending PIE | First four join, fifth rejected; reconnect slot behavior |
| MP-07 | Medium | Yard fixture can spawn on unrelated levels | Source repair by dedicated fix agent after MP-06; pending PIE | Named yard spawns fixture; another level does not |
| MP-08 | Medium | Scrap scale/mass can diverge with late join/runtime changes | Source repair by dedicated fix agent; pending PIE | Host/guest late join verify scale and mass; authority changes mass if supported |
| MP-09 | Low | Action feedback and state can arrive separately; cooldown silently rejects | Independent triage complete; needs PIE reproduction | Simulate packet lag and check HUD reflects replicated truth; only implement additional feedback if needed |
| MP-10 | Medium | Rapid reactivation within server rate window loses a genuine held input | Source repair by dedicated fix agent; independent source recheck passed; pending PIE | Press-release-press within 100 ms; final held intent activates after window, release cancels, lifecycle clears pending |

No issue is marked fully verified until its acceptance evidence is obtained. Portable tests all currently pass.
