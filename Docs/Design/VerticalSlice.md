# Galactic Dump — vertical slice design v0.1

**Status: design specification, not implemented.** Original 1–4 player chapter proposal for the 20–30 minute vertical slice. The small prototype yard remains the immediate engineering milestone. The following layout, enemy tuning, progression gates, boss, ship, mini-world and audio/UI cues require UE Editor implementation and PIE validation; only the portable rules and source systems listed in `PROJECT_STATE.md` exist today. All new numbers are first-pass tuning hypotheses.

## 1. Player promise

“Get paid to clean up the galaxy; discover that the trash fights back.” A worn municipal ship has lost power on a junkyard moon. The crew cleans a salvage lane, unlocks heavier salvage, disables a rogue compactor made of junk, and returns with enough cargo to leave.

- One shared job, one visible credit balance, one shared vacuum tier; no mandatory classes, solo-compatible.
- Players alternate scavenging, combat, selling, navigation and saving teammates without choosing a role.
- Every ~2–4 minutes, a new affordance or visible outcome: first sale → upgrade → heavier junk → contract bonus → boss reveal → extraction.
- A player who is downed, lost or disconnected must not permanently block the crew. No mandatory synchronized switches in the main route.

## 2. Beat sheet and completion gates

| Target time | Room / beat | Player experience | Gate / reward |
|---|---|---|---|
| 0–3 min | **Dispatch Bay** | Learn look/move/use vacuum, release, launch at a static impact panel; see rescue prompt as needed. | Pick up and deposit one real scrap piece; no separate tutorial currency. |
| 3–7 min | **Salvage Lane** | Six of eight light scrap pieces are enough to sell a full batch. A sleeping drone wakes only after the first sale or if approached. | Earn 90 credits, buy Magnetic tier 2. Open Press Alley automatically on tier 2. |
| 7–13 min | **Press Alley** | Capture medium scrap, dodge telegraphed drone attacks, use loose objects as projectiles, optionally rescue a teammate. | First 12 sold items award 100 credits; after a further sale the crew can buy Extractor tier 3. |
| 13–18 min | **Crater Shelf** | Heavy junk reveals the arena route; optional secret side detour, return with a mixed cargo batch. | Tier 3 opens the heavy shelf and boss service hatch. Boss entry requires no sale of a particular physical object. |
| 18–24 min | **Compactor Pit** | Fight the Garbage Golem by stripping unpowered shield plates, venting pressure and launching scrap into the exposed core. | Defeat boss; unlock departure signal. |
| 24–28 min | **Dispatch Bay** | Crew sells remaining cargo, checks recap, takes the warp-ready ship. | Persist chapter clear and shared balance/tier; chapter ends. |

Target is the first-play median, not a timed failure condition. Experienced players may finish faster. Optional branch adds ~3–5 minutes and is not part of the main gate. During first pass playtests, measure the main route without the optional branch separately.

## 3. Graybox plan

Top-down, single continuous playable map; ground heights shown in meters. Unreal positions use cm. North is +X, east is +Y. Each room is a bounded rectangular blockout, connected with a ≥4 m wide doorway/free lane; all main traversal is on foot with normal movement, no jumping required.

```
                          NORTH (+X)
                        [Compactor Pit]
                          36m x 34m
                              ||
                 [Crater Shelf: 34m x 24m]----[Magnet Mile]
                              ||                 optional loop
                 [Press Alley: 30m x 22m]--------+
                              ||
                 [Salvage Lane: 26m x 22m]
                              ||
                  [Dispatch Bay: 22m x 18m]
                          SPAWN / SHIP
```

