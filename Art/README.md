# Original procedural prototype assets
The rusty vacuum is generated from original low-poly geometry and five materials. No external images, textures or models are used. Source script is versioned; generated binary files are not committed until Git LFS and Unreal import are available.

## Generate
Run Blender 4.3 or compatible:
`blender -b -t 2 --python-exit-code 1 -P Art/Tools/generate_rusty_vacuum.py -- --out ./Art/Generated`

The script writes a .blend and an .fbx, with a single static mesh and five materials, at metric scale. Local +Y is the nozzle direction and origin is at the grip attachment. Import and orientation in Unreal remain to be tested. Attach to a first-person equipment socket once tested; do not replace game mechanics with art.

Cloud verification: Blender 4.3.2, 864 vertices, 1,608 triangles, dimensions 0.287 × 0.694 × 0.475 m. FBX exported and reimported. No render or UE material verification.

## Original yard props: hostile drone and recycler station

Generate both with one CPU-only/headless Blender job:

```bash
blender -b -t 2 --python-exit-code 1 -P Art/Tools/generate_yard_assets.py -- --out ./Art/Generated
```

The generator creates original geometry and flat-color materials; no textures,
downloads, rendering, or third-party assets. Each output is one static mesh,
with separate material slots. Blender coordinates are in meters, with the
pivot at the existing actor's center and the recycler deposit aperture on local
+Y. The drone has a squat orange armored hull, coral sensor lenses on both
front and rear, and mint hover pods; the recycler has a teal utility body,
yellow hazard lip, recessed intake and mint capacity screen.

| Generated mesh | Vertices | Triangles | Dimensions (m X × Y × Z) | Materials |
| --- | ---: | ---: | --- | ---: |
| SM_SJ_HostileDrone | 880 | 1,604 | 1.070 × 0.983 × 0.680 | 6 |
| SM_SJ_RecyclerStation | 988 | 1,800 | 1.174 × 1.140 × 0.824 | 6 |

Cloud verification: Blender 4.3.2, two threads, headless. Both .blend and .fbx
were generated, then each FBX was reimported into a fresh Blender scene and
checked for one mesh, matching vertex/triangle counts, dimensions (within
1 mm), and material slot counts. The generator checks for nondegenerate faces
and a 4,000-triangle maximum per model before export. Generated binaries remain
untracked. No rendered preview or Unreal import/material/collision verification
has been performed.

### Unreal integration (pending)

- Import into `/Game/Art/Prototype` as static meshes, then check dimensions in
  centimeters and material appearance. FBX uses -Y forward, Z up; verify the
  actual imported orientation by placing the assets in the test yard.
- The drone model fits the existing approximately 1.1 m sphere and the
  recycler matches the approximately 1.2 × 1.2 × 0.8 m cube. Retain gameplay
  collision on the existing primitive/root component and use the imported
  mesh on a noncolliding visual component, compensating for inherited root
  scale so the final visual is at intended dimensions. Do not replace the
  scaled collision placeholder with the authored mesh at the same component
  scale without checking dimensions.
- Keep the drone's separate replicated attack warning beacon. The permanent
  mesh cap/lenses are decorative and do not indicate the attack phase; the
  beacon's emissive or visibility response still needs Unreal validation.
- The recycler's front recess is visual only; the gameplay interaction remains
  the existing distance/line-of-sight check. Do not infer physical intake or
  functional cargo animation from this mesh. Use the HUD until dynamic screen
  materials are implemented.
