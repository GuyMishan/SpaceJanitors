# SPACE JANITORS
An original 1–4 player first-person cooperative adventure. Unreal Engine 5.6 is the provisional target, not yet verified against the owner's installation.

## Status
Source-only prototype. The server owns scrap claims, physics forces, recycling, crew credits and equipment tier. Portable gameplay-rule tests pass; Unreal compilation, playability and networking are NOT yet validated.

## Open in Unreal on Windows
Install Unreal Engine 5.6 and Visual Studio 2022 with Game Development with C++. Clone this branch, install Git LFS, generate Visual Studio project files from SpaceJanitors.uproject, and build the Development Editor target. Open the project. Create a Basic level, place a floor covering coordinates x/y ±1600 cm (top z=0), and place four Player Starts near (0,-300,100), (0,-100,100), (0,100,100), and (0,300,100), facing positive X. Save as /Game/Maps/PrototypeYard and set as editor/game startup map. Alternatively, enable the Python Editor Script Plugin, restart, save open changes, and run Tools/create_prototype_yard.py using the editor Python script command. It creates a fresh test map without overwriting existing work (engine execution pending). The game mode spawns test scrap and a recycler, combat target and hostile drone automatically only in the exact /Game/Maps/PrototypeYard map, including Play In Editor (PIE). Other maps do not receive the fixture.
Use Play In Editor, then repeat with 2 players and Play As Listen Server. See TEST_PLAN.md.

## Controls
WASD, mouse, Space. Hold left mouse to acquire and tether a scrap cube; right mouse launches close scrap. While holding close scrap near the recycler, E deposits it into shared six-slot cargo. F sells the entire cargo and the first 12 recovered pieces earn a 100-credit contract bonus. The host can press U near the recycler to upgrade the shared vacuum. R rescues a nearby downed teammate. A disabled suit auto-recovers after 15 seconds. No real-money mechanics.

Run portable tests: `bash Tests/run.sh` (C++17 compiler).
