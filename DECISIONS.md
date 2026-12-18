# Decisions
- UE 5.6 provisional association: no UE installation in current cloud; validate when owner installs.
- Shared crew wallet and tier; host-only purchase initially. Revisit cooperative voting and dedicated servers after testing.
- A single server-side tether rather than inventory is the first experiment; avoid premature inventory complexity.
- Basic engine shapes and legacy input are temporary, zero-asset setup. Enhanced Input migration is planned.
- Default no Lumen/virtual shadows to favor low hardware requirements; final performance budget pending real profiling.
- Prototype cargo is six shared slots and aggregated credit value, not individual item persistence. E deposits; F sells. Any crew member may sell, only the host spends. First 12 sold items grant 100 credits exactly once; payout is automatic to avoid race-prone claim RPCs. This does not replace later ship storage or contract board.
- Prototype enemy is one low-cost hostile drone using swept movement in a flat arena, with a visible warning beacon and dodgeable strike. A downed player self-recovers in 15 seconds or a nearby teammate rescues sooner; no credit/cargo loss. No pathfinding, complex animation, or advanced enemy AI before core testing.

- Economy baseline: preserve prototype fixture, add a separate authoritative campaign ledger opt-in. Shared credits/functional gear, fixed crew size, scaled sources, personal earned cosmetics. Exact shortfall advance recouped from later loot, reserves protect current frontier earnings, not prior surplus. Physical gate after boss and ship purchase; optional destinations only after verified physical gate. No real-money gambling or replayable reward inflation. Shared companion unlocks are a tuning choice pending owner review. Older boss-only route helper is explicitly legacy, not runtime navigation. Values and effects provisional until engine playtests.

- Owner approved unlimited repeat farming without bypassing gates: 60s salvage, 90s mobs, 300s cleared boss, repeat credits half rounded up, fresh renewable cleanup contracts and earned cosmetic tokens. Preserve separate first-pass economy and recovery offset, no replayed story rewards. Times/percentages proposed tuning defaults; 64-bit technical storage bound only.
