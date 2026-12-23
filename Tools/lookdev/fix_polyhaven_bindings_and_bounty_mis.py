"""
UE 5.9 Lookdev Fix & Bounty Hunter Mini-Boss Material Instances
==============================================================
1. Re-binds all 16 PolyHaven 4K PBR textures (exact T_* sanitized import names)
   onto M_Kaelen_Leather_Master, M_Kaelen_DenimCargo_Master, M_Kaelen_Metal_Master,
   and M_Environment_Mud_Weather (plus propagates BaseColorMap/NormalMap/RoughnessMap/AOMap
   overrides onto MI_Kaelen_*).
2. Creates M_BountyHunter_Master + 3 distinct Bounty Hunter mini-boss Material Instances
   (0 extra Tripo credits):
   - /Game/Materials/Enemies/MI_BountyHunter_Zaruk_SporeGreenToxic  (ENM_MB_01, L3 Felucia)
   - /Game/Materials/Enemies/MI_BountyHunter_Vex_CryoFrostBlue      (ENM_MB_02, L6 Ilum)
   - /Game/Materials/Enemies/MI_BountyHunter_Brakka_BeskarAshRed    (ENM_MB_03, L9 Moraband)

Run headless (only when UnrealEditor-Cmd is FREE):
  UnrealEditor-Cmd.exe "C:/Proyectos/El juego definitivo/StarWarsUE59.uproject" ^
    -run=pythonscript -script="C:/Proyectos/El juego definitivo/Tools/lookdev/fix_polyhaven_bindings_and_bounty_mis.py" ^
    -unattended -nop4 -nosplash -NullRHI
"""

import json
import os
import unreal

PROJECT_ROOT = os.path.abspath(os.path.join(os.path.dirname(__file__), "..", ".."))
REPORT_PATH = os.path.join(PROJECT_ROOT, "Saved", "Logs", "fix_polyhaven_and_bounty_mis_report.json")

ASSET_TOOLS = unreal.AssetToolsHelpers.get_asset_tools()
MEL = unreal.MaterialEditingLibrary
EAL = unreal.EditorAssetLibrary

POLYHAVEN_ROOT = "/Game/ExternalTextures/PolyHaven4K"
MAT_MASTER_DIR = "/Game/Lookdev/Materials"
KAELEN_MI_DIR = "/Game/Lookdev/Kaelen/Instances"
ENEMY_MAT_DIR = "/Game/Materials/Enemies"
MPC_PATH = "/Game/Lookdev/MPC/MPC_EnvironmentWeather"

report = {
    "script": "fix_polyhaven_bindings_and_bounty_mis.py",
    "rebound_masters": [],
    "rebound_instances": [],
    "created_bounty_assets": [],
    "missing_textures": [],
    "warnings": [],
    "errors": [],
}


def ensure_dir(path):
    if not EAL.does_directory_exist(path):
        EAL.make_directory(path)


def save_asset(obj):
    if obj is not None:
        try:
            EAL.save_loaded_asset(obj, only_if_is_dirty=False)
        except Exception as exc:
            report["warnings"].append(f"Save warning: {exc}")


def safe_recompile(mat):
    try:
        MEL.recompile_material(mat)
    except Exception as exc:
        report["warnings"].append(f"Skipped recompile (no-RHI) for {mat.get_name()}: {exc}")


def load_tex(rel_path):
    full = f"{POLYHAVEN_ROOT}/{rel_path}"
    if EAL.does_asset_exist(full):
        return EAL.load_asset(full)
    report["missing_textures"].append(full)
    return None


