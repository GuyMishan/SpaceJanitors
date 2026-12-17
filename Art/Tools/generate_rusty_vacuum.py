"""Generate an original low-poly Cosmic Vacuum mesh. Blender 4.3, headless CPU.

blender -b -t 2 -P Art/Tools/generate_rusty_vacuum.py -- --out /tmp/sj-vacuum
Output: BLEND and FBX; no external assets or textures.
"""
import argparse
import math
from pathlib import Path
import sys
import bpy
from mathutils import Vector

def material(name, color, metallic=0.0, roughness=0.5):
    mat = bpy.data.materials.new(name)
    mat.diffuse_color = (*color, 1.0)
    mat.use_nodes = True
    bsdf = mat.node_tree.nodes.get("Principled BSDF")
    bsdf.inputs["Base Color"].default_value = (*color, 1.0)
    bsdf.inputs["Metallic"].default_value = metallic
    bsdf.inputs["Roughness"].default_value = roughness
    return mat

def finish(obj, name, mat):
    obj.name = name
    obj.data.materials.append(mat)
    bpy.ops.object.transform_apply(location=False, rotation=False, scale=True)
    return obj

def box(name, loc, dims, mat, bevel=0.0, rotation=(0,0,0)):
    bpy.ops.mesh.primitive_cube_add(size=1, location=loc, rotation=rotation)
    obj = bpy.context.object
    obj.dimensions = dims
    finish(obj, name, mat)
    if bevel:
        mod = obj.modifiers.new("Machined edges", "BEVEL")
        mod.width, mod.segments = bevel, 1
        bpy.ops.object.modifier_apply(modifier=mod.name)
    return obj

def cylinder(name, loc, radius, depth, mat, verts=12, axis="Y"):
    rotation = (math.pi/2,0,0) if axis=="Y" else (0,math.pi/2,0) if axis=="X" else (0,0,0)
    bpy.ops.mesh.primitive_cylinder_add(vertices=verts, radius=radius, depth=depth, location=loc, rotation=rotation)
    return finish(bpy.context.object,name,mat)

def ring(name, y, outer, inner, depth, mat, vertices=16):
    # Cylindrical annulus with real open bore and no hidden cap.
    coords=[]
    for radius, offset in ((outer,-depth/2),(outer,depth/2),(inner,-depth/2),(inner,depth/2)):
        for i in range(vertices):
            a=2*math.pi*i/vertices
            coords.append((radius*math.cos(a), y+offset, radius*math.sin(a)))
    faces=[]
    n=vertices
    for i in range(n):
        j=(i+1)%n
        faces += [(i,n+i,n+j,j),(2*n+i,2*n+j,3*n+j,3*n+i),
                  (i,j,2*n+j,2*n+i),(n+i,3*n+i,3*n+j,n+j)]
    mesh=bpy.data.meshes.new(name)
    mesh.from_pydata(coords,[],faces)
    mesh.update()
    obj=bpy.data.objects.new(name,mesh)
    bpy.context.collection.objects.link(obj)
    obj.data.materials.append(mat)
    return obj

