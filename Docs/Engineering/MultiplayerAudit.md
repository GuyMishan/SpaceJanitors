# Multiplayer engineering audit — pre-PIE prototype

**Scope:** Source observed at the sixth checkpoint (prototype cargo, suit rescue and hostile drone), including C++ actors, portable rules, project configuration and the editor yard script. This is a static review, **not** UHT, UnrealBuildTool, PIE, packaged multiplayer, collision or physics verification. No Unreal runtime is available in this environment. Findings distinguish observed code/constraints from associated runtime hypotheses.

## What is already sound at source level

- Authority is checked before crew ledger mutations, scrap claims/launch damage and drone/suit damage. Clients send action intent instead of a claimed price, object reference, damage value or player location. Server traces and range checks resolve actions.
- Shared ledger operations read, validate and write in a single game-thread call. In particular, the contract bonus is determined by crossing the sold-count threshold, rather than each client independently granting a reward.
- Scrap has a single claimed-by reference, and character unpossession/end play release claims. A successful rescue changes suit integrity immediately, so a second sequential rescue no longer finds a downed player.
- Existing replication declarations cover crew snapshot, held scrap, claim, mass/value, suit integrity, target health and drone beacon; movable physics and drone movement are configured for replication. These are implementations to verify, not evidence of in-game network correctness.

## Highest priority before calling the game playable

| Priority | Source finding | Impact / minimal action |
|---|---|---|
| P0 | Unreal compile and execution have never run. Targets explicitly specify UE 5.6 include order; generated headers, engine APIs, reflected declarations and Python editor calls remain unverified. | Generate Windows UE 5.6 Editor target and compile with UHT/UBT, then build Development game. Resolve actual compiler diagnostics first; do not speculate that a portable-header build validates engine code. |
| P0 | Finite resources are required for progression: eight tier-1 pieces worth 15 each and 90-credit first upgrade. No recovery/respawn exists for scrap launched or carried outside the usable arena. Yard script walls are only 200 cm high; launch impulse changes velocity by 1,400 cm/s. | Losing three of the eight light pieces before upgrading can permanently block the first tier purchase; no 12-item contract reward can be earned with five light pieces. The source confirms the lack of recovery and arithmetic; the over-wall trajectory requires PIE testing. Store initial safe spawn location per scrap; server detects out-of-bounds and restores actor/velocity/claim/armed state without minting extra items or credits. Add an intentionally lost-item test. |
| P1 | `ASJCharacter::ServerDeposit_Implementation` grants ledger value, releases claim, then calls `Destroy()` without checking its result. `AActor::Destroy` is a latent operation and may fail on an indestructible actor. | No duplicate payout has been demonstrated; ordinary dynamically spawned scrap should destroy successfully and authority calls serialize. Harden future Blueprint variants: reserve a server-only consumed flag (exclude it from acquisition, damage and use), validate ledger then commit exactly once, and remove/hide consumed item even if destruction refuses. Release reservation on ledger failure. Never merely add a second credit on retry. |
| P1 | `ServerSetVacuum` uses a reliable RPC on both button edges, but accepts all requests and has no idempotence/rate bound or active-intent timeout. Reliable action RPCs also queue before server-side cooldown rejection. | A stuck input or disconnected player until timeout can hold a claim; a spamming client can add queue/CPU contention even though action cooldown protects ledger. Add local edge-only state, server no-op on redundant toggles, modest per-connection rate gate, ensure deactivation is always accepted, and release on possession lost. For robust hold behavior, later use bounded sequence-numbered unreliable intent heartbeat + timeout rather than unreliable release alone. Test focus loss, disconnect, packet loss and fast toggles. This is a resilience risk, not an observed exploit. |
| P1 | `ApplyHazardDamage` stops and disables character movement at zero integrity; `Recover` always enters walking. When downed mid-jump or off a ledge, disabling movement can leave body unsupported until recovery. | Test airborne down/recovery first. Either disallow downed floating by applying safe grounded/downed behavior with server-controlled gravity, or keep falling and suppress all movement/jump while downed. Preserve server authority, avoid movement-mode prediction conflicts. Only recover to a walking state when grounded; otherwise fall. Ensure auto-recovery still works if a controller is gone without sending meaningless owner RPCs. |
| P1 | `ASJDrone` chooses nearest standing pawn within distance before checking path; it walks directly with swept location and no detour. A blocked pawn can monopolize pursuit. | Drone may remain stuck against solid geometry, scrap or recycler; no proven live obstacle behavior. For the simple yard, prefer nearest visible target and add a bounded short sidestep/retarget after a blocked sweep; later navmesh or flight path logic. Test target ducking behind a wall during windup, blocked routes, cooldown, simultaneous destruction/strike. |
| P1 | Upgrade permission requires server-local controller. | Intentional host-only spending protects shared credits but guests cannot upgrade while host is AFK/downed and dedicated servers cannot upgrade at all. Keep listen-host policy explicit for this prototype. Before dedicated/host migration, define server-owned role or crew vote with validated identity, ensure only one purchase per decision, and choose reassignment on disconnect. |
| P1 | No explicit 1–4 player admission flow, session discovery, reconnect-state policy, travel-state ownership or migration. Four player starts do not enforce four players. | Do not claim online multiplayer beyond eventual PIE proof. Prior to external tests, implement a server-side four-player connection cap via game session/admission checks, a listen-host/join workflow, and decide what a reconnect receives. Persistent mission progress must not live only in a level GameState. Avoid Steam integration until local/LAN transport has been tested. |