def rebuild_pbr_master(mat_name, folder, prefix, default_tint, default_metal, default_rough, wet_rough, mpc):
    full = f"{MAT_MASTER_DIR}/{mat_name}"
    if not EAL.does_asset_exist(full):
        report["warnings"].append(f"Master material not found: {full}")
        return None
    mat = EAL.load_asset(full)
    if mat is None:
        return None

    diff_tex = load_tex(f"{folder}/T_{prefix}_Diffuse_4k")
    norm_tex = load_tex(f"{folder}/T_{prefix}_nor_dx_4k")
    rough_tex = load_tex(f"{folder}/T_{prefix}_Rough_4k")
    ao_tex = load_tex(f"{folder}/T_{prefix}_AO_4k")

    MEL.delete_all_material_expressions(mat)

    tint = MEL.create_material_expression(mat, unreal.MaterialExpressionVectorParameter, -820, -260)
    tint.set_editor_property("parameter_name", "AlbedoTint")
    tint.set_editor_property("default_value", default_tint)

    metal = MEL.create_material_expression(mat, unreal.MaterialExpressionScalarParameter, -600, -20)
    metal.set_editor_property("parameter_name", "Metallic")
    metal.set_editor_property("default_value", float(default_metal))

    rough_mult = MEL.create_material_expression(mat, unreal.MaterialExpressionScalarParameter, -820, 120)
    rough_mult.set_editor_property("parameter_name", "RoughnessScalar")
    rough_mult.set_editor_property("default_value", float(default_rough))

    wet_target = MEL.create_material_expression(mat, unreal.MaterialExpressionScalarParameter, -520, 260)
    wet_target.set_editor_property("parameter_name", "WetRoughness")
    wet_target.set_editor_property("default_value", float(wet_rough))

    if diff_tex is not None:
        diff_n = MEL.create_material_expression(mat, unreal.MaterialExpressionTextureSampleParameter2D, -820, -520)
        diff_n.set_editor_property("parameter_name", "BaseColorMap")
        diff_n.set_editor_property("texture", diff_tex)
        diff_n.set_editor_property("sampler_type", unreal.MaterialSamplerType.SAMPLERTYPE_COLOR)
        mul = MEL.create_material_expression(mat, unreal.MaterialExpressionMultiply, -480, -340)
        MEL.connect_material_expressions(diff_n, "RGB", mul, "A")
        MEL.connect_material_expressions(tint, "", mul, "B")
        MEL.connect_material_property(mul, "", unreal.MaterialProperty.MP_BASE_COLOR)
    else:
        MEL.connect_material_property(tint, "", unreal.MaterialProperty.MP_BASE_COLOR)

    MEL.connect_material_property(metal, "", unreal.MaterialProperty.MP_METALLIC)

    if rough_tex is not None:
        r_n = MEL.create_material_expression(mat, unreal.MaterialExpressionTextureSampleParameter2D, -820, 280)
        r_n.set_editor_property("parameter_name", "RoughnessMap")
        r_n.set_editor_property("texture", rough_tex)
        r_n.set_editor_property("sampler_type", unreal.MaterialSamplerType.SAMPLERTYPE_LINEAR_COLOR)
        r_mul = MEL.create_material_expression(mat, unreal.MaterialExpressionMultiply, -520, 140)
        MEL.connect_material_expressions(r_n, "R", r_mul, "A")
        MEL.connect_material_expressions(rough_mult, "", r_mul, "B")
        rough_out = r_mul
    else:
        rough_out = rough_mult

    if mpc is not None:
        try:
            wet_mpc = MEL.create_material_expression(mat, unreal.MaterialExpressionCollectionParameter, -520, 380)
            wet_mpc.set_editor_property("collection", mpc)
            wet_mpc.set_editor_property("parameter_name", "WetnessAmount")
            lerp = MEL.create_material_expression(mat, unreal.MaterialExpressionLinearInterpolate, -220, 180)
            MEL.connect_material_expressions(rough_out, "", lerp, "A")
            MEL.connect_material_expressions(wet_target, "", lerp, "B")
            MEL.connect_material_expressions(wet_mpc, "", lerp, "Alpha")
            MEL.connect_material_property(lerp, "", unreal.MaterialProperty.MP_ROUGHNESS)
        except Exception as exc:
            report["warnings"].append(f"MPC bind warning on {mat_name}: {exc}")
            MEL.connect_material_property(rough_out, "", unreal.MaterialProperty.MP_ROUGHNESS)
    else:
        MEL.connect_material_property(rough_out, "", unreal.MaterialProperty.MP_ROUGHNESS)

    if norm_tex is not None:
        n_n = MEL.create_material_expression(mat, unreal.MaterialExpressionTextureSampleParameter2D, -600, 500)
        n_n.set_editor_property("parameter_name", "NormalMap")
        n_n.set_editor_property("texture", norm_tex)
        n_n.set_editor_property("sampler_type", unreal.MaterialSamplerType.SAMPLERTYPE_NORMAL)
        MEL.connect_material_property(n_n, "", unreal.MaterialProperty.MP_NORMAL)

    if ao_tex is not None:
        ao_n = MEL.create_material_expression(mat, unreal.MaterialExpressionTextureSampleParameter2D, -600, 720)
        ao_n.set_editor_property("parameter_name", "AOMap")
        ao_n.set_editor_property("texture", ao_tex)
        ao_n.set_editor_property("sampler_type", unreal.MaterialSamplerType.SAMPLERTYPE_LINEAR_COLOR)
        MEL.connect_material_property(ao_n, "R", unreal.MaterialProperty.MP_AMBIENT_OCCLUSION)

    safe_recompile(mat)
    save_asset(mat)
    report["rebound_masters"].append(full)
    return {"diff": diff_tex, "norm": norm_tex, "rough": rough_tex, "ao": ao_tex}


