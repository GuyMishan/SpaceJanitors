# MP-06 — Four-player admission limit

**Status:** Source fix implemented; Unreal verification pending.

`Config/DefaultGame.ini` explicitly configures the default engine GameSession's `MaxPlayers=4`. `ASJGameMode::Login` additionally counts existing player controllers before spawning another one via the base implementation. This is a final server-side admission guard, so a permissive session option or multiple clients passing the earlier pre-login stage cannot by itself let a fifth controller through. The host and any spectator/split-screen player controllers consume the same four-seat limit. Legitimate joins below capacity still use the inherited engine login/authentication path.

The virtual Login signature and world player-controller count are documented in accessible nearby Unreal API versions. The 5.6 documentation URLs could not be retrieved during this session; this does not substitute for an actual 5.6 engine compile. No online session discovery, seamless-travel admission policy, or authentication changes are included.

API references:

- https://dev.epicgames.com/documentation/unreal-engine/API/Runtime/Engine/GameFramework/AGameModeBase?application_version=5.5
- https://dev.epicgames.com/documentation/unreal-engine/API/Runtime/Engine/GameFramework/AGameModeBase/Login?application_version=5.8
- https://dev.epicgames.com/documentation/unreal-engine/API/Runtime/Engine/Engine/UWorld?application_version=5.5
- https://dev.epicgames.com/documentation/unreal-engine/API/Runtime/Engine/AGameSession?application_version=5.8

## Acceptance (UE 5.6 listen server)

1. Run one host and connect three separate clients, one by one. Confirm four players are admitted, all have controllers, each can move, and the server reports four player controllers including host.
2. Attempt a fifth connection. Confirm server rejects it without a controller/pawn or crew-state change. The engine's default session-full message or the custom `Crew is full (maximum 4 players).` message is acceptable.
3. At three occupied seats, have two additional clients attempt to connect nearly simultaneously. Exactly one may join.
4. Disconnect one admitted guest; once its controller is removed, another guest should be able to occupy the vacated slot.
5. Repeat with a server travel option that requests more than four players; the final game-mode guard should still reject a fifth controller.
6. Optionally attempt a split-screen addition or spectator connection at full capacity: that may not bypass the four-controller limit.

Cloud portable tests pass, but they do not cover Unreal login or networking. This issue remains open until its engine acceptance tests pass.
