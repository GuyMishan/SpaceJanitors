"""Original SPACE JANITORS yard props: hostile drone and recycler station.

Blender 4.3+, CPU-only/headless. No rendering or third-party assets.
blender -b -t 2 --python-exit-code 1 -P Art/Tools/generate_yard_assets.py -- --out Art/Generated
"""
import argparse
import math
from pathlib import Path
import sys

import bpy

sys.path.insert(0, str(Path(__file__).resolve().parent))
from generate_rusty_vacuum import box, cylinder, material  # shared primitive helpers


def reset_scene():
    bpy.ops.wm.read_factory_settings(use_empty=True)
    bpy.context.scene.unit_settings.system = "METRIC"
    bpy.context.scene.unit_settings.scale_length = 1.0


def palette():
    return {
        "dark": material("SJ_Charcoal", (0.045, 0.055, 0.07), roughness=0.72),
        "steel": material("SJ_Steel", (0.37, 0.43, 0.47), 0.65, 0.42),
        "orange": material("SJ_SalvageOrange", (0.82, 0.24, 0.045), 0.15),
        "mint": material("SJ_IndicatorMint", (0.12, 0.72, 0.53), roughness=0.36),
        "red": material("SJ_AlarmCoral", (0.83, 0.085, 0.035), roughness=0.38),
        "yellow": material("SJ_CautionGold", (0.96, 0.63, 0.06), roughness=0.52),
        "teal": material("SJ_RecyclerTeal", (0.08, 0.37, 0.35), 0.18),
    }


def drone():
    # Center pivot is aligned to the existing 1.1 m sphere root.
    # A squat armored turret with lenses on several sides remains readable
    # while the prototype movement code does not yet turn to face targets.
    p = palette()
    cylinder("HullLower", (0, 0, -0.14), 0.36, 0.2, p["dark"], 12, "Z")
    cylinder("HullMid", (0, 0, 0.015), 0.43, 0.23, p["orange"], 12, "Z")
    cylinder("UpperArmor", (0, 0, 0.18), 0.34, 0.12, p["steel"], 12, "Z")
    cylinder("SensorHousing", (0, 0, 0.265), 0.21, 0.08, p["dark"], 10, "Z")
    # Permanent amber cap below the existing separate attack beacon.
    cylinder("Cap", (0, 0, 0.32), 0.12, 0.045, p["yellow"], 10, "Z")
    for side in (-1, 1):
        box("ShoulderArmor", (side * 0.41, 0, 0.025), (0.20, 0.34, 0.24),
            p["steel"], 0.03)
        box("SideVent", (side * 0.514, 0, 0.015), (0.02, 0.25, 0.14),
            p["dark"], 0.006)
        for i in range(3):
            box("VentSlat", (side * 0.526, -0.07 + i * 0.07, 0.015),
                (0.018, 0.022, 0.1), p["orange"], 0.004)
        cylinder("HoverPod", (side * 0.32, 0, -0.21), 0.16, 0.19, p["dark"], 12, "Z")
        cylinder("HoverRim", (side * 0.32, 0, -0.31), 0.135, 0.055, p["mint"], 12, "Z")
    for direction in (-1, 1):
        box("SensorFace", (0, direction * 0.391, 0.04), (0.43, 0.09, 0.21),
            p["dark"], 0.025)
        # Two red lenses establish the hostile silhouette, unlike mint utility props.
        for x in (-0.115, 0.115):
            cylinder("LensTrim", (x, direction * 0.445, 0.04), 0.081, 0.05,
                     p["steel"], 12, "Y")
            cylinder("Lens", (x, direction * 0.479, 0.04), 0.057, 0.025,
                     p["red"], 12, "Y")
        box("Jaw", (0, direction * 0.397, -0.11), (0.31, 0.095, 0.10),
            p["steel"], 0.02)
        for x in (-0.1, 0.1):
            box("JawNotch", (x, direction * 0.45, -0.11), (0.045, 0.025, 0.064),
                p["dark"], 0.004)
    for x in (-0.18, 0.18):
        for y in (-0.16, 0.16):
            cylinder("TopFastener", (x, y, 0.252), 0.035, 0.027, p["orange"], 6, "Z")


