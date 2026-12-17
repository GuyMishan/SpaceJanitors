"""Run INSIDE UE 5.6 Editor with Python Editor Script Plugin enabled.
Creates a fresh /Game/Maps/PrototypeYard. Never overwrites an existing level.
Save any open work first. This script is syntax-tested, not yet engine-executed.
"""
import unreal

MAP = "/Game/Maps/PrototypeYard"

def create():
    levels = unreal.get_editor_subsystem(unreal.LevelEditorSubsystem)
    actors = unreal.get_editor_subsystem(unreal.EditorActorSubsystem)
    assets = unreal.get_editor_subsystem(unreal.EditorAssetSubsystem)
    dirty = unreal.EditorLoadingAndSavingUtils.get_dirty_map_packages()
    if dirty or unreal.EditorLoadingAndSavingUtils.get_dirty_content_packages():
        raise RuntimeError("Save pending editor changes first.")
    if assets.does_asset_exist(MAP):
        raise RuntimeError("PrototypeYard already exists; refusing to overwrite.")
    cube = unreal.load_asset("/Engine/BasicShapes/Cube.Cube")
    if not cube:
        raise RuntimeError("Engine cube not found; no changes made.")
    if not levels.new_level(MAP):
        raise RuntimeError("Could not create new level.")

    def spawn(cls, name, loc, rot=unreal.Rotator(0, 0, 0)):
        actor = actors.spawn_actor_from_class(cls, unreal.Vector(*loc), rot)
        if not actor:
            raise RuntimeError(f"Failed to spawn {name}; inspect the new map manually.")
        actor.set_actor_label(name)
        return actor

    def block(name, loc, scale):
        actor = spawn(unreal.StaticMeshActor, name, loc)
        component = actor.get_editor_property("static_mesh_component")
        component.set_static_mesh(cube)
        component.set_collision_profile_name("BlockAll")
        actor.set_actor_scale3d(unreal.Vector(*scale))
        return actor

    block("Yard floor", (0,0,-50), (32,32,1))
    # Boundaries make dropped and launched scrap recoverable.
    block("Back wall", (-1600,0,100), (0.2,32,2))
    block("Front wall", (1600,0,100), (0.2,32,2))
    block("Left wall", (0,-1600,100), (32,0.2,2))
    block("Right wall", (0,1600,100), (32,0.2,2))
    for i in range(4):
        spawn(unreal.PlayerStart, f"Crew start {i+1}", (0, -300+i*200, 100))
    # Point lights are inexpensive placeholders for a small enclosed test yard.
    for i, pos in enumerate(((-500,-500,600),(600,-500,600),(-500,600,600),(600,600,600))):
        light=spawn(unreal.PointLight, f"Yard light {i+1}", pos)
        component=light.get_editor_property("point_light_component")
        component.set_editor_property("intensity", 10000.0)
        component.set_editor_property("attenuation_radius", 1800.0)
    if not levels.save_current_level():
        raise RuntimeError("Could not save populated yard; map may still contain the initial blank level.")
    unreal.log("PrototypeYard created. Set it as startup map and test with SJGameMode.")

if __name__ == "__main__":
    create()
