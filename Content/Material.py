import unreal as u
name = "/Game/See/M_See"
if not u.EditorAssetLibrary.does_asset_exist(name):
    m = u.AssetToolsHelpers.get_asset_tools().create_asset("M_See", "/Game/See", u.Material, u.MaterialFactoryNew())
    m.set_editor_property("two_sided", True)
    m.set_editor_property("shading_model", u.MaterialShadingModel.MSM_UNLIT)
    ed = u.MaterialEditingLibrary
    color = ed.create_material_expression(m, u.MaterialExpressionVertexColor, -360, 0)
    if not ed.connect_material_property(color, "", u.MaterialProperty.MP_EMISSIVE_COLOR):
        raise RuntimeError("Vertexfarbe nicht verbunden")
    ed.recompile_material(m)
    u.EditorAssetLibrary.save_loaded_asset(m)