| Zone | Suggested center (X,Y,Z), meters | Geometry and sightlines | Fixtures |
|---|---:|---|---|
| Bay | (0, 0, 0) | Clear space and bright ship door facing salvage lane; no moving hazards or enemies. | Four spaced starts; recycler; upgrade point; loaned launch-test block; exit signal. |
| Salvage Lane | (25, 0, 0) | Two rows of junk with 5m aisle; 1.5m cover piles, one visible charging dock. | 8 light scrap (2kg, 15 credits), drone #1 near far end. |
| Press Alley | (53, 0, 0) | Two parallel 4m-wide lanes with shared cross-links; serve as escape route around a blocked enemy. | 6 medium scrap (9kg, 35 credits), recycler, drone #2; optional inactive decorative presses (no moving collision in MVP). |
| Crater Shelf | (85, 0, 0) | Long ramp 1:6 slope up 1.5m; low cover; sightline to boss door. | 7 heavy scrap (25kg, 70 credits); no extra combat required. |
| Compactor Pit | (123, 0, 1.5) | Level circular/octagonal floor, central boss, clear outer ring, three low cover pillars at 120° intervals. Door stays open until activation. | Reusable training ballast; three shield anchors, three pressure vents, visible exit. |
| Optional loop | (73, 26, 0) | Short side path and one-way return into upper alley/shelf; at-grade, readable from entrance. | Cosmetic pickup, two stationary magnetic platforms, no progression-critical credits. |

Room extents need practical clearance during blockout. Treat centers and footprints as starting proposals, not collision-perfect CAD. Build rooms from cubes, ramps, sky or one consistent light source, placeholder props and color-coded signage. Leave ±1m additional clearance around maps' corners and all moving actors. Avoid dynamic piles of dozens of physical bodies: decorative garbage is static, interactive scrap has distinct readable silhouettes and only the listed quantities.

### Navigation and accessibility

- Green striped signage = return/recycle; yellow arrow = forward route; violet triangle = optional; each also uses text/icon/shape to avoid relying on color alone.
- Ship and two tall towers visible across exterior lanes. Main door signage shows exact requirement (e.g. “Magnetic vacuum required — 90 credits”).
- After first sale, the recycler in Press Alley reduces walking backtracking. Nearby players see live cargo count (0–6), sale credits and progress; any player can sell, only host buys for the entire crew under current policy.
- No instant-kill pits, mandatory narrow ledges or unexplained controls. Danger cues combine sound, shape/flashing beacon and ground telegraph, avoiding rapid strobe. Any dynamic accessibility controls are future UI work.

## 4. Economy and anti-softlock

Reuse existing portable constants. Main route begins at Rusty (tier 1) / zero crew credits; cargo six slots shared.

| Milestone | Suggested batch sequence | Crew credits after purchase / remaining |
|---|---|---:|
| Tier 2 | Sell 6 light ×15 = 90, buy tier 2 at 90 | 0 |
| Tier 3 | Sell remaining 2 light ×15 + 4 medium ×35 + one-time 100 contract bonus = 270; buy tier 3 at 220 | 50 |
| After tier 3 | Sell remaining 2 medium ×35 + 7 heavy ×70 in batches of ≤6 | 610 |
| Optional tier 4 | Buy Gravity at 450 only if host chooses (not a chapter requirement) | 160 |

Minimum route deliberately contains more than one legal batching sequence. Contract pays once on crossing 12 sold items regardless of batch size. Schedule boss access on tier 3 rather than exactly 21 sales; save leftover scrap for next chapter according to the eventual persistence design.

- Intro light scrap can be sold; tutorial impact block cannot be sold or counted toward the contract. Implement a separate non-sellable, reusable type or no-scrap-destroy reset. Do not implement it by giving fake zero-price scrap to the existing positive-value ledger.
- Arena ammunition is a bounded, replenishing loan supply (e.g. three 2kg blocks and two 9kg blocks, maximum five live). It is non-sellable and does not count for contracts. Lost or outside-world ammo is returned to a rack on a 3 s cooldown. Thus sold salvage cannot prevent finishing a fight.
- Progression scrap that leaves accessible bounds must be reset at its original spawn or an accessible rescue pad (same unique actor/ID, never clone or reward twice). The prototype yard now has source-only out-of-bounds recovery; adapt this to the chapter bounds and validate before releasing the map.
- Upsell cosmetics only outside core credits, and no real-money purchasing/gambling. No mandatory grinding, respawning resource farm or penalty on downed players.

## 5. Encounter design: drones and cooperation

