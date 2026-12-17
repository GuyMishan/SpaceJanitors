# Technical design
UE 5.6 provisional; one C++ runtime module. Windows listen-server target. Blueprint/data assets, Enhanced Input, SaveGame, UMG and Steam session integration planned; no dependencies added until needed.
- ASJCharacter: local input -> owned server RPC -> authority aim trace, single-claim tether, force, release, sale, launch; client never supplies price or target actor.
- ASJScrap: server claim and physics with replicated movement, mass and value.
- ASJGameState: replicated shared credit balance and vacuum tier, server-only mutation via portable SJRules.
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
