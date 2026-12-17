# Original procedural prototype assets
The rusty vacuum is generated from original low-poly geometry and five materials. No external images, textures or models are used. Source script is versioned; generated binary files are not committed until Git LFS and Unreal import are available.

## Generate
Run Blender 4.3 or compatible:
`blender -b -t 2 --python-exit-code 1 -P Art/Tools/generate_rusty_vacuum.py -- --out ./Art/Generated`

The script writes a .blend and an .fbx, with a single static mesh and five materials, at metric scale. Local +Y is the nozzle direction and origin is at the grip attachment. Import and orientation in Unreal remain to be tested. Attach to a first-person equipment socket once tested; do not replace game mechanics with art.

Cloud verification: Blender 4.3.2, 864 vertices, 1,608 triangles, dimensions 0.287 × 0.694 × 0.475 m. FBX exported and reimported. No render or UE material verification.
