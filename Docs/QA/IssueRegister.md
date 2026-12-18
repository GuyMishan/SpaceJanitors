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

## Campaign economy (source/portable QA; engine pending)
| Ticket | Status | Acceptance |
|---|---|---|
| ECO-QA-01 | Fixed, portable pass | Sale gross/net/advance HUD and actual credited value match; engine replication pending. |
| ECO-QA-02 | Fixed, portable pass | Legacy boss-only helper separate; actual navigator must call physical-gate ledger. |
| ECO-QA-03 | Fixed, portable pass | First-world optional module and companion purchases; all later minimum routes clear with optional spending. |
| ECO-QA-04 | Fixed source + combat math pass | Sell every salvage then kill all mandatory mobs/boss via campaign pulse; actual engine combat pending. |
| ECO-QA-05 | Fixed source, engine blocked | Escape configured map boundaries/KillZ; same stable-ID actor returns, no phantom reward; test clear spawn and map bounds. |
| ECO-QA-06 | Open, engine/content | Author stable source catalog, correct mass/HP and actual physical objective verification at all five worlds and optional routes. |
| ECO-QA-07 | Open, integration | Bind stable seats to identities and persist complete ledger through save/load, travel, reconnect; no replay/multiplication. |
| ECO-QA-08 | Open, integration | NPC purchase UI authorization, owned cosmetics equip, creature capture, companion AI/equip, ship speed and travel implementation. |
| ECO-QA-09 | Open, engine | Benchmark real playtime, feel and resource throughput; tune costs and quotas. |
| ECO-QA-10 | Fixed, portable/UBSan pass | Extreme invalid suit-tier values clamp before subtraction; no signed overflow. |
| ECO-QA-11 | Fixed, portable/UBSan pass | Invalid vacuum tier rejected before uint8 enum conversion; wrapped tier cannot become a valid tier. |

## Renewable farming (portable pass, Unreal pending)
| Ticket | Status | Acceptance |
|---|---|---|
| FARM-QA-01 | Portable and independent review pass | Fresh generation and cooldown boundaries; repeat receipts never increase first-pass quotas, gate flags or recovery budget; stale/future generation rejected, mixed cargo separates repeat income from advance offsets. |
| FARM-QA-02 | Engine blocked | Same live world: registered actors hide, disable collision/physics, reset attack state, restore same ID and next generation at safe authored spawn; test 1/2/4 players, late join, simultaneous requests, boss rematch after gate. |
| FARM-QA-03 | Integration blocked | Save/load/travel persistence and stable-generation rebinding on recreated source actors. Carry cooldown deadlines using remaining duration (not stale process epoch); never reset earned credits, tokens, or generations on map reload. |
| FARM-QA-04 | Engine blocked | Measure repeat credit/minute in every world, actual cooldown visibility and downtime, and no-grind main campaign pacing. |
