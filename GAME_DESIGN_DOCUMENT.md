# Game design
Two to four friends (or one solo player) are underqualified janitors for a comically incompetent galactic cleaning company. Collect scrap and creatures with a cosmic vacuum, use objects creatively, sell loot, upgrade gear and ship, finish contracts and beat regional bosses.
## Main worlds
| Destination | Time window | New challenge | Boss |
|---|---|---|---|
| Galactic Dump | 0–25 min | Scrap, combat, recycle | Garbage Golem |
| Slime Planet | 25–55 min | Creature capture | King Slime |
| Space Station | 55–90 min | Zero-G, technology | Security Administrator |
| Frozen Moon | 90–130 min | Heavy resources, teamwork | Crystal Worm |
| Living Planet | 130–180 min | Combined skills | Galactic Devourer |
## Optional
Galactic Customs, asteroid belt, arena, black market, zero-G racing, mystery moon, abandoned UFO and vault. Ship as hub with travel encounters, cargo, recycler, shop, contracts, customization, trophies and pets. Optional contracts and secrets; separate functional and cosmetic progression. Cosmetic capsules use earned in-game cosmetic currency, transparent odds, duplicate protection and direct alternatives; no real money or functional advantages.
## Prototype
Prove aim, pull, release, launch, sell and upgrade with a small test yard first. The five provisional tiers are Rusty, Magnetic, Extractor, Gravity, Black Hole. Values are hypotheses pending playtest.

## Approved campaign gates and map
Every world has a unique mandatory physical progression gate, never just a currency threshold. Optional activities never block progression. Target pacing 60% main objectives, 25% exploration/upgrades/combat, 15% optional activities.
1. Galactic Dump (orange/rust): spawn beside broken ship; gather engine, battery, hull parts and navigation system; Garbage Golem guards final component. Visibly repair ship in stages and launch. Map zones: spawn/ship, shop/recycler, scrap fields, power station, robot factory, engine yard, locked vault, boss arena. Ship becomes persistent customizable hub with trophies and companions.
2. Slime Planet (green): sticky atmosphere prevents departure; capture slimes, gather materials, defeat King Slime and build atmospheric purifier to escape.
3. Abandoned Space Station (blue): hostile planetary/orbital defenses intercept approaching ship and force it into station capture/docking area. Restore power, bypass security, unlock rooms, defeat Security Administrator, disable interception and security, recover next-world coordinates and release ship. Exact interception presentation is provisional.
4. Frozen Moon (cyan/white): mine crystals, activate heating, explore caves, defeat Crystal Worm and build advanced power source for interstellar jump.
5. Living Planet (purple): combine acquired abilities, defeat Galactic Devourer, neutralize living core and escape before collapse.
Prioritize first-world map generation and server-authoritative shared staged ship repair. Do not claim playable Unreal map until generated and tested in engine.

## Approved solar system and bounded landing zones
Use one large central sun for the entire main solar system, visible from space and providing coherent directional lighting and visual identity. Planets appear enormous from orbit, but each destination has a fixed landing zone and a handcrafted bounded playable map; no infinite planetary traversal or full spherical terrain simulation. Atmospheric descent/docking transitions convey scale. Target Galactic Dump map footprint approximately 400 x 400 meters, subject to playtesting. Unlock subareas progressively through gear and objectives. Use natural boundaries rather than visible invisible-wall effects: scrap mountains/cliffs/toxic waste, slime acid lakes/dense vegetation, station hull/space, frozen cliffs/blizzards, living organic walls/chasms. Use distant decorative low-detail scenery, LODs and efficient lighting; no unnecessary open-world systems. No loading screens within a landing zone; transitions between destinations are allowed. Fixed ship landing/departure points, revisit previously unlocked worlds, optional secrets requiring advanced upgrades. Keep the sun a visual/navigation landmark, not a playable destination unless separately approved. Prioritize first-world map generation and staged ship repair.

## Approved sequential space navigation
Main destinations are widely separated in space, with meaningful travel segments rather than adjacent planets. Ship navigation HUD and cockpit star map show current position, next authorized destination, waypoint direction, distance and route progress. Main route is strictly sequential: Galactic Dump -> Slime Planet -> Abandoned Space Station -> Frozen Moon -> Living Planet. Unlock next destination only after current world's mandatory gate is completed; server validates crew progression, route selection, travel and arrival, preventing shortcuts, direct flight to locked destinations or coordinate exploits. Locked destinations may appear on map but cannot be selected or reached. Previously unlocked worlds remain revisitable through authorized routes; optional destinations unlock separately and never bypass main gates. Use authored travel corridors and propulsion/navigation range constraints rather than invisible walls; keep distances visually substantial while travel duration is tuned to the three-hour campaign. Optional travel encounters may occur without mandatory repetitive filler. World 3 interception triggers on authorized approach. Exact distances and travel times are provisional pending playtesting.

## Approved revisit side quests
Unlock new optional side quests in previously completed worlds as crew campaign milestones advance. Preserve completed main gates and ship upgrades; never require revisits for main progression. Show new available contracts on ship navigation/contract board. Prefer authored distinct objectives over repetitive grinding; rewards and exact quest content remain provisional. Persist crew quest completion and prevent duplicate one-time rewards.
