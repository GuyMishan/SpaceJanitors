"""Run inside Unreal Editor with Python Editor Script Plugin enabled.
Creates a NEW map only. Units: centimeters. Prototype geometry, not final art.
"""
import unreal
import random
MAP = "/Game/Maps/GalacticDump_Blockout"
assets = unreal.EditorAssetLibrary
levels = unreal.get_editor_subsystem(unreal.LevelEditorSubsystem)
actors = unreal.get_editor_subsystem(unreal.EditorActorSubsystem)
if assets.does_asset_exist(MAP):
    raise RuntimeError("Map already exists; refusing to overwrite")
assets.make_directory("/Game/Maps")
if not levels.new_level(MAP):
    raise RuntimeError("Cannot create level")
cube = assets.load_asset("/Engine/BasicShapes/Cube.Cube")
if not cube:
    raise RuntimeError("Missing engine cube")
def block(name,x,y,z,sx,sy,sz,yaw=0):
    a=actors.spawn_actor_from_class(unreal.StaticMeshActor,unreal.Vector(x,y,z),unreal.Rotator(0,yaw,0))
    if not a:
        raise RuntimeError(name)
    a.set_actor_label(name)
    a.static_mesh_component.set_static_mesh(cube)
    a.set_actor_scale3d(unreal.Vector(sx,sy,sz))
    return a
block("Ground_400m",0,0,-100,400,400,2)
# Spawn at south, contiguous three-service hub immediately north.
block("CrashedShip_Hull",0,-16000,250,12,20,5,12)
block("CrashedShip_Engine_L",-700,-16500,180,4,8,3)
block("CrashedShip_Engine_R",700,-16500,180,4,8,3)
start=actors.spawn_actor_from_class(unreal.PlayerStart,unreal.Vector(0,-14500,120))
start.set_actor_label("CrewSpawn")
for name,x in [("Lucky_Cosmetics",-800),("Scrappy_Missions",0),("Bolt_Engineer",800)]:
    block(name+"_Shop",x,-12000,150,7,6,3)
    block(name+"_Counter",x,-11600,60,5,1,1.2)
block("Hub_Plaza",0,-11000,10,28,16,.2)
# Distinct exploration zones; open fronts and unobstructed main routes.
for name,x,y,w,d in [("ScrapField",-10500,-4500,65,55),("EngineYard",10500,-4500,65,55),("RobotFactory",-10500,6500,70,55),("PowerStation",10500,6500,70,55),("Vault",0,4500,35,30),("BossArena",0,14500,80,60)]:
    block(name+"_Pad",x,y,10,w,d,.2)
    block(name+"_BackWall",x,y+d*50,300,w,2,6)
    for side in (-1,1):
        block(name+"_SideWall_"+str(side),x+side*w*50,y,300,2,d,6)
# Boundary scrap ridges; deterministic variation, no clutter in routes.
rng=random.Random(42)
for i in range(20):
    p=-19000+i*2000
    for x,y in [(p,-19500),(p,19500),(-19500,p),(19500,p)]:
        h=rng.uniform(8,18)
        block("BoundaryScrap",x,y,h*50,24,24,h,rng.uniform(-12,12))
for cx,cy in [(-10500,-4500),(10500,-4500)]:
    for i in range(24):
        x=cx+rng.uniform(-2500,2500)
        y=cy+rng.uniform(-1800,1800)
        h=rng.uniform(.5,2.5)
        block("ScrapPlaceholder",x,y,h*50,rng.uniform(.6,2),rng.uniform(.6,2),h,rng.uniform(0,360))
for cls,pos in [(unreal.DirectionalLight,(0,0,5000)),(unreal.SkyLight,(0,0,5000))]:
    a=actors.spawn_actor_from_class(cls,unreal.Vector(*pos),unreal.Rotator(-45,30,0))
    if not a: raise RuntimeError("Lighting spawn failed")
if not levels.save_current_level():
    raise RuntimeError("Map save failed")
unreal.log("Galactic Dump greybox saved: "+MAP)
