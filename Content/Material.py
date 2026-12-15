"""Build the campus material with the Unreal Editor Python plugin."""
from pathlib import Path
import unreal as u

name = "/Game/See/M_See"
ed = u.MaterialEditingLibrary
assets = u.EditorAssetLibrary
if assets.does_asset_exist(name):
    m = assets.load_asset(name)
    ed.delete_all_material_expressions(m)
else:
    m = u.AssetToolsHelpers.get_asset_tools().create_asset(
        "M_See", "/Game/See", u.Material, u.MaterialFactoryNew())
m.set_editor_property("two_sided", True)
m.set_editor_property("shading_model", u.MaterialShadingModel.MSM_UNLIT)
color = ed.create_material_expression(m, u.MaterialExpressionVertexColor, -650, -300)
output = color
try:
    custom = ed.create_material_expression(m, u.MaterialExpressionCustom, -250, 0)
    shader = Path(u.Paths.convert_relative_path_to_full(u.Paths.project_content_dir())) / "Surface.hlsl"
    custom.set_editor_property("code", shader.read_text(encoding="utf-8"))
    custom.set_editor_property("output_type", u.CustomMaterialOutputType.CMOT_FLOAT3)
    nodes = {
        "Paint": color,
        "Place": ed.create_material_expression(m, u.MaterialExpressionWorldPosition, -650, -100),
        "EyePoint": ed.create_material_expression(m, u.MaterialExpressionCameraPositionWS, -650, 100),
        "Seconds": ed.create_material_expression(m, u.MaterialExpressionTime, -650, 300),
    }
    inputs = []
    for key in nodes:
        pin = u.CustomInput()
        pin.set_editor_property("input_name", key)
        inputs.append(pin)
    custom.set_editor_property("inputs", inputs)
    for key, node in nodes.items():
        if not ed.connect_material_expressions(node, "", custom, key):
            raise RuntimeError("Materialeingang " + key)
    output = custom
    u.log("Seefahrt: surface details enabled")
except Exception as error:
    u.log_warning("Seefahrt: using mesh colors only. " + str(error))
if not ed.connect_material_property(output, "", u.MaterialProperty.MP_EMISSIVE_COLOR):
    raise RuntimeError("Vertexfarbe nicht verbunden")
# A CPU-only build can save the graph. The renderer compiles it on first use.
if "-nullrhi" not in u.SystemLibrary.get_command_line().lower().split():
    ed.recompile_material(m)
if not assets.save_loaded_asset(m, False):
    raise RuntimeError("M_See konnte nicht gespeichert werden")