First encounter uses one existing prototype hostile drone. The second is a distinct spatial setup, not a new enemy implementation: approach from an alcove and use the adjacent lane to avoid being cornered. Enemy count starts at two total in the level; do not spawn more by player count until PIE performance and balance are measured. Test existing 60 HP/20 damage, 0.75 s windup, 160 cm strike, 1.5 s cooldown; each is a hypothesis until combat feels fair.

Co-op opportunities:
- One player holds/launches; another returns scrap to the recycler. No locked roles.
- Shielded junk piles leave two approaches, allowing a player to draw a drone away while another collects. AI initially has no navmesh; pathfinding/avoidance must be validated before adding narrow corridors.
- A downed teammate can be rescued by a standing player within the supported range; retain automatic 15 s recovery as solo/all-downed fallback. Safe cover near encounter entrances.
- Shared tether exclusivity and one sale payout per batch are authority requirements. Race deposits to test whole-state authority; failed deposit must not destroy physical scrap.

## 6. Original boss: Garbage Golem, “The Municipal Reclaimer”

A rogue scrapyard compactor wrapped in three asymmetrical welded scrap plates. Silhouette: bulky rolling chassis, one giant sorting claw, three square hazard shutters, amber pressure gauge. It mistakes the crew for unsorted waste. No licensed or existing game assets. Implement as authored mechanical encounter, not general navmesh AI.

**Arena activation:** crew steps through gate and starts the machine from a large button. If only one active player, all mechanics remain possible solo. Respawn/auto-recovery does not reset phase progress. Use a finite state machine with explicit state entry timers, server-owned target/windup, and one award guard.

| State | Mechanical loop | Telegraph and safe response | Exit |
|---|---|---|---|
| **Calibration** | 2 s stationary scan; reveals three anchor plates. | Rotating amber panel, voice/text “MATERIAL DETECTED.” Players spread out. | Timer expires. |
| **Shielded sorting** | Every 3 s targets a standing player and winds up a sweeping claw; afterward opens one magnetic latch. During latch-open window, a nearby tier-3 tether can remove its 18kg plate; stripped plate is marked once. | Broad ground arc + 1.25 s beacon/audio cue. Move out; other crew can use opened latch. | Three unique plates removed. |
| **Pressure release** | Tracks one standing player with a 1 s predicted marker then slams. Three exposed vents cycle active, in order; one launched hit on the currently active vent disables it. | Stripe each active vent with large projected shape and glow. Evade marked slam, collect loaner ammo. | Three distinct vents disabled. |
| **Exposed core** | Alternates 2 s vulnerable window with 2 s cooling, light sweeping attack. Damage only from server-confirmed intentional launched impacts during vulnerable state. | Core opens with cyan hexagonal shape + descending tone; claw telegraph remains amber. | Core HP reaches zero. |
| **Shutdown** | All damage/hazard timers canceled; pressure settles, exit signal appears. | Green rectangular “JOB COMPLETE” flag and sound; result panel. | Crew returns to Bay; one persisted chapter unlock. |

Initial boss tuning: 2kg launcher block deals 14 by existing damage model; 9kg block deals 28. Start core HP at 84 solo, add 28 per additional **active** player present on arena activation (84–168 HP); do not recalculate mid-fight or require exact player count. Main challenge is preparing shots and timing windows, not bloated hit points. Max boss hit damage 25 suit integrity; 3 s recovery grace after being revived. Keep boss predictable and readable from multiple positions. If a phase exceeds 90 s without progress, show one short contextual hint; after 180 s allow assist mode with longer open windows, no extra rewards or shame indicator.

**Implementation boundaries:** current vacuum can pull physical scrap and intentional launch damage already has math tests; plate-grab, unique vents, state-based invulnerability, loan rack, target selection, boss damage and unlock are **new** systems. Use a separate boss actor/phase owner; the generic prototype drone need not own boss mechanics. A plate is not a saleable item and cannot get stuck in crew cargo. A vent hit must be consumed only once; post-destruction overlaps must not grant multiple hits/rewards.

## 7. Optional mini-world: Magnet Mile