def propagate_mi_textures(mi_names, tex_bundle):
    if not tex_bundle:
        return
    for mi_name in mi_names:
        full = f"{KAELEN_MI_DIR}/{mi_name}"
        if not EAL.does_asset_exist(full):
            continue
        mi = EAL.load_asset(full)
        if mi is None:
            continue
        for param, tex in (
            ("BaseColorMap", tex_bundle["diff"]),
            ("NormalMap", tex_bundle["norm"]),
            ("RoughnessMap", tex_bundle["rough"]),
            ("AOMap", tex_bundle["ao"]),
        ):
            if tex is not None:
                try:
                    MEL.set_material_instance_texture_parameter_value(mi, param, tex)
                except Exception as exc:
                    report["warnings"].append(f"MI texture override warning ({mi_name}.{param}): {exc}")
        save_asset(mi)
        report["rebound_instances"].append(full)


def build_bounty_hunter_master():
    ensure_dir(ENEMY_MAT_DIR)
    full = f"{ENEMY_MAT_DIR}/M_BountyHunter_Master"
    if EAL.does_asset_exist(full):
        mat = EAL.load_asset(full)
    else:
        mat = ASSET_TOOLS.create_asset("M_BountyHunter_Master", ENEMY_MAT_DIR, unreal.Material, unreal.MaterialFactoryNew())
        if mat is None:
            report["errors"].append(f"Failed to create {full}")
            return None
        report["created_bounty_assets"].append(full)

    MEL.delete_all_material_expressions(mat)
    armor_col = MEL.create_material_expression(mat, unreal.MaterialExpressionVectorParameter, -620, -240)
    armor_col.set_editor_property("parameter_name", "ArmorTint")
    armor_col.set_editor_property("default_value", unreal.LinearColor(0.24, 0.26, 0.28, 1.0))

    em_col = MEL.create_material_expression(mat, unreal.MaterialExpressionVectorParameter, -620, -40)
    em_col.set_editor_property("parameter_name", "EmissiveAccentColor")
    em_col.set_editor_property("default_value", unreal.LinearColor(0.1, 0.9, 0.3, 1.0))

    em_pow = MEL.create_material_expression(mat, unreal.MaterialExpressionScalarParameter, -620, 120)
    em_pow.set_editor_property("parameter_name", "EmissiveIntensity")
    em_pow.set_editor_property("default_value", 6.0)

    metal = MEL.create_material_expression(mat, unreal.MaterialExpressionScalarParameter, -620, 240)
    metal.set_editor_property("parameter_name", "Metallic")
    metal.set_editor_property("default_value", 0.78)

    rough = MEL.create_material_expression(mat, unreal.MaterialExpressionScalarParameter, -620, 360)
    rough.set_editor_property("parameter_name", "Roughness")
    rough.set_editor_property("default_value", 0.38)

    metal_tex = load_tex("Metal_blue_metal_plate/T_blue_metal_plate_Diffuse_4k")
    norm_tex = load_tex("Metal_blue_metal_plate/T_blue_metal_plate_nor_dx_4k")
    if metal_tex is not None:
        tn = MEL.create_material_expression(mat, unreal.MaterialExpressionTextureSampleParameter2D, -900, -320)
        tn.set_editor_property("parameter_name", "BaseArmorMap")
        tn.set_editor_property("texture", metal_tex)
        mul = MEL.create_material_expression(mat, unreal.MaterialExpressionMultiply, -340, -240)
        MEL.connect_material_expressions(tn, "RGB", mul, "A")
        MEL.connect_material_expressions(armor_col, "", mul, "B")
        MEL.connect_material_property(mul, "", unreal.MaterialProperty.MP_BASE_COLOR)
    else:
        MEL.connect_material_property(armor_col, "", unreal.MaterialProperty.MP_BASE_COLOR)

    em_mul = MEL.create_material_expression(mat, unreal.MaterialExpressionMultiply, -340, 20)
    MEL.connect_material_expressions(em_col, "", em_mul, "A")
    MEL.connect_material_expressions(em_pow, "", em_mul, "B")
    MEL.connect_material_property(em_mul, "", unreal.MaterialProperty.MP_EMISSIVE_COLOR)
    MEL.connect_material_property(metal, "", unreal.MaterialProperty.MP_METALLIC)
    MEL.connect_material_property(rough, "", unreal.MaterialProperty.MP_ROUGHNESS)

    if norm_tex is not None:
        nn = MEL.create_material_expression(mat, unreal.MaterialExpressionTextureSampleParameter2D, -620, 500)
        nn.set_editor_property("parameter_name", "NormalMap")
        nn.set_editor_property("texture", norm_tex)
        nn.set_editor_property("sampler_type", unreal.MaterialSamplerType.SAMPLERTYPE_NORMAL)
        MEL.connect_material_property(nn, "", unreal.MaterialProperty.MP_NORMAL)

    safe_recompile(mat)
    save_asset(mat)
    return mat


