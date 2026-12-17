# Space Janitors — procedural prototype audio

These original, non-musical sound effects are a first pass for the scrapyard test fixture. The intended sound identity is light industrial sci-fi: thrift-store appliances, magnet hum, hydraulic clacks, receipt scanners, soft suit telemetry and readable danger signals. No external samples, models, libraries, music or recorded assets are used.

## Generate and verify

From the repository root, run Python 3 (standard library only):

```sh
python3 Audio/Tools/generate_sfx.py --out /tmp/sj-sfx
```

Use a fresh scratch directory, or pass `--force` to explicitly overwrite existing generated outputs. Windows users can supply their own absolute output directory instead. The generator writes nine mono 48 kHz 16-bit PCM WAVs and a JSON validation manifest with lengths, peak levels, loop seam measurements and sample-data hashes. Generation is CPU-only and uses a fixed seed for deterministic noise. No binary output belongs in the source-only branch; import and track approved game assets with Git LFS once Unreal validation is possible.

## Event map (proposed, not yet integrated)

| File (without .wav) | Length | Intended trigger | Playback intent |
|---|---:|---|---|
| SJ_Vacuum_Start | 0.52 s | Accepted vacuum activation | Mechanical spin-up; spatialized for teammates |
| SJ_Vacuum_Loop | 2.00 s | Vacuum active | Seamless motor/air tone; one persistent loop per player |
| SJ_Vacuum_Stop | 0.46 s | Release, deactivation or forced drop/down | Mechanical spin-down |
| SJ_Cargo_Deposit | 0.24 s | Successful authoritative deposit | Local tactile cargo latch; no sound on failed deposit |
| SJ_Cargo_Sale | 0.38 s | Successful authoritative batch sale | Two short receipt/scan sweeps, not musical; team feedback |
| SJ_Scrap_Launch | 0.34 s | Successful launch | Spatialized air shove from the tool |
| SJ_Scrap_Impact | 0.24 s | Authorized first impact/damage | Spatialized low metal strike; avoid repeated collision spam |
| SJ_Drone_Telegraph | 0.65 s | Drone windup begins | Two pulsing warnings, shorter than current 0.75 s windup; reinforce visual beacon |
| SJ_Suit_Rescue | 0.72 s | Successful rescue/recovery | Recognizable rising charge and relay, player-local plus spatial feedback |

### Unreal integration plan

- Import approved WAVs as reusable audio assets into a prototype audio content folder; use editor-generated Sound Cue/MetaSound or an equivalent simple playback setup, rather than baking audio into the gameplay C++ code.
- Start/stop the continuous motor through observed vacuum-active state; maintain one instance per character, clean it up on destruction/downing or ownership changes, and transition between start, loop and stop with short crossfades. Preview crossfades in engine; the individual clips are not a continuous pre-rendered motor ramp.
- Trigger one-shots from accepted server events (or their replicated presentation state) and avoid playing the same event twice due to prediction plus confirmation. Don't put reliable RPCs or extra network traffic on audio-rate updates. Local presentation of suit feedback never changes authoritative physics, purchases or damage.
- Keep drone warnings distinguishable from friendly tool tones and readable with the visual beacon when SFX is muted; add captions or other redundant game-state cues as appropriate.
- Mix several players together at lower gains than the normalized offline files. Reserve headroom for four concurrent vacuums, attacks, UI and voice chat. Add concurrency limits and distance attenuation after playtesting. Player-adjustable SFX and accessibility controls are future UI work.
- Do not embed a single sound style or mix as final art direction before user approval.

## Verified in cloud

The generator ran twice against separate temporary directories and produced identical PCM SHA-256 manifests. All nine files reopened successfully with expected frames, mono, 48 kHz, 16-bit PCM, no clipping, and approximately -2.73 dBFS peak. All non-loop sound endpoints were exactly zero. The vacuum loop seam measured 569 PCM units (normal single-sample slope) and a slope-change magnitude of 1 PCM unit at the boundary; its oscillators are periodic over the exact two-second duration. Generation took about one second on this cloud CPU.

These are numerical and file-format checks, not proof of perceived quality. No listening/subjective approval, Unreal import, in-engine playback, attenuation, concurrency, crossfade or multiplayer event delivery has been validated yet.
