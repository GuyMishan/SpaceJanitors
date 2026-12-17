# Robotic enemies and companions — concept proposals

**Owner direction (2026-12-17):** Enemy robots should get larger, stranger and cooler over progression, with varied attack roles (melee, electricity, ranged, explosive, support and others). Include both flying drones and hostile ground robots. The owner also proposed upgradable friendly robot companions that contribute attack, defense, support or other utility. All specific names, colors and mechanics below are initial concepts for review, not implemented systems.

## Hostile flying / hover family
| Concept | Color identity | Behavior and read | Counterplay |
|---|---|---|---|
| Scrap Bitter | Rust orange | Little aggressive maintenance drone; claw/ram windup | Sidestep; launch scrap at exposed body |
| Arc Tick | Safety yellow | Short-range zap; antenna and electrical prongs light up | Break range or line of sight |
| Bolt Spitter | Coral red | Ranged plasma-style shot; emitter visibly charges | Dodge projectile, take cover, deflect with launched scrap |
| Boom Pod | Acid lime | Telegraphs a local energy burst; glowing capsules and hazard marker | Leave blast zone; interrupt before detonation |
| Shield Crab | Cobalt | Heavy armored hover/ground hybrid; frontal shield | Flank, cooperate, pull exposed plates |
| Repair Wisp | Mint turquoise | Repairs a nearby hostile unit at a capped rate; visible repair tether | Prioritize or interrupt support |
| Gravity Mantis | Violet | Manipulates loose scrap and pulls objects toward its field | Move around field and interrupt exposed emitter |
| Void Hydra | Midnight indigo/cyan | Large elite floating machine with orbiting components | Disable rotating weak points, then expose core |

## Hostile ground family
| Concept | Color identity | Locomotion and role | Counterplay |
|---|---|---|---|
| Rust Roller | Rust orange | Wheeled maintenance rover, charge/ram | Dodge, launch objects after charge |
| Arc Walker | Safety yellow | Walking electrical maintenance bot | Avoid telegraph, attack while recovering |
| Turret Treader | Red | Tracked security robot with aim-and-fire sequence | Cover, sidestep, attack side or rear |
| Mine Mule | Lime | Four-legged area-denial bot with finite timed energy hazards | Stay mobile, avoid marked zones, interrupt deployment |
| Bulwark Brute | Cobalt blue | Heavy multi-legged armored blocker, slow sweeping melee | Team flank or break armor |
| Fracture Colossus | Deep purple | Huge asymmetric grounded elite with rotating core and gravity disturbances | Learn readable phases, cooperate, disable weak points |

## Progression and encounter design
- Early: small, low-health melee/ram robots and readable first ranged or zap attacks.
- Midgame: mixed ground and aerial enemies, shielded targets, ranged attackers and limited support units, with room to dodge and use the vacuum.
- Late: heavier, stranger silhouettes, layered armor and multi-phase elites; avoid merely inflating health. Match enemy family and material motifs to each world's identity. Non-robotic creatures and bosses remain part of the campaign.
- Air and ground combat roles have distinct motion, warning shape, sound and timing in addition to color. Do not rely on red/green or any single hue to indicate danger.
- Difficulty grows through combinations, readable telegraphs, target prioritization, environmental interaction and teamwork. Limit simultaneously active AI and physics bodies until actual profiling.
- The current stationary target and simple hostile drone remain the prototype. Build and playtest one grounded and one flying archetype before developing the full roster. All names, mechanics, effects and art above are proposals; no runtime implementation or tuning has been verified.

## Friendly modular companions
Players may discover or rescue a small robot, PIP, then unlock functional role modules through gameplay. Friendly robots use warm ivory trim, recognizable smiling cyan face display and a friendly icon, regardless of shell color or cosmetics. The original optional creature-pet concept remains separate; this is a mechanical companion family.

| Model | Color | Function |
|---|---|---|
| PIP | Orange + ivory | Starter helper: follows its owner, signals nearby objects and reacts to the world |
| Bolt | Red + ivory | Attack: contributes small, cooldown-limited fantasy energy strikes against marked hostiles |
| Bastion | Cobalt + ivory | Defense: short protective shield or damage absorption on cooldown |
| Patch | Green + ivory | Support: limited repair pulses, not unlimited healing or a replacement for teammate rescue |
| Magpie | Violet + ivory | Scavenger: identifies nearby salvage, helps carry small objects within a bounded capacity |

### Proposed upgrade loop
- One active companion per player at first; modules can be swapped at the ship workshop. No mandatory companion, no lost progress when it is damaged, and no real-money advantages.
- Tier 1: starter chassis and basic behavior; Tier 2: specialized role module; Tier 3: improved ability, new chassis/attachment and better cooldown or capacity. Role and tier are recognizable by silhouette, icon and color even if players recolor cosmetic panels.
- Obtain robot parts from defeated enemies, completed side missions or exploration; tune workshop costs independently so essentials remain affordable. Avoid automatic money generation, infinite healing, damage stacking, unattended combat or duplicate scrap payouts.
- Companion AI and rewards must be authority-owned; validate target, cooldown, ownership, attack/repair range and cargo transaction. A helper does not sell claimed items or override another player's action. Disconnect/travel behavior and save schema require tests.
- First companion MVP: follow/recall, cosmetic identity, one bounded utilitarian ability, one active companion and safe respawn. Then test attack, defense, repair and collection modules individually before combining them in 1–4 player sessions.

Concept renders were generated for the three families for owner review; the current approved Blender drone is the only enemy art model physically generated so far. No final roster, balance, animations, companion model, or runtime behavior is approved or implemented.