One 3–5 minute compact detour off Press Alley, intended to preview later optional locations. The faction's abandoned magnetic conveyor once delivered mailboxes to the wrong planets. Two inactive magnetic platforms form a route: tether three reusable metal markers onto obvious labeled pads (one at a time, solo-capable; co-op parallel). A cosmetic ship decal “Return to Sender” unlocks for the account/crew according to eventual saved cosmetic policy. No functional currency reward and no cash randomness; players can leave at any time, no main route delay. MVP representation is a side corridor with three stationary pads; magnetic moving platforms, decal inventory and persistence are deferred to after the main path passes PIE. Do not require this detour for completion.

## 8. Hub interface and departure (later integration)

Ship is a small, non-combat safe room; it can start as Bay's boxed ship interior. No seamless ship flight required in the slice.

- Contract terminal: current job, 12 sold quota, claimed state, next world prerequisites.
- Shared recycler/upgrade console: cargo slots and value, preview cost, one explicit host purchase, per-player feedback.
- Departure panel: destination card (Galactic Dump | next: Slime Planet), unlock reason; host interaction begins travel countdown, guests can cancel via not-ready state. Mission result shown once.
- Optional cosmetic rack: unlocked decals, colors, preview; no functional benefits or cost in core mission credits.
- Save boundary: server snapshots completed chapter, vacuum tier, balance, claimed contract, cosmetic unlock IDs and schema version; no raw actor pointers, transient timers or loose physics state. Proposed integration only; exact reconnect/travel/save decisions belong to multiplayer and persistence engineering.

## 9. Practical acceptance and telemetry

Log one server-side event per meaningful state transition, not per-frame data; include session ID (not personal data), active player count, chapter elapsed seconds, zone ID and event type. Record numeric state only (credits, cargo count, tier, contract completed, boss state, downed/recovered). Local test logs suffice initially.

| Slice metric / scenario | Initial acceptance target |
|---|---|
| First play, guided only by in-game prompts | 5 sessions each with 1 and 2 players; median 20–30 min, at least 4/5 independently finish each group. Repeat 4-player sessions after fixing 2-player issues. |
| Initial orientation | 4/5 players sell first batch without external explanation; median time to first successful deposit ≤3 min, first sale ≤7 min. |
| Progression | Tier 2 earned by ≤8 min and tier 3 by ≤15 min median; no waiting for a random spawn or repeat grinding. |
| Boss | Median 4–7 min, every phase independently passes solo and 2-player state transitions; no impossible simultaneous interaction. |
| Co-op | At least one useful split/scavenge/cover interaction observed in most 2+ player sessions; down/recovery never irreversibly traps a team. |
| Loss/lag cases | Drop guest while holding mandatory scrap; disconnect during boss; race deposit/sale and vent hits; late join after contract/boss transition. Exactly one payout and no lost progression-critical object. |
| CPU/GPU | Frame-time measurements on owner's intended hardware in a graybox with Lumen disabled; no frame-rate guarantee before actual profiling. |

Capture why players stop or backtrack, not just completion time. If completion is too quick, improve spatial variation and encounter readability before increasing quotas; if too slow, shorten return paths or extend vulnerable windows rather than adding new grind.

## 10. Build order and definition of done

1. **Gate A**: verify actual UE build and existing yard loop (vacuum, launch, cargo, credits, tier, drone, rescue) with one and two PIE players. Current project has not yet done this.
2. **Gate B**: block out rooms using static geometry; add shared progression triggers; place exact fixed scrap fixture and two same-class drones. Validate economy and all recovery paths.
3. **Gate C**: implement isolated boss state machine with server authority and portable transition tests; validate combat in one and two players before testing four.
4. **Gate D**: add simple results/departure and chapter save; late-join/reconnect tests. Add optional Magnet Mile only after no main-route blockers exist.
5. **Gate E**: replace placeholder art/audio incrementally, add accessibility prompts and playtest instrumentation. No final visual, gameplay or performance claims before execution.

Deliverability: one fully traversable original chapter, repeatable start-to-finish, with an observed 20–30 minute player experience and clear handoff to chapter two. Unimplemented features must stay marked proposed; do not count graybox plans, portable tests or generated geometry as verified UE gameplay.
