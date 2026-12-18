# Campaign economy — implemented tuning baseline
Status: portable C++ ledger and tests implemented in `Source/SpaceJanitors/Public/Core/SJEconomy.h`; opt-in Unreal authority integration in ASJGameState, scrap, targets, character and HUD. The numbers below are testable tuning defaults, not yet gameplay-tested. PrototypeYard retains the previous independent ledger. Do not activate campaign mode on a map that has not been authored and validated.

## Main budgets (shared crew credits, all 5 destinations)
| World | Target main minutes | Scrap sources / pool | Mob sources / pool | Cleanup contract | Boss | Max gross | Vacuum/ability | Suit | Ship/gate | Mandatory | Surplus at full clear |
|---|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|
| Galactic Dump | 25 | 20 / 300 | 8 / 120 | 230 | 100 | 750 | 120 | 80 | 350 | 550 | 200 |
| Slime Planet | 30 | 20 / 500 | 10 / 250 | 350 | 150 | 1250 | 300 | 200 | 450 | 950 | 300 |
| Space Station | 35 | 25 / 1000 | 10 / 300 | 450 | 250 | 2000 | 550 | 350 | 650 | 1550 | 450 |
| Frozen Moon | 40 | 25 / 1500 | 12 / 600 | 550 | 350 | 3000 | 900 | 550 | 900 | 2350 | 650 |
| Living Planet | 50 | 30 / 2400 | 15 / 900 | 550 | 350 | 4200 | 1200 | 800 | 1200 | 3200 | 1000 |
| Total | 180 | 120 / 5700 | 55 / 2170 | 2130 | 1200 | 11200 | 3070 | 1980 | 3550 | 8600 | 2600 |

Sources use stable zero-based IDs unique within each world and source class. Earn credits on depositing then selling scrap, captured slimes, tech, crystals and organic finds. Capture/mine content must be authored as equivalent salvage IDs; creature behavior/mining mechanics are not implemented by this ledger. Mob credits go directly to crew, upon authoritative death, never per player/last-hit. Ground robots, drones and other mobs share this pool; the highest floor(20%) IDs represent premium/heavy resources or elite enemies at approximately 2x weight. The sum is exact after integer rounding. Boss and contract rewards are separately latched. The world-specific price is derived from the authoritative source ID, not client payloads or manually entered values. Repeated spawns, duplicate IDs, retries, invalid worlds and sale requests cannot duplicate payouts. No currency death penalty. Emergency rescue remains free. No launch ammunition costs; a basic campaign-only vacuum pulse (8 damage, 4.5 m, 1s cooldown, 12 with ultimate) prevents selling all ammunition from blocking combat. Recovery of escaped registered scrap uses the same actor/ID, not clones. Actual spawn placement, source masses, collision, KillZ, and enemy health/attack time are engine QA gates.

## Crew scaling and progression
| Crew seats | Resource/mob quantity multiplier (round up) | Base cargo |
|---:|---:|---:|
| 1 | 1.00 | 6 |
| 2 | 1.60 | 10 |
| 3 | 2.10 | 14 |
| 4 | 2.50 | 18 |

The gross credit budget and gear prices stay constant: per-object values shrink as counts increase, rather than multiplying shared income. Lock economy seat count at campaign start; a reconnect must reclaim its original identity and seat, never duplicate cosmetic tokens. Lobby identity binding, save/load and transfer across levels still need engineering; do not infer persistence from in-memory seat state. All main mandatory gear is crew-shared, not multiplied by crew size.

- For each world author at least the cheapest 60% of salvage as pullable by the arriving gear, and the cheapest 60% of mobs as beatable with arriving gear/empty-hand pulse. Premium/heavy finds and elites reward exploration after upgrades. Cleanup contract requires ceil(60% of both source counts) and awards automatically after qualifying sale/kill. Physical story steps remain separately verified.
- Vacuum and suit can be bought before the boss in either order. The next vacuum tier is world-gated (Rusty -> Magnetic -> Extractor -> Gravity -> Black Hole); Living Planet's purchase is the Black Hole ultimate, not a sixth vacuum tier. Suit starts tier 1 and reaches tier 6. Ship starts broken tier 0 and reaches tier 5.
- Boss is blocked until cleanup contract and vacuum/suit upgrades. Ship purchase after boss; next destination unlocks only after the physical objective has been independently validated. No currency-only progression; revisiting completed destinations is supported. Do not use legacy boss-only SJCampaignRules for actual navigation. Sell shared cargo before route change.
- If the minimum route has not earned enough to fund mandatory costs after the boss, one exact shortfall recovery advance funds the ship purchase. Taking it deliberately and then clearing remaining sources does not inflate income: future sale/kill receipts in that same world offset the outstanding advance until paid back. HUD displays gross, net, and offset. Side rewards are unaffected. Never repay from another world's budget, never charge interest.
- Reserve only the portion of current frontier earnings not yet used on mandatory gear (clamped to remaining cost). Prior-world surplus and earned side rewards remain spendable immediately after world 1. Optional purchases cannot consume protected frontier earnings. Each world funds its own mandatory gear on the minimum route even if entering with zero credits.
- Story progression and economic completion should take approximately 180 minutes (world targets above), 5–6h for completionists. Aim first upgrade within 5–8 minutes, meaningful upgrade or payoff every 5–10 minutes. Measure first upgrade, source throughput, travel, combat, boss duration and total time in PIE; targets are not measured results. Tune enemy health/spawn routes, masses, reward tables and prices from tests, not by requiring re-farming.

