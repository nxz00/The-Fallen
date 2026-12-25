from pathlib import Path
import unreal as u
lib=u.EditorAssetLibrary
tools=u.AssetToolsHelpers.get_asset_tools()
if not lib.does_asset_exist('/Game/FallenSteel'):
    path=Path(u.Paths.convert_relative_path_to_full(u.Paths.project_dir()))/'SourceArt/Steel.png'
    assert path.is_file()
    if not lib.does_asset_exist('/Game/Foundry/Steel'):
        task=u.AssetImportTask()
        for key,val in dict(filename=str(path),destination_path='/Game/Foundry',automated=True,save=True).items():
            task.set_editor_property(key,val)
        tools.import_asset_tasks([task])
    tex=lib.load_asset('/Game/Foundry/Steel')
    assert tex
    mat=tools.create_asset('FallenSteel','/Game',u.Material,u.MaterialFactoryNew())
    mat.set_editor_property('two_sided',True)
    m=u.MaterialEditingLibrary
    def node(cls,x,y):
        return m.create_material_expression(mat,cls,x,y)
    col=node(u.MaterialExpressionVertexColor,-640,0)
    assert m.connect_material_property(col,'',u.MaterialProperty.MP_BASE_COLOR)
    r=node(u.MaterialExpressionTextureSample,-620,230)
    r.set_editor_property('texture',tex)
    rough=node(u.MaterialExpressionMultiply,-340,240)
    rough.set_editor_property('const_b',0.52)
    assert m.connect_material_expressions(r,'R',rough,'A')
    offset=node(u.MaterialExpressionAdd,-165,240)
    offset.set_editor_property('const_b',0.29)
    assert m.connect_material_expressions(rough,'',offset,'A')
    assert m.connect_material_property(offset,'',u.MaterialProperty.MP_ROUGHNESS)
    light=node(u.MaterialExpressionMultiply,-280,75)
    light.set_editor_property('const_b',0.38)
    assert m.connect_material_expressions(col,'',light,'A')
    assert m.connect_material_property(light,'',u.MaterialProperty.MP_EMISSIVE_COLOR)
    m.recompile_material(mat)
    assert lib.save_loaded_asset(mat)
u.log('FallenSurface ready')