def main():
    parser=argparse.ArgumentParser()
    parser.add_argument("--out", required=True)
    args=parser.parse_args(sys.argv[sys.argv.index("--")+1:] if "--" in sys.argv else [])
    out=Path(args.out).resolve()
    out.mkdir(parents=True,exist_ok=True)
    bpy.ops.wm.read_factory_settings(use_empty=True)
    scene=bpy.context.scene
    scene.unit_settings.system="METRIC"
    scene.unit_settings.scale_length=1.0
    orange=material("SJ_SalvageOrange",(0.82,0.24,0.045),0.15)
    dark=material("SJ_CharcoalRubber",(0.045,0.055,0.065),0.0,0.8)
    steel=material("SJ_WornSteel",(0.34,0.39,0.43),0.65,0.44)
    mint=material("SJ_IndicatorMint",(0.12,0.72,0.53),0.0,0.35)
    brass=material("SJ_MutedBrass",(0.58,0.39,0.13),0.45)
    # Local +Y points toward the nozzle. Origin remains at grip attachment.
    box("MotorHousing",(0,0.055,0),(0.22,0.34,0.23),orange,0.025)
    box("UpperSpine",(0,0.025,0.13),(0.13,0.26,0.06),steel,0.01)
    cylinder("RearMotor", (0,-0.15,0),0.094,0.11,dark)
    cylinder("RearCap",(0,-0.21,0),0.075,0.034,steel)
    cylinder("IntakeNeck",(0,0.27,0),0.076,0.16,steel)
    cylinder("NozzleCore",(0,0.35,0),0.093,0.1,dark)
    ring("NozzleMouth",0.415,0.122,0.083,0.07,orange)
    ring("NozzleRim",0.455,0.129,0.085,0.025,steel)
    ring("InnerSeal",0.411,0.085,0.066,0.075,dark)
    box("Grip",(0,0.00,-0.18),(0.075,0.09,0.17),dark,0.014, (math.radians(-12),0,0))
    box("GripHeel",(0,-0.025,-0.266),(0.09,0.115,0.045),orange,0.01)
    box("Trigger",(0,0.076,-0.112),(0.043,0.035,0.06),brass,0.005)
    box("RearBattery",(0,-0.145,-0.10),(0.16,0.13,0.12),orange,0.015)
    for side in (-1,1):
        box("Panel",(side*0.116,0.015,0),(0.025,0.22,0.12),dark,0.006)
        for i in range(5):
            box("HeatFin",(side*0.136,-0.06+i*0.034,0),(0.015,0.012,0.084),steel,0.002)
        for y in (-0.1,0.17):
            cylinder("HexFastener",(side*0.124,y,0.075),0.013,0.014,brass,6,"X")
    box("ChargeScreen",(0,0.045,0.171),(0.10,0.105,0.018),dark,0.006)
    for i in range(3):
        box("ChargeBar",(0,-0.004+i*0.032,0.183),(0.072,0.015,0.006),mint,0.002)
    # Join as one static mesh, preserving sub-materials.
    bpy.ops.object.select_all(action="DESELECT")
    objects=[o for o in scene.objects if o.type=="MESH"]
    for obj in objects:
        obj.select_set(True)
    bpy.context.view_layer.objects.active=objects[0]
    bpy.ops.object.join()
    mesh=bpy.context.object
    mesh.name="SM_SJ_RustyVacuum"
    bpy.context.scene.cursor.location=(0,0,0)
    bpy.ops.object.origin_set(type="ORIGIN_CURSOR")
    bpy.ops.object.transform_apply(location=True,rotation=True,scale=True)
    # Recalculate normals for consistent annulus and solid component shading.
    bpy.ops.object.mode_set(mode="EDIT")
    bpy.ops.mesh.select_all(action="SELECT")
    bpy.ops.mesh.normals_make_consistent(inside=False)
    bpy.ops.object.mode_set(mode="OBJECT")
    mesh.data.calc_loop_triangles()
    triangles=len(mesh.data.loop_triangles)
    bounds=mesh.dimensions
    assert 0 < triangles <= 4000, triangles
    assert 0.55 < bounds.y < 0.85 and 0.25 < bounds.z < 0.65, tuple(bounds)
    assert len(mesh.data.materials)>=5
    bpy.ops.wm.save_as_mainfile(filepath=str(out/"SM_SJ_RustyVacuum.blend"))
    bpy.ops.export_scene.fbx(filepath=str(out/"SM_SJ_RustyVacuum.fbx"), use_selection=True, object_types={"MESH"}, axis_forward="-Y", axis_up="Z", bake_anim=False)
    assert (out/"SM_SJ_RustyVacuum.fbx").stat().st_size>0
    print(f"SJ_ASSET_VALIDATED vertices={len(mesh.data.vertices)} triangles={triangles} dimensions_m={tuple(round(x,3) for x in bounds)}")

if __name__=="__main__":
    main()