## Targeted source notes and next fixes

1. **Physics ownership / visual fidelity.** `SJScrap.cpp` enables root physics and actor movement replication, with force and impulse calls on the server. Verify UE's actual physics replication behavior and local prediction under delay; don't add local force application just to make the client smooth. Check body mobility explicitly, and verify mass override and scale on remote clients, including late join. Scale/mass are set only in `BeginPlay`; if runtime replication or later Blueprint changes alter MassGrams, use a common setup helper and RepNotify instead of relying on BeginPlay to reapply the new configuration. Server remains authoritative. Check cube contact while approaching a pawn, and compare release velocity.

2. **One-sided tether claims.** Tick checks `HeldScrap` validity but not reciprocal `ClaimedBy == this` before applying force; action methods do check ownership. Current release paths should preserve both sides. Add an early reciprocal-claim check so a stale character reference can never continue applying force when a later recovery or respawn changes owner. Audit all future exit paths and verify release on voluntary disconnect, map travel and pawn destruction.

3. **Launch and collision.** Armed launch expires after two seconds; the first collision consumes the opportunity (including a floor, wall or incidental object). This intentionally avoids repeated damage, but an already touching body can arm on an immediate contact and a fast launch can tunnel on a thin target. Test actual Chaos contact behavior; if necessary add launch-clearance checks, sane collision filtering and CCD only for launched objects. Re-acquiring armed scrap currently cancels the attack; choose and document whether interception is an intended cooperative action. Do not expose arbitrary damage RPCs.

4. **Aim and trace consistency.** Server uses `GetBaseAimRotation` and fixed camera-component location; remote pitch/turn and world collision are not yet validated against first-person client crosshair. Test head-height, vertical aiming, standing behind a wall and camera position on slopes. Explicitly set yaw behavior/input direction if character actor forward and player view disagree in PIE. Do not trust a client-provided aim position or unbounded rotation to bypass the server trace.

5. **Replication/event ordering.** Crew snapshot is one replicated struct, but owning-character HUD feedback RPC and GameState replication travel on different actors. Do not assume HUD has the new credits at the exact moment a feedback message arrives. Use replicated state as source of truth and display the server-calculated reward/message independently; test a late joiner and packet lag. Rapid beacon on/off can be coalesced or delayed; future telegraphs should use a replicated strike deadline plus synchronized server time for predictable client rendering. Beacon alone doesn't expose a strike target.

6. **Action feedback.** Failed/suppressed launch and shared 0.25 s action cooldown silently return. During prototype tests distinguish no ownership, out-of-range/blocked LOS, cooldown and invalid state, rather than making latency feel like broken controls. Prefer bounded status codes and local presentation over many reliable free-form strings. Don't add reliable RPC feedback to every frame or miss.

7. **Downed state presentation.** Suit integrity is replicated but remote teammates currently have no distinctive body state or rescue range indicator beyond debug HUD. Use a RepNotify for presentation (downed color/posture/marker) and local UI derived from actual replicated data; replicated movement mode remains authoritative. A server timestamp can drive the downed countdown. Keep the rescue shortest-distance selection deterministic enough for UX when multiple teammates are down, or use a server-validated aimed target so the rescuer understands whom they help.

8. **Fixture ownership.** GameMode defaults to spawning the prototype arena content whenever its BeginPlay runs. This works only for the intended yard. Before adding campaign maps, select a yard-specific mode/fixture or explicitly gate the map; otherwise every destination will spawn identical NPCs and scrap. Check startup map assignment and packaged asset cooking, as the generated yard is not yet present in the repository.

## First multiplayer test run (pending)

Test in this order: a clean editor build, single-player PIE, two players as listen server with one guest, four players as listen server, two separate packaged Windows processes. Keep a log with UE version, commit, map, game mode, test role and result; record screenshots/logs for every failure. Repeat observable tests under artificial lag/loss using UE network emulation, including a 100–150 ms RTT scenario and moderate packet loss. Do not report an engine test as passed unless it actually ran.

