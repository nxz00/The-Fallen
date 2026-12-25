"""Populate a separate Unreal level. Never overwrite an artist's existing map."""
from pathlib import Path
import unreal as ue
from fallen_import import import_site

def run():
    path='/Game/Maps/Nordhafen'
    levels=ue.get_editor_subsystem(ue.LevelEditorSubsystem)
    actors=ue.get_editor_subsystem(ue.EditorActorSubsystem)
    lib=ue.EditorAssetLibrary
    if lib.does_asset_exist(path):
        assert levels.load_level(path)
    else:
        root=Path(ue.Paths.convert_relative_path_to_full(ue.Paths.project_dir()))
        crane=import_site(root/'SourceArt/Portico_12.glb')
        assert levels.new_level(path)
        def place(mesh,name,x,y,z,scale=(1,1,1)):
            a=actors.spawn_actor_from_object(mesh,ue.Vector(x,y,z))
            a.set_actor_label(name)
            a.set_actor_scale3d(ue.Vector(*scale))
            return a
        cube=lib.load_asset('/Engine/BasicShapes/Cube')
        place(cube,'Pier',0,0,-50,(52,46,1))
        place(crane,'Portico 12',0,0,0)
        place(crane,'Portico 13',1500,0,0)
        for i in range(6):
            place(cube,'Freight '+str(i),-900+300*(i%3),-1150,125+250*(i//3),(2.5,6,2.5))
        actors.spawn_actor_from_class(ue.DirectionalLight,ue.Vector(0,0,2800),ue.Rotator(roll=0,pitch=-25,yaw=34))
        actors.spawn_actor_from_class(ue.SkyAtmosphere,ue.Vector(0,0,0))
        actors.spawn_actor_from_class(ue.SkyLight,ue.Vector(0,0,500))
        actors.spawn_actor_from_class(ue.PlayerStart,ue.Vector(-1800,0,110))
        ue.get_editor_subsystem(ue.UnrealEditorSubsystem).set_level_viewport_camera_info(ue.Vector(-1850,640,590),ue.Rotator(roll=0,pitch=-7,yaw=-19))
        assert levels.save_current_level()
        assert levels.load_level(path)
    names={a.get_actor_label() for a in actors.get_all_level_actors()}
    assert {'Portico 12','Portico 13','Pier','Freight 5'}<=names
    ue.log('Nordhafen reload OK')
if __name__=='__main__':run()
