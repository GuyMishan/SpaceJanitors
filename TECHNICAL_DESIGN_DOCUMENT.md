# Technical design
UE 5.6 provisional; one C++ runtime module. Windows listen-server target. Blueprint/data assets, Enhanced Input, SaveGame, UMG and Steam session integration planned; no dependencies added until needed.
- ASJCharacter: local input -> owned server RPC -> authority aim trace, single-claim tether, force, release, cargo deposit, batch sale, launch; client never supplies price or target actor.
- ASJScrap: server claim and physics with replicated movement, mass and value.
- ASJGameState: replicated FSJCrewSnapshot with credits, vacuum tier, cargo count/value, sold count. Server-only game-thread transactions use portable SJCrewLedger. Failed operations preserve all state; sold count crossing 12 grants a one-time 100-credit contract payout. Client RPC feedback is transient and cosmetic; replicated state is authoritative.
- ASJRecycler: location gate; range and obstruction checks.
- ASJGameMode: server test fixture spawn; ASJHUD: debug-only HUD.
- Host-only functional spending prevents guest grief; dedicated-server purchase policy not implemented.
- Risks: unverified engine API/physics replication, movement jitter, RPC spam limits, loss on reconnect, frame-dependent force response, late join state. No custom physics prediction or save yet.
- ASJTarget: replicated stationary damage target; scrap collision only damages after an intentional server-validated launch, expires after two seconds, and is consumed by first impact. AI, real combat and physics damage validation remain pending.
## Editor tool API references
- https://dev.epicgames.com/documentation/en-us/unreal-engine/python-api/class/LevelEditorSubsystem?application_version=5.6
- https://dev.epicgames.com/documentation/en-us/unreal-engine/python-api/class/EditorActorSubsystem?application_version=5.6
- https://dev.epicgames.com/documentation/en-us/unreal-engine/python-api/class/EditorAssetSubsystem?application_version=5.6
- https://dev.epicgames.com/documentation/en-us/unreal-engine/python-api/class/EditorLoadingAndSavingUtils?application_version=5.6
- ASJDrone derives from ASJTarget, runs a 10 Hz server-only chase, holds a target weak pointer during windup, rechecks distance/visibility at impact, and replicates the beacon flag and movement. No navigation mesh.
- ASJCharacter owns replicated suit integrity; authority releases tether and disables movement on zero, with a server timer for recovery or a nearby standing teammate's rescue RPC. Combat constants/math are portable in SJCombatRules. Movement correction, warning visibility, timing and rescue RPC must be validated in PIE.
- Portable SJCampaignRules implements one-time main objectives/boss clears and optional destination unlocks; future UE server-side travel/save service owns integration. See Docs/Systems/Campaign.md.
- Scrap source hardening adds a consumed latch, reciprocal-claim check and yard-only recovery to preserve finite inventory; RepNotify re-applies physics mass/scale. GameMode restricts fixture to PrototypeYard and adds explicit four-seat admission guard. Drone pursuit favors visible targets with bounded sidesteps. Incapacitation suppresses movement while preserving gravity.
- All source hardening still requires actual UE tests; tracked in Docs/QA/IssueRegister.md. Per-issue fix-agent and independent validation workflow in Docs/QA/IssueWorkflow.md.
