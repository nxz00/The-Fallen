"""One-time editor import. Leave any existing level untouched."""
from pathlib import Path
import unreal as ue

def import_site(source):
    task=ue.AssetImportTask()
    for key,value in dict(filename=str(source),destination_path='/Game/Sites/'+source.stem,
                          automated=True,save=True,replace_existing=False).items():
        task.set_editor_property(key,value)
    ue.AssetToolsHelpers.get_asset_tools().import_asset_tasks([task])
    meshes=[obj for obj in task.get_objects() if isinstance(obj,ue.StaticMesh)]
    if not meshes:
        assets=ue.EditorAssetLibrary
        meshes=[assets.load_asset(path) for path in assets.list_assets('/Game/Sites/'+source.stem)
                if assets.find_asset_data(path).asset_class_path.asset_name==ue.Name('StaticMesh')]
    if len(meshes)!=1:
        raise RuntimeError(f'{source.name}: expected one static mesh, found {len(meshes)}')
    return meshes[0]

def build():
    library=ue.EditorAssetLibrary
    level='/Game/Maps/Hafenprobe'
    if library.does_asset_exist(level):
        ue.log('Hafenprobe exists. Skipping initial import.')
        return
    root=Path(ue.Paths.convert_relative_path_to_full(ue.Paths.project_dir()))
    paths=[root/'SourceArt'/name for name in ('Bremen_Roesterei_17.glb','Berlin_Funkhaus_09.glb')]
    meshes=[import_site(p) for p in paths]
    levels=ue.get_editor_subsystem(ue.LevelEditorSubsystem)
    actors=ue.get_editor_subsystem(ue.EditorActorSubsystem)
    if not levels.new_level(level):
        raise RuntimeError('Cannot create Hafenprobe')
    for mesh,path,x in zip(meshes,paths,(-1300,1300)):
        site=actors.spawn_actor_from_object(mesh,ue.Vector(x,0,0))
        site.set_actor_label(path.stem)
    ground=actors.spawn_actor_from_object(library.load_asset('/Engine/BasicShapes/Cube'),ue.Vector(0,0,-50))
    ground.set_actor_scale3d(ue.Vector(90,90,1))
    ground.set_actor_label('Quay')
    actors.spawn_actor_from_class(ue.DirectionalLight,ue.Vector(0,0,3500),ue.Rotator(roll=0,pitch=-28,yaw=34))
    actors.spawn_actor_from_class(ue.SkyAtmosphere,ue.Vector(0,0,0))
    actors.spawn_actor_from_class(ue.SkyLight,ue.Vector(0,0,500))
    actors.spawn_actor_from_class(ue.PlayerStart,ue.Vector(-3100,0,110))
    ue.get_editor_subsystem(ue.UnrealEditorSubsystem).set_level_viewport_camera_info(
        ue.Vector(-4200,-4300,1600),ue.Rotator(roll=0,pitch=-6,yaw=46))
    if not levels.save_current_level():
        raise RuntimeError('Cannot save Hafenprobe')
    ue.log('Hafenprobe saved')

if __name__=='__main__':
    build()