def build_bounty_mis(master):
    if master is None:
        return
    specs = [
        (
            "MI_BountyHunter_Zaruk_SporeGreenToxic",
            unreal.LinearColor(0.16, 0.34, 0.14, 1.0),
            unreal.LinearColor(0.28, 1.0, 0.18, 1.0),
            8.5, 0.55, 0.46,
        ),
        (
            "MI_BountyHunter_Vex_CryoFrostBlue",
            unreal.LinearColor(0.22, 0.34, 0.48, 1.0),
            unreal.LinearColor(0.18, 0.88, 1.0, 1.0),
            9.5, 0.72, 0.28,
        ),
        (
            "MI_BountyHunter_Brakka_BeskarAshRed",
            unreal.LinearColor(0.14, 0.12, 0.13, 1.0),
            unreal.LinearColor(1.0, 0.12, 0.08, 1.0),
            10.0, 0.92, 0.34,
        ),
    ]
    for name, armor_tint, em_col, em_pow, metal, rough in specs:
        full = f"{ENEMY_MAT_DIR}/{name}"
        if EAL.does_asset_exist(full):
            mi = EAL.load_asset(full)
        else:
            mi = ASSET_TOOLS.create_asset(
                name, ENEMY_MAT_DIR, unreal.MaterialInstanceConstant, unreal.MaterialInstanceConstantFactoryNew()
            )
            if mi is None:
                report["errors"].append(f"Failed to create {full}")
                continue
        MEL.set_material_instance_parent(mi, master)
        MEL.set_material_instance_vector_parameter_value(mi, "ArmorTint", armor_tint)
        MEL.set_material_instance_vector_parameter_value(mi, "EmissiveAccentColor", em_col)
        MEL.set_material_instance_scalar_parameter_value(mi, "EmissiveIntensity", em_pow)
        MEL.set_material_instance_scalar_parameter_value(mi, "Metallic", metal)
        MEL.set_material_instance_scalar_parameter_value(mi, "Roughness", rough)
        save_asset(mi)
        report["created_bounty_assets"].append(full)


def main():
    unreal.log("=== Re-binding PolyHaven4K Textures & Creating Bounty Hunter MIs ===")
    mpc = EAL.load_asset(MPC_PATH) if EAL.does_asset_exist(MPC_PATH) else None

    leather_tex = rebuild_pbr_master(
        "M_Kaelen_Leather_Master", "Leather_brown_leather", "brown_leather",
        unreal.LinearColor(0.32, 0.21, 0.14, 1.0), 0.0, 0.52, 0.18, mpc
    )
    denim_tex = rebuild_pbr_master(
        "M_Kaelen_DenimCargo_Master", "Fabric_denim_fabric", "denim_fabric",
        unreal.LinearColor(0.18, 0.22, 0.28, 1.0), 0.0, 0.85, 0.34, mpc
    )
    metal_tex = rebuild_pbr_master(
        "M_Kaelen_Metal_Master", "Metal_blue_metal_plate", "blue_metal_plate",
        unreal.LinearColor(0.55, 0.58, 0.62, 1.0), 0.90, 0.38, 0.16, mpc
    )
    _mud_tex = rebuild_pbr_master(
        "M_Environment_Mud_Weather", "Mud_aerial_mud_1", "aerial_mud_1",
        unreal.LinearColor(0.28, 0.22, 0.16, 1.0), 0.0, 0.72, 0.14, mpc
    )

    propagate_mi_textures(
        [
            "MI_Kaelen_Vest_OliveCharcoal",
            "MI_Kaelen_Strap_BrownLeather",
            "MI_Kaelen_Cuff_RightForearm",
            "MI_Kaelen_Belt_StuddedBrown",
            "MI_Kaelen_Holster_LeftThigh",
            "MI_Kaelen_Boots_DarkBuckled",
        ],
        leather_tex,
    )
    propagate_mi_textures(["MI_Kaelen_Shirt_GreyGreen_Rolled", "MI_Kaelen_Pants_NavyCharcoal"], denim_tex)
    propagate_mi_textures(["MI_Kaelen_Buckle_WeatheredMetal", "MI_Kaelen_KneePads_Scuffed"], metal_tex)

    bh_master = build_bounty_hunter_master()
    build_bounty_mis(bh_master)

    os.makedirs(os.path.dirname(REPORT_PATH), exist_ok=True)
    with open(REPORT_PATH, "w", encoding="utf-8") as f:
        json.dump(report, f, indent=2)

    unreal.log(
        f"Fix & Bounty MIs done: {len(report['rebound_masters'])} masters rebound, "
        f"{len(report['rebound_instances'])} MIs updated, "
        f"{len(report['created_bounty_assets'])} bounty assets, "
        f"{len(report['missing_textures'])} missing textures, "
        f"{len(report['errors'])} errors."
    )


if __name__ == "__main__":
    main()
