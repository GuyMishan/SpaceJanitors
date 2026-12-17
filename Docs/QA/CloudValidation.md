# Portable cloud validation

## Purpose
This command is the source-only preflight for the isolated development branch. It catches regressions in the portable C++17 gameplay rules, syntax errors in authored scripts, malformed Unreal project JSON, and Git whitespace errors. It discovers every `Tests/*_test.cpp` present when the C++ stage begins, so new suites need no hard-coded runner update. It exits nonzero on the first failure; passing requires all applicable checks to succeed.

## Run from the repository
Prerequisites: Git checkout; Bash; Python 3; GCC or Clang with C++17 support. The workflow does not install packages, execute Blender/Unreal scripts, invoke external services or persist any build artifact.

```bash
bash Tests/validate_cloud.sh
bash Tests/validate_cloud.sh --ubsan
```

Linux/macOS: run in a Bash terminal with those tools installed. To select another compiler or Python interpreter, use the environment variables (paths to individual executables, not flags):

```bash
CXX=clang++ PYTHON=python3 bash Tests/validate_cloud.sh --ubsan
```

Windows: use a WSL checkout with Git, Bash, Python 3 and a C++17 compiler, or a Git Bash/MSYS2 installation with compatible GNU tools and Python. The normal run does not require a sanitizer; the optional run requires a compiler/runtime supporting UBSan. Native Visual Studio/MSVC builds are not exercised by this script. For Windows path and runtime differences, use WSL if a portable toolchain fails. Only the environment actually shown in the recorded result is verified.

## Checks and outputs

- `git diff --check HEAD` covers staged and unstaged tracked edits; newly created non-ignored source/text files also receive a Git no-index whitespace check.
- Python source is compiled in memory for syntax only; scripts are not imported or executed, so platform-specific UE and Blender dependencies are not required. Bash uses `bash -n`.
- `SpaceJanitors.uproject` parses as strict-key JSON with basic descriptor shape checks (version, association and unique module names).
- Every portable C++ suite is independently compiled with strict warnings, assertions enabled, and executed. Optional UBSan rebuilds the same set with nonrecovering undefined-behavior detection.
- Temporary executables are placed in a unique temporary directory, removed on normal exit, error, or common interruption. Use `git status --short` to check the workspace afterward.
- If another agent is writing a suite during validation, rerun after the agent finishes; discovery is when the C++ stage begins, so a later-created suite may not be included in a given run.

## First Unreal Engine validation (separate, pending)

1. Install the intended UE version and matching C++ development tools; confirm the actual version before changing the project descriptor. Generate project files and compile Development Editor.
2. Open the project, generate or manually construct the prototype yard per the README. Inspect correct module/game mode, floor, player starts and actors after map reload.
3. Run standalone or single-player PIE; verify input, vacuum, collision, deposit/sell/upgrade, damage, enemy warning and downed recovery.
4. Run a two-client listen-server PIE session, then four-client with network emulation. Verify ownership and authority, concurrent item claims/deposits/rescues, late join, disconnect, and replicated results. Check actual logs and failure cases.
5. Record engine version, compiler, date, configuration, observed outcomes and reproduction steps. Update the project state and test plan only with evidence, not expected behavior.

## Verified scope and limitations

A successful cloud preflight verifies only portable rules and source-format checks. It does not compile Unreal reflection-generated headers, test Unreal-specific APIs, load levels, run physics, execute network replication, test audio or art quality, validate packaging, prove security, or measure FPS. UBSan only observes executed code paths and is not a proof of absence of all undefined behavior. Cross-platform behavior outside the executed environment remains unverified.

## Recorded cloud run

2026-12-17, Linux development environment, GCC 14.2.0, Bash 5.2: `bash Tests/validate_cloud.sh --ubsan` completed successfully on the concurrent source workspace. Four suites (campaign, combat, ledger, rules) passed both regular and sanitizer runs; four Python and two Bash scripts passed syntax checks, along with project descriptor and whitespace preflight. Re-run after any new agent changes. No Unreal build or PIE execution was performed.

Integration recheck: after independent QA identified MP-10, a dedicated agent repaired deferred vacuum activation. Real input, network and focus-loss validation remains required in PIE.