## Functional upgrade catalog
Engineer sells world-specific core gear above, plus the following optional modules (shared, available after clearing a world, previous unlocked modules purchasable at any later engineer).
| Upgrade | W1 | W2 | W3 | W4 | W5 | Effect per module/tier |
|---|---:|---:|---:|---:|---:|---|
| Vacuum module | 60 | 90 | 120 | 160 | 220 | +5% range and +3% pull acceleration, additive |
| Suit module | 60 | 90 | 120 | 160 | 220 | +2 percentage points mitigation (main suit upgrade +5 pp, combined max 35%) |
| Ship module | 60 | 90 | 120 | 160 | 220 | +1 shared cargo slot; travel speed +3 pp per module and +8 pp per main ship tier (flight consumer pending) |

Each token represents a complete one-time module, not repeatable additive purchases. Total all 15 modules 1950 credits. Ultimate enables 250kg pull limit and 12-damage fallback pulse. Vacuum stat and suit damage consumers and cargo capacity are wired in source; ship speed is pure tuning only; spacecraft, NPC purchase UI and effects must be connected and playtested. Companion tracks: Attack (red), Defense, Support; discover/unlock one crew-wide role at tier 1 through optional revisit quest in worlds 1/2/3 respectively. All seats may equip the unlocked tracks, one active companion per seat (equip/AI pending); fixed role colors, all flying and small. Tier 2/3/4 cost 120/240/440 credits per track, unlock by reaching worlds 2/3/4. Each tier's strength factor 100/125/150/175%; actual role damage, shielding, collection/support cadence and visual assets require implementation and owner review. Total three tracks 2400. No free starter. Prices are shared unlocks, not per-player purchases.

## Optional activities
Five distinct revisit quests pay 250/300/350/400/450 (1750 combined), plus 90 personal cosmetic tokens per player per quest. Revisit only after the respective physical gate is completed (world 5 after ending), side quest verified by server, one payout per world. Author specific tasks (e.g. rescue a companion, restore a station, find a relic); do not require revisits to finish.
| Optional route | Main physical gates cleared | Credits |
|---|---:|---:|
| Galactic Customs | 1 | 100 |
| Asteroid Belt | 1 | 100 |
| Arena | 1 | 125 |
| Black Market | 2 | 125 |
| Zero-G Racing | 2 | 125 |
| Mystery Moon | 3 | 125 |
| Abandoned UFO | 4 | 150 |
| Vault | 5 | 150 |
One-time optional route total 1000, plus 10 cosmetic tokens per player each. Customs moved after physical ship repair to prevent leaving world 1 early. Actual optional map travel, objective validation and route authoring pending. Main + all optional income 13950; mandatory 8600 + optional modules 1950 + companion tracks 2400 = 12950, remaining 1000 credits. Main-only player cannot buy every optional item, but no optional task blocks campaign.

## Cosmetics, capsule machine and customization
Personal earned-only cosmetic tokens cannot exchange into or out of crew credits. Every seat earns 25 per world contract, 25 per boss, 10 per gate, 90 per revisit quest and 10 per optional route (750 after all main/revisit activities, 830 incl. eight routes). Six skin SKUs per world/30 total, provisional categories suit, helmet, vacuum finish, ship paint, decorative decal and companion cosmetic. Two at 20, two at 25 and two at 30 tokens per world; direct total 750. Capsule 15 tokens from an unlocked world pool; all unowned items equally likely, live odds 1/N, no duplicates, show remaining pool, price and odds before purchase. When exhausted, disable capsule and direct purchase. Random draw is server-only; no real-money gambling, credits conversion, trade/transfer, loot advantages, loss penalties or functional effects. All skins obtainable via direct purchase without randomness, or for 450 if choosing capsules; excess tokens are harmless, no grinding necessary. No starter companion, cosmetic ownership does not unlock a gameplay companion. Equip/render application, actual SKU art and seat-owner validation from UI need implementation.

## Evidence (cloud portable test, not playtest)
- 32 scenario runs: 1–4 crew sizes, 60/70/80/100% source coverage, cheap-first and premium-first. All clear all five worlds; 60% surplus 0–154, 70% 25–727, 80% 138–1351, 100% exactly 2600 before optional purchases. Shortfall advance covers any mandatory gap, largest tested total advances 1309 over cheapest route; full revisits recoup it without increasing full income.
- Exhaustive extrema math: sort each of 20 world/crew configurations by actual object value; cheapest exact quota covers pre-boss vacuum+suit. Sum source pools exactly. Full clear at each crew size can buy everything, including all 30 direct skins per seat, and has 1000 credits/80 tokens per seat remaining. With one active companion per seat, shared pricing remains crew-neutral.
- 1000 fixed-seed randomized campaign transaction runs include invalid/replayed source IDs, locked destinations, duplicate sales/purchases/capsules, optional spending, quotas and gate ordering. Additional explicit regression: early optional purchases, all quota clears, minimum route then revisit all remaining sources, net cargo after advance, all side routes and module purchases at later shops. All portable suites and UBSan must pass before claiming verification.
- Engine acceptance unresolved: author every source ID exactly once per world (no non-recoverable mandatory resources); test all five physical gates, NPCs, skin ownership/equip, saved economy across travel/reconnect, 1/2/4 player simultaneous actions, no-ammo boss win, loot recovery and combat/time measurements. Campaign mode stays opt-in/disabled until these are proven. No engine performance, pacing or multiplayer result claimed.