| ID | Role and action | Expected invariant |
|---|---|---|
| N01 | Host and guest walk, jump, turn and aim at same cube; try through wall and above/below. | Crosshair maps to server trace; no through-wall pull; replicated pawn positions converge. |
| N02 | Two players hold vacuum on same unclaimed cube simultaneously, release winner, reattempt loser. | Exactly one server claim/force source at a time; claim releases; both replicas converge. |
| N03 | Drop while holding, close game window, unpossess/destroy pawn, then attempt as another crew member. | No indefinite ownership lock; no continued pull from disconnected/downed pawn. |
| N04 | Deposit one scrap near recycler from both clients; full cargo and simultaneous next deposit. | One value per physical actor; count never exceeds six; failed deposit leaves scrap usable. |
| N05 | Simultaneous sell, repeated sell, threshold crossing, and host/guest upgrade attempts. | Credits conserved; one threshold bonus; one batch sale; guest cannot spend with current policy; no negative balance. |
| N06 | Launch at target with light/medium/heavy scrap; wall intercept; expire; immediate regrab. | One server-approved damage event per valid launch, health and disappearance converge; no damage after expiration. |
| N07 | Throw upward/outside bounds and drop below floor; attempt to finish first upgrade. | Current missing recovery should be logged as a failure if reproduced; after fix, lost piece returns once, no resource minting. |
| N08 | Start attack, move beyond contact range or obstruct target before strike. | No damage if recheck rejects; one hit on intended pawn if standing/in-range/visible; beacon visible before contact at acceptable latency. |
| N09 | Five valid hits on guest while airborne/grounded; hold scrap when disabled. | At zero, no movement/action accepted, tether releases immediately; gravity/grounding behaves as intended; remote HUD converges. |
| N10 | Rescue with host, guest, two simultaneous rescuers; rescue beyond 300 cm or through wall; allow 15 s auto recovery. | Exactly one valid recovery; blocked/remote rescue refused; assisted 65 vs auto 40; 3 s protection; movement resumes correctly. |
| N11 | Guest joins mid-cargo, upgraded tier and drone windup; disconnect and reconnect. | Late join sees current authoritative ledger, state, actors and beacon; no duplicate cargo; disconnected pawn cannot block claims. |
| N12 | Focus-loss during vacuum, rapid input toggles, repeated actions, packet loss and high lag. | No stuck tether after timeout/fix; no duplicate ledger, reliable buffer blowup or long control stall. |
| N13 | Attempt fifth join and cross-map transition when enabled. | Current four-player admission/travel policy gap identified; after implementation cap is enforced before spawn, inventory/mission state persists only according to explicit policy. |

## Official reference context

The static review uses the following Epic documentation only to identify networking and lifecycle risks. The links do not establish that the project's behavior has been runtime-tested.

- AActor::Destroy behavior (latent destruction, return result): https://dev.epicgames.com/documentation/unreal-engine/API/Runtime/Engine/GameFramework/AActor/Destroy?application_version=5.5
- Remote procedure call reliability and owner-based execution: https://dev.epicgames.com/documentation/en-us/unreal-engine/remote-procedure-calls-in-unreal-engine
- Replicated object execution order, including actor/RPC ordering: https://dev.epicgames.com/documentation/en-us/unreal-engine/replicated-object-execution-order-in-unreal-engine

**Conclusion:** The portable rule implementation is a solid starting point for transactional cargo and combat, but there is no verified engine build, network session or gameplay result. Prioritize the engine compile, two-client test, resource recovery, possession/claim cleanup and reliable-input behavior before extending the campaign.

## Follow-up triage for parallel fix work

At report handoff, the root agent's in-progress source diff already contained a consumed latch, out-of-bounds scrap reset, reciprocal claim check, and idempotent/rate-gated vacuum start. These mitigate the initial P0 resource-loss/P1 transaction and claim findings **in source only**; N02–N07 and N12 remain mandatory engine tests. In particular, normal physics replication after teleport and reliable-buffer/focus-loss behavior have not been measured.

Independent tickets:

| Ticket | Severity | Smallest separate scope / validation |
|---|---|---|
| MP-04 | Medium | SJCharacter: prevent airborne downed freeze using a gravity-preserving, action-disabled mode with correct grounded recovery; test N09/N10. Do not remove rescue or change health economics. |
| MP-05 | Medium | SJDrone: ignore obstructed pursuit targets and choose an alternative visible player/short bounded avoidance behavior; test N08. Do not add a navmesh dependency for this arena. |
| MP-06 | High before external play | GameMode/game-session config: explicit server admission limit of four players; validate 1–4 connections and a fifth refusal (N13). |
| MP-07 | Medium before additional maps | GameMode: gate fixture to the prototype yard explicitly while maintaining the documented manual setup; verify fixture only spawns in intended map (N13). |
| MP-08 | Medium if runtime spec changes | SJScrap: shared scale/mass init helper, RepNotify on MassGrams if exposed at runtime, explicitly movable physics root; test late join and changed mass (N11). Static config only would also be a valid design decision. |
| MP-09 | Low | HUD/character: identify suppressed-action feedback and preserve authoritative replicated counters under event reordering (N05/N12); defer unless confusing in playtest. |

UE compilation/PIE itself is the blocking verification ticket, not a speculative code fix. Dedicated-host permission, long-term input heartbeat, navigation and campaign persistence are architecture/design decisions that should not be rewritten merely to clear a static-audit concern.
