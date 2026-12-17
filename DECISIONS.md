# Decisions
- UE 5.6 provisional association: no UE installation in current cloud; validate when owner installs.
- Shared crew wallet and tier; host-only purchase initially. Revisit cooperative voting and dedicated servers after testing.
- A single server-side tether rather than inventory is the first experiment; avoid premature inventory complexity.
- Basic engine shapes and legacy input are temporary, zero-asset setup. Enhanced Input migration is planned.
- Default no Lumen/virtual shadows to favor low hardware requirements; final performance budget pending real profiling.
- Prototype cargo is six shared slots and aggregated credit value, not individual item persistence. E deposits; F sells. Any crew member may sell, only the host spends. First 12 sold items grant 100 credits exactly once; payout is automatic to avoid race-prone claim RPCs. This does not replace later ship storage or contract board.
- Prototype enemy is one low-cost hostile drone using swept movement in a flat arena, with a visible warning beacon and dodgeable strike. A downed player self-recovers in 15 seconds or a nearby teammate rescues sooner; no credit/cargo loss. No pathfinding, complex animation, or advanced enemy AI before core testing.
- Owner-approved global art rule: use distinctive dominant color identities across equipment tiers, planets/worlds and other gameplay concepts, reinforced with non-color cues. Specific hue assignments are provisional; see Docs/Design/ColorIdentity.md.
