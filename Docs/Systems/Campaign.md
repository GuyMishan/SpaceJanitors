# Campaign progression foundation

Status: portable rules written and tested; not wired into the Unreal gameplay, replicated GameState, actual level travel, objective tracking, bosses, or save files yet.

## Original campaign route

Return to the ship hub or revisit any unlocked destination. Progression is shared by the host-authoritative crew. Every main world has one required local contract, followed by its boss. A world’s first boss defeat unlocks the next main world. Repeating an already completed contract, boss, or optional objective is a no-op (no duplicate first-clear grant).

| Main route | Contract intent (content/design only) | Boss | Unlock |
| --- | --- | --- | --- |
| Galactic Dump | Recover the starter scrap allocation | Garbage Golem | Available immediately |
| Slime Planet | Recover or contain escaped specimens | King Slime | Dump boss |
| Space Station | Restore maintenance and reclaim tech | Security Administrator | Slime boss |
| Frozen Moon | Extract frozen debris using teamwork | Crystal Worm | Station boss |
| Living Planet | Resolve a combined clean-up contract | Galactic Devourer | Frozen Moon boss |

### Optional routes

| Access prerequisite | Destinations |
| --- | --- |
| Galactic Dump contract | Galactic Customs |
| 1 main-world boss clear | Asteroid Belt, Arena |
| 2 boss clears | Black Market, Zero-G Racing |
| 3 boss clears | Mystery Moon |
| 4 boss clears | Abandoned UFO |
| 5 boss clears | Vault |

These placements are initial tuning assumptions. No optional activity is necessary to finish the campaign. All remain visitable and record their first completion; rewards are not included in this module. The ship hub is always open in the progression model. Actual travel authorization, transition fees, encounters, and presentation belong to later engine integration.

## Integration contract

`Core/SJCampaignRules.h` stores stable destination IDs and three small progress masks. Contracts and boss clears are main-route prefixes, allowing at most a single completed contract awaiting a boss. Optional progress can include only unlocked side destinations. Invalid save data or out-of-range destination IDs are rejected by state/operation validators.

- Keep one authoritative campaign state per crew/campaign, not per player. Replicate read-only snapshots.
- The host gameplay service validates player permission, destination selection, actual level travel and encounter completion before performing a progression mutation. Never accept a raw client report that a contract or boss is complete.
- Call `CompleteMainContract`, `DefeatMainBoss`, or `CompleteOptionalDestination` once the authoritative objective succeeds. A true return indicates an accepted first clear; a false return must not grant rewards.
- Persist/replicate the authoritative state only. Validate a loaded snapshot before use; reject rather than silently correcting invalid data. A future save schema must version the explicit destination IDs.
- `TravelTo` represents a committed destination change, not a travel request or loading state. Commit it only on successful authoritative travel; failed operations leave the snapshot unchanged.
- `CampaignComplete` is true exactly after all five main bosses and does not depend on optional clears.

The existing 12-piece crew cargo contract is a good starting trigger for the Galactic Dump objective, provided later integration associates that sale with the current destination and guards first-clear reward semantics. No new credits or cosmetics are granted by the portable campaign code.