def recycler():
    # Matches the centered 1.2 x 1.2 x 0.8 m cube placeholder.
    # +Y has the deposit aperture. Green screen and striped lip signal utility.
    p = palette()
    box("Base", (0, 0, -0.34), (1.15, 1.14, 0.10), p["dark"], 0.025)
    box("Back", (0, -0.46, -0.005), (1.05, 0.18, 0.60), p["teal"], 0.035)
    box("Floor", (0, 0.005, -0.215), (1.05, 0.85, 0.16), p["teal"], 0.015)
    for side in (-1, 1):
        box("SideHull", (side * 0.45, 0.005, 0.02), (0.18, 0.85, 0.60),
            p["teal"], 0.032)
        box("SideArmor", (side * 0.554, -0.02, 0.04), (0.042, 0.52, 0.38),
            p["steel"], 0.012)
        for y in (-0.17, -0.05, 0.07, 0.19):
            box("SidePanelVent", (side * 0.58, y, 0.045), (0.014, 0.04, 0.23),
                p["dark"], 0.004)
        box("ApertureSide", (side*0.40, 0.455, 0.01), (0.18, 0.12, 0.47),
            p["steel"], 0.018)
    box("ApertureBottom", (0, 0.465, -0.19), (0.66, 0.14, 0.12),
        p["yellow"], 0.012)
    for i in range(5):
        box("HazardMark", (-0.24 + i * 0.12, 0.54, -0.19), (0.046, 0.014, 0.09),
            p["dark"], 0.002, (0, math.radians(-24), 0))
    # Actual recess, not a painted-on black patch: the front rim surrounds the open box.
    box("RecessBack", (0, -0.348, -0.005), (0.70, 0.045, 0.48), p["dark"], 0.008)
    box("Roof", (0, 0, 0.30), (1.12, 1.02, 0.15), p["steel"], 0.03)
    box("FrontCrossbar", (0, 0.46, 0.25), (0.68, 0.14, 0.13),
        p["steel"], 0.015)
    for i in range(5):
        cylinder("Roller", (0, -0.25 + i * 0.125, -0.11), 0.045, 0.60,
                 p["steel"], 10, "X")
    box("ScreenFrame", (0, -0.16, 0.385), (0.43, 0.23, 0.065),
        p["dark"], 0.018)
    box("Screen", (0, -0.16, 0.421), (0.35, 0.16, 0.014), p["mint"], 0.003)
    # Abstract capacity bar; the actual number is supplied by game UI.
    for i in range(6):
        box("ScreenCell", (-0.133 + i * 0.053, -0.16, 0.431),
            (0.035, 0.10, 0.006), p["dark"], 0.001)
    for x in (-0.42, 0.42):
        for y in (-0.4, 0.4):
            cylinder("RoofBolt", (x, y, 0.384), 0.033, 0.025, p["yellow"], 6, "Z")
    cylinder("PowerButton", (0.37, -0.16, 0.39), 0.07, 0.06, p["orange"], 12, "Z")


def mesh_stats(obj):
    obj.data.calc_loop_triangles()
    return len(obj.data.vertices), len(obj.data.loop_triangles), tuple(obj.dimensions)


def export_and_verify(name, out, min_dims, max_dims, triangle_budget):
    bpy.ops.object.select_all(action="DESELECT")
    meshes = sorted((o for o in bpy.context.scene.objects if o.type == "MESH"),
                    key=lambda o: o.name)
    assert meshes
    for obj in meshes:
        if any(poly.area <= 1e-9 for poly in obj.data.polygons):
            print("DEGENERATE_OBJECT", obj.name, [poly.area for poly in obj.data.polygons if poly.area <= 1e-9])
        obj.select_set(True)
    bpy.context.view_layer.objects.active = meshes[0]
    bpy.ops.object.join()
    mesh = bpy.context.object
    mesh.name = name
    bpy.context.scene.cursor.location = (0, 0, 0)
    bpy.ops.object.origin_set(type="ORIGIN_CURSOR")
    bpy.ops.object.transform_apply(location=True, rotation=True, scale=True)
    bpy.ops.object.mode_set(mode="EDIT")
    bpy.ops.mesh.select_all(action="SELECT")
    bpy.ops.mesh.normals_make_consistent(inside=False)
    bpy.ops.object.mode_set(mode="OBJECT")
    vertices, triangles, dims = mesh_stats(mesh)
    material_count = len(mesh.data.materials)
    assert 0 < triangles <= triangle_budget, (name, triangles)
    assert all(lo <= d <= hi for d, lo, hi in zip(dims, min_dims, max_dims)), (name, dims)
    assert material_count >= 5
    assert all(poly.area > 1e-9 for poly in mesh.data.polygons), "Degenerate face"
    assert mesh.location.length < 1e-6

    blend_path = out / f"{name}.blend"
    fbx_path = out / f"{name}.fbx"
    bpy.context.preferences.filepaths.save_version = 0
    bpy.ops.wm.save_as_mainfile(filepath=str(blend_path))
    bpy.ops.export_scene.fbx(filepath=str(fbx_path), use_selection=True,
                             object_types={"MESH"}, axis_forward="-Y",
                             axis_up="Z", bake_anim=False)
    assert blend_path.stat().st_size and fbx_path.stat().st_size

    # Reimport into an empty scene; verify actual FBX contents, not just file existence.
    reset_scene()
    bpy.ops.import_scene.fbx(filepath=str(fbx_path))
    restored = [o for o in bpy.context.scene.objects if o.type == "MESH"]
    assert len(restored) == 1, (name, len(restored))
    r_vertices, r_triangles, r_dims = mesh_stats(restored[0])
    assert r_vertices == vertices and r_triangles == triangles, (name, r_vertices, r_triangles)
    # Axis conversion may permute equally valid bounds; all dimension magnitudes must survive.
    assert all(abs(a-b) < 0.001 for a, b in zip(sorted(dims), sorted(r_dims))), (dims, r_dims)
    assert len(restored[0].data.materials) == material_count
    print(f"SJ_ASSET_VALIDATED name={name} vertices={vertices} triangles={triangles} "
          f"dims_m={tuple(round(d, 3) for d in dims)} materials={material_count} fbx_roundtrip=PASS")


def main():
    p = argparse.ArgumentParser()
    p.add_argument("--out", required=True)
    args = p.parse_args(sys.argv[sys.argv.index("--")+1:] if "--" in sys.argv else [])
    out = Path(args.out).resolve()
    out.mkdir(parents=True, exist_ok=True)
    reset_scene()
    drone()
    export_and_verify("SM_SJ_HostileDrone", out, (0.95, 0.85, 0.60), (1.12, 1.1, 0.8), 4000)
    reset_scene()
    recycler()
    export_and_verify("SM_SJ_RecyclerStation", out, (1.10, 1.10, 0.78), (1.22, 1.22, 0.86), 4000)


if __name__ == "__main__":
    main()
