"""
UE 5.9 Lookdev Automation: Kaelen Varr Materials, Subsurface Profile & MPC_EnvironmentWeather
=============================================================================================
Protagonist visual locks (strict overrides):
- Reference: Docs/Reference/Protagonist_Reference.jpg
- SIN BARBA (clean-shaven, zero stubble, zero beard groom)
- OJOS CELESTES OSCURO (deep cerulean iris, wet cornea IOR 1.376, Roughness 0.02, POM radial stroma, tear line)
- PERSONALITY: Cal Kestis (Star Wars Jedi: Fallen Order) - brave, determined, solitary, warm toward K4-L
- Outfit: short wavy sandy-auburn messy hair (Groom Strands), asymmetric olive/charcoal ribbed vest,
  brown leather diagonal shoulder strap, rolled-sleeve grey-green shirt, right forearm leather cuff,
  studded brown utility belt with weathered metal buckle, left thigh saber holster (Saber_HolsterLeftThigh),
  worn navy/charcoal cargo pants with round knee pads, tall dark buckled boots.

Run headless:
  UnrealEditor-Cmd.exe "C:/Proyectos/El juego definitivo/StarWarsUE59.uproject" ^
    -run=pythonscript -script="C:/Proyectos/El juego definitivo/Tools/lookdev/build_kaelen_materials_and_mpc.py" ^
    -unattended -nop4 -nosplash -NullRHI
"""

import json
import os
import unreal

PROJECT_ROOT = os.path.abspath(os.path.join(os.path.dirname(__file__), "..", ".."))
REPORT_PATH = os.path.join(PROJECT_ROOT, "Saved", "Logs", "lookdev_kaelen_materials_report.json")

ASSET_TOOLS = unreal.AssetToolsHelpers.get_asset_tools()
MEL = unreal.MaterialEditingLibrary
EAL = unreal.EditorAssetLibrary

MPC_PATH = "/Game/Lookdev/MPC"
MAT_MASTER_PATH = "/Game/Lookdev/Materials"
MAT_INST_PATH = "/Game/Lookdev/Kaelen/Instances"
PROFILE_PATH = "/Game/Lookdev/Kaelen"
POLYHAVEN_ROOT = "/Game/ExternalTextures/PolyHaven4K"

report = {
    "script": "build_kaelen_materials_and_mpc.py",
    "created_assets": [],
    "updated_assets": [],
    "missing_textures": [],
    "warnings": [],
    "errors": [],
}


def ensure_dir(content_path: str):
    if not EAL.does_directory_exist(content_path):
        EAL.make_directory(content_path)


def save_asset(asset_obj):
    if asset_obj is not None:
        try:
            EAL.save_loaded_asset(asset_obj, only_if_is_dirty=False)
        except Exception as exc:
            report["warnings"].append(f"Save warning for {asset_obj}: {exc}")


def load_or_create_asset(package_path: str, asset_name: str, asset_class, factory):
    full_path = f"{package_path}/{asset_name}"
    ensure_dir(package_path)
    if EAL.does_asset_exist(full_path):
        obj = EAL.load_asset(full_path)
        report["updated_assets"].append(full_path)
        return obj, False
    obj = ASSET_TOOLS.create_asset(asset_name, package_path, asset_class, factory)
    if obj is None:
        report["errors"].append(f"Failed to create asset {full_path}")
        return None, False
    report["created_assets"].append(full_path)
    return obj, True


def find_texture(candidates):
    for path in candidates:
        if EAL.does_asset_exist(path):
            tex = EAL.load_asset(path)
            if tex is not None:
                return tex
    report["missing_textures"].append(candidates[0] if candidates else "UNKNOWN")
    return None


def create_mpc_environment_weather():
    mpc, _ = load_or_create_asset(
        MPC_PATH,
        "MPC_EnvironmentWeather",
        unreal.MaterialParameterCollection,
        unreal.MaterialParameterCollectionFactoryNew(),
    )
    if mpc is None:
        return None

    scalar_defs = [
        ("WetnessAmount", 0.0),
        ("RainDropRippleIntensity", 0.0),
        ("DustCoverage", 0.0),
        ("MudCoverage", 0.0),
        ("AshCoverage", 0.0),
        ("EmberSootIntensity", 0.0),
    ]
    vector_defs = [
        ("DustColorTint", unreal.LinearColor(0.62, 0.49, 0.34, 1.0)),
        ("SaberProximityGlow", unreal.LinearColor(0.10, 0.62, 1.0, 0.0)),
    ]

    scalars = []
    for name, default_val in scalar_defs:
        p = unreal.CollectionScalarParameter()
        p.set_editor_property("parameter_name", name)
        p.set_editor_property("default_value", float(default_val))
        scalars.append(p)

    vectors = []
    for name, default_col in vector_defs:
        p = unreal.CollectionVectorParameter()
        p.set_editor_property("parameter_name", name)
        p.set_editor_property("default_value", default_col)
        vectors.append(p)

    try:
        mpc.set_editor_property("scalar_parameters", scalars)
        mpc.set_editor_property("vector_parameters", vectors)
        save_asset(mpc)
    except Exception as exc:
        report["warnings"].append(f"MPC property set warning: {exc}")
    return mpc


def create_skin_subsurface_profile():
    sp, _ = load_or_create_asset(
        PROFILE_PATH,
        "SP_Kaelen_Skin",
        unreal.SubsurfaceProfile,
        unreal.SubsurfaceProfileFactory(),
    )
    if sp is None:
        return None
    try:
        settings = sp.get_editor_property("settings")
        if hasattr(settings, "mean_free_path_color"):
            settings.set_editor_property("mean_free_path_color", unreal.LinearColor(0.88, 0.24, 0.14, 1.0))
        if hasattr(settings, "mean_free_path_distance"):
            settings.set_editor_property("mean_free_path_distance", 1.15)
        if hasattr(settings, "surface_albedo"):
            settings.set_editor_property("surface_albedo", unreal.LinearColor(0.92, 0.92, 0.92, 1.0))
        if hasattr(settings, "b_enable_burley"):
            settings.set_editor_property("b_enable_burley", True)
        sp.set_editor_property("settings", settings)
        save_asset(sp)
    except Exception as exc:
        report["warnings"].append(f"SubsurfaceProfile settings warning: {exc}")
    return sp


def add_scalar_param(mat, name, default_val, x, y):
    node = MEL.create_material_expression(mat, unreal.MaterialExpressionScalarParameter, x, y)
    node.set_editor_property("parameter_name", name)
    node.set_editor_property("default_value", float(default_val))
    return node


def add_vector_param(mat, name, color, x, y):
    node = MEL.create_material_expression(mat, unreal.MaterialExpressionVectorParameter, x, y)
    node.set_editor_property("parameter_name", name)
    node.set_editor_property("default_value", color)
    return node


def add_tex_param(mat, name, tex, sampler_type, x, y):
    node = MEL.create_material_expression(mat, unreal.MaterialExpressionTextureSampleParameter2D, x, y)
    node.set_editor_property("parameter_name", name)
    if tex is not None:
        node.set_editor_property("texture", tex)
    try:
        node.set_editor_property("sampler_type", sampler_type)
    except Exception:
        pass
    return node


def add_mpc_scalar(mat, mpc, param_name, x, y):
    if mpc is None:
        return None
    try:
        node = MEL.create_material_expression(mat, unreal.MaterialExpressionCollectionParameter, x, y)
        node.set_editor_property("collection", mpc)
        node.set_editor_property("parameter_name", param_name)
        return node
    except Exception as exc:
        report["warnings"].append(f"MPC node {param_name} skipped: {exc}")
        return None


def safe_recompile(mat):
    try:
        MEL.recompile_material(mat)
    except Exception as exc:
        report["warnings"].append(f"Skipped recompile (headless/no-RHI) for {mat.get_name()}: {exc}")


def connect_weather_wetness_roughness(mat, base_rough_node, wet_rough_val, mpc, x, y):
    """Blends material roughness toward wet glossy value via MPC_EnvironmentWeather.WetnessAmount."""
    wet_mpc = add_mpc_scalar(mat, mpc, "WetnessAmount", x - 260, y + 120)
    wet_target = add_scalar_param(mat, "WetRoughness", wet_rough_val, x - 260, y + 20)
    if wet_mpc is not None:
        lerp = MEL.create_material_expression(mat, unreal.MaterialExpressionLinearInterpolate, x, y)
        MEL.connect_material_expressions(base_rough_node, "", lerp, "A")
        MEL.connect_material_expressions(wet_target, "", lerp, "B")
        MEL.connect_material_expressions(wet_mpc, "", lerp, "Alpha")
        MEL.connect_material_property(lerp, "", unreal.MaterialProperty.MP_ROUGHNESS)
    else:
        MEL.connect_material_property(base_rough_node, "", unreal.MaterialProperty.MP_ROUGHNESS)


def build_skin_master(mpc, skin_profile):
    mat, _ = load_or_create_asset(
        MAT_MASTER_PATH, "M_Kaelen_Skin_CleanShaven", unreal.Material, unreal.MaterialFactoryNew()
    )
    if mat is None:
        return None
    MEL.delete_all_material_expressions(mat)
    try:
        mat.set_editor_property("shading_model", unreal.MaterialShadingModel.MSM_SUBSURFACE_PROFILE)
        if skin_profile is not None:
            mat.set_editor_property("subsurface_profile", skin_profile)
    except Exception as exc:
        report["warnings"].append(f"Skin shading model warning: {exc}")

    base_color = add_vector_param(mat, "SkinBaseColor", unreal.LinearColor(0.74, 0.56, 0.46, 1.0), -600, -200)
    spec = add_scalar_param(mat, "Specular", 0.52, -600, 0)
    rough = add_scalar_param(mat, "BaseRoughness", 0.45, -600, 120)
    # Clean-shaven lock: zero beard/stubble tint override
    _ = add_scalar_param(mat, "BeardStubbleLock_Zero", 0.0, -600, 260)
    _ = add_scalar_param(mat, "GripTension", 0.0, -600, 360)

    MEL.connect_material_property(base_color, "", unreal.MaterialProperty.MP_BASE_COLOR)
    MEL.connect_material_property(spec, "", unreal.MaterialProperty.MP_SPECULAR)
    connect_weather_wetness_roughness(mat, rough, 0.16, mpc, -220, 120)

    safe_recompile(mat)
    save_asset(mat)
    return mat


def build_eye_master():
    mat, _ = load_or_create_asset(
        MAT_MASTER_PATH, "M_Kaelen_Eye_Cerulean_Refractive", unreal.Material, unreal.MaterialFactoryNew()
    )
    if mat is None:
        return None
    MEL.delete_all_material_expressions(mat)
    try:
        mat.set_editor_property("shading_model", unreal.MaterialShadingModel.MSM_DEFAULT_LIT)
    except Exception:
        pass

    # Deep cerulean iris (ojos celestes oscuro) with wet cornea IOR 1.376 & Roughness 0.02
    iris_col = add_vector_param(mat, "IrisColor_DeepCerulean", unreal.LinearColor(0.05, 0.24, 0.48, 1.0), -600, -220)
    cornea_rough = add_scalar_param(mat, "CorneaRoughness", 0.02, -600, -40)
    spec = add_scalar_param(mat, "CorneaSpecular", 0.65, -600, 80)
    ior = add_scalar_param(mat, "CorneaIOR", 1.376, -600, 200)
    _ = add_scalar_param(mat, "POM_RadialStromaDepth", 0.035, -600, 320)
    _ = add_scalar_param(mat, "TearLineIntensity", 0.85, -600, 440)

    MEL.connect_material_property(iris_col, "", unreal.MaterialProperty.MP_BASE_COLOR)
    MEL.connect_material_property(cornea_rough, "", unreal.MaterialProperty.MP_ROUGHNESS)
    MEL.connect_material_property(spec, "", unreal.MaterialProperty.MP_SPECULAR)
    try:
        MEL.connect_material_property(ior, "", unreal.MaterialProperty.MP_REFRACTION)
    except Exception:
        pass

    safe_recompile(mat)
    save_asset(mat)
    return mat


def build_hair_master():
    mat, _ = load_or_create_asset(
        MAT_MASTER_PATH, "M_Kaelen_Hair_SandyAuburn", unreal.Material, unreal.MaterialFactoryNew()
    )
    if mat is None:
        return None
    MEL.delete_all_material_expressions(mat)
    try:
        mat.set_editor_property("shading_model", unreal.MaterialShadingModel.MSM_HAIR)
    except Exception as exc:
        report["warnings"].append(f"Hair shading model warning: {exc}")

    # Short wavy sandy-auburn messy hair (NO beard groom)
    root_col = add_vector_param(mat, "HairRootColor", unreal.LinearColor(0.32, 0.18, 0.09, 1.0), -600, -200)
    spec = add_scalar_param(mat, "HairSpecular", 0.50, -600, -40)
    rough = add_scalar_param(mat, "HairRoughness", 0.36, -600, 80)
    MEL.connect_material_property(root_col, "", unreal.MaterialProperty.MP_BASE_COLOR)
    MEL.connect_material_property(spec, "", unreal.MaterialProperty.MP_SPECULAR)
    MEL.connect_material_property(rough, "", unreal.MaterialProperty.MP_ROUGHNESS)
    safe_recompile(mat)
    save_asset(mat)
    return mat


def build_pbr_polyhaven_master(name, default_tint, default_metallic, default_rough, wet_rough, tex_folder, tex_prefix, mpc):
    mat, _ = load_or_create_asset(MAT_MASTER_PATH, name, unreal.Material, unreal.MaterialFactoryNew())
    if mat is None:
        return None
    MEL.delete_all_material_expressions(mat)

    diff_tex = find_texture([
        f"{POLYHAVEN_ROOT}/{tex_folder}/{tex_prefix}_Diffuse_4k",
        f"{POLYHAVEN_ROOT}/{tex_prefix}_Diffuse_4k",
    ])
    norm_tex = find_texture([
        f"{POLYHAVEN_ROOT}/{tex_folder}/{tex_prefix}_nor_dx_4k",
        f"{POLYHAVEN_ROOT}/{tex_prefix}_nor_dx_4k",
    ])
    rough_tex = find_texture([
        f"{POLYHAVEN_ROOT}/{tex_folder}/{tex_prefix}_Rough_4k",
        f"{POLYHAVEN_ROOT}/{tex_prefix}_Rough_4k",
    ])
    ao_tex = find_texture([
        f"{POLYHAVEN_ROOT}/{tex_folder}/{tex_prefix}_AO_4k",
        f"{POLYHAVEN_ROOT}/{tex_prefix}_AO_4k",
    ])

    tint = add_vector_param(mat, "AlbedoTint", default_tint, -820, -260)
    metal = add_scalar_param(mat, "Metallic", default_metallic, -600, -20)
    rough_mult = add_scalar_param(mat, "RoughnessScalar", default_rough, -820, 120)

    if diff_tex is not None:
        diff_node = add_tex_param(mat, "BaseColorMap", diff_tex, unreal.MaterialSamplerType.SAMPLERTYPE_COLOR, -820, -480)
        mul = MEL.create_material_expression(mat, unreal.MaterialExpressionMultiply, -480, -320)
        MEL.connect_material_expressions(diff_node, "RGB", mul, "A")
        MEL.connect_material_expressions(tint, "", mul, "B")
        MEL.connect_material_property(mul, "", unreal.MaterialProperty.MP_BASE_COLOR)
    else:
        MEL.connect_material_property(tint, "", unreal.MaterialProperty.MP_BASE_COLOR)

    MEL.connect_material_property(metal, "", unreal.MaterialProperty.MP_METALLIC)

    if rough_tex is not None:
        r_node = add_tex_param(mat, "RoughnessMap", rough_tex, unreal.MaterialSamplerType.SAMPLERTYPE_LINEAR_COLOR, -820, 260)
        r_mul = MEL.create_material_expression(mat, unreal.MaterialExpressionMultiply, -520, 180)
        MEL.connect_material_expressions(r_node, "R", r_mul, "A")
        MEL.connect_material_expressions(rough_mult, "", r_mul, "B")
        connect_weather_wetness_roughness(mat, r_mul, wet_rough, mpc, -220, 160)
    else:
        connect_weather_wetness_roughness(mat, rough_mult, wet_rough, mpc, -220, 160)

    if norm_tex is not None:
        n_node = add_tex_param(mat, "NormalMap", norm_tex, unreal.MaterialSamplerType.SAMPLERTYPE_NORMAL, -600, 460)
        MEL.connect_material_property(n_node, "", unreal.MaterialProperty.MP_NORMAL)

    if ao_tex is not None:
        ao_node = add_tex_param(mat, "AOMap", ao_tex, unreal.MaterialSamplerType.SAMPLERTYPE_LINEAR_COLOR, -600, 680)
        MEL.connect_material_property(ao_node, "R", unreal.MaterialProperty.MP_AMBIENT_OCCLUSION)

    safe_recompile(mat)
    save_asset(mat)
    return mat


def create_mi(name, parent, vector_params=None, scalar_params=None):
    if parent is None:
        return None
    mi, _ = load_or_create_asset(
        MAT_INST_PATH,
        name,
        unreal.MaterialInstanceConstant,
        unreal.MaterialInstanceConstantFactoryNew(),
    )
    if mi is None:
        return None
    MEL.set_material_instance_parent(mi, parent)
    for k, v in (vector_params or {}).items():
        MEL.set_material_instance_vector_parameter_value(mi, k, v)
    for k, v in (scalar_params or {}).items():
        MEL.set_material_instance_scalar_parameter_value(mi, k, float(v))
    save_asset(mi)
    return mi


def main():
    unreal.log("=== Kaelen Varr Lookdev & MPC_EnvironmentWeather Builder ===")
    mpc = create_mpc_environment_weather()
    skin_profile = create_skin_subsurface_profile()

    m_skin = build_skin_master(mpc, skin_profile)
    m_eye = build_eye_master()
    m_hair = build_hair_master()
    m_leather = build_pbr_polyhaven_master(
        "M_Kaelen_Leather_Master",
        unreal.LinearColor(0.32, 0.21, 0.14, 1.0),
        0.0, 0.52, 0.18,
        "Leather_brown_leather", "brown_leather", mpc
    )
    m_denim = build_pbr_polyhaven_master(
        "M_Kaelen_DenimCargo_Master",
        unreal.LinearColor(0.18, 0.22, 0.28, 1.0),
        0.0, 0.85, 0.34,
        "Fabric_denim_fabric", "denim_fabric", mpc
    )
    m_metal = build_pbr_polyhaven_master(
        "M_Kaelen_Metal_Master",
        unreal.LinearColor(0.55, 0.58, 0.62, 1.0),
        0.90, 0.38, 0.16,
        "Metal_blue_metal_plate", "blue_metal_plate", mpc
    )
    _m_mud = build_pbr_polyhaven_master(
        "M_Environment_Mud_Weather",
        unreal.LinearColor(0.28, 0.22, 0.16, 1.0),
        0.0, 0.72, 0.14,
        "Mud_aerial_mud_1", "aerial_mud_1", mpc
    )

    # Kaelen Varr Material Instances (Reference + Explicit Overrides)
    create_mi("MI_Kaelen_Face_CleanShaven", m_skin,
              {"SkinBaseColor": unreal.LinearColor(0.76, 0.58, 0.48, 1.0)},
              {"BaseRoughness": 0.44, "BeardStubbleLock_Zero": 0.0})
    create_mi("MI_Kaelen_HandsForearms", m_skin,
              {"SkinBaseColor": unreal.LinearColor(0.72, 0.54, 0.44, 1.0)},
              {"BaseRoughness": 0.48, "GripTension": 0.25})
    create_mi("MI_Kaelen_Eye_DeepCerulean", m_eye,
              {"IrisColor_DeepCerulean": unreal.LinearColor(0.04, 0.22, 0.46, 1.0)},
              {"CorneaRoughness": 0.02, "CorneaIOR": 1.376, "POM_RadialStromaDepth": 0.035, "TearLineIntensity": 0.85})
    create_mi("MI_Kaelen_Hair_SandyAuburn", m_hair,
              {"HairRootColor": unreal.LinearColor(0.35, 0.20, 0.10, 1.0)},
              {"HairRoughness": 0.35, "HairSpecular": 0.52})

    create_mi("MI_Kaelen_Vest_OliveCharcoal", m_leather,
              {"AlbedoTint": unreal.LinearColor(0.18, 0.20, 0.16, 1.0)},
              {"RoughnessScalar": 0.62, "WetRoughness": 0.20})
    create_mi("MI_Kaelen_Shirt_GreyGreen_Rolled", m_denim,
              {"AlbedoTint": unreal.LinearColor(0.30, 0.34, 0.29, 1.0)},
              {"RoughnessScalar": 0.88, "WetRoughness": 0.36})
    create_mi("MI_Kaelen_Strap_BrownLeather", m_leather,
              {"AlbedoTint": unreal.LinearColor(0.38, 0.22, 0.13, 1.0)},
              {"RoughnessScalar": 0.48, "WetRoughness": 0.18})
    create_mi("MI_Kaelen_Cuff_RightForearm", m_leather,
              {"AlbedoTint": unreal.LinearColor(0.14, 0.12, 0.11, 1.0)},
              {"RoughnessScalar": 0.44, "WetRoughness": 0.16})
    create_mi("MI_Kaelen_Belt_StuddedBrown", m_leather,
              {"AlbedoTint": unreal.LinearColor(0.30, 0.17, 0.10, 1.0)},
              {"RoughnessScalar": 0.50, "WetRoughness": 0.18})
    create_mi("MI_Kaelen_Buckle_WeatheredMetal", m_metal,
              {"AlbedoTint": unreal.LinearColor(0.62, 0.60, 0.56, 1.0)},
              {"Metallic": 0.92, "RoughnessScalar": 0.36})
    create_mi("MI_Kaelen_Holster_LeftThigh", m_leather,
              {"AlbedoTint": unreal.LinearColor(0.24, 0.15, 0.10, 1.0)},
              {"RoughnessScalar": 0.52, "WetRoughness": 0.18})
    create_mi("MI_Kaelen_Pants_NavyCharcoal", m_denim,
              {"AlbedoTint": unreal.LinearColor(0.15, 0.19, 0.26, 1.0)},
              {"RoughnessScalar": 0.86, "WetRoughness": 0.32})
    create_mi("MI_Kaelen_KneePads_Scuffed", m_metal,
              {"AlbedoTint": unreal.LinearColor(0.24, 0.25, 0.26, 1.0)},
              {"Metallic": 0.35, "RoughnessScalar": 0.56})
    create_mi("MI_Kaelen_Boots_DarkBuckled", m_leather,
              {"AlbedoTint": unreal.LinearColor(0.14, 0.13, 0.12, 1.0)},
              {"RoughnessScalar": 0.58, "WetRoughness": 0.16})

    os.makedirs(os.path.dirname(REPORT_PATH), exist_ok=True)
    with open(REPORT_PATH, "w", encoding="utf-8") as f:
        json.dump(report, f, indent=2)

    unreal.log(
        f"Lookdev done: {len(report['created_assets'])} created, "
        f"{len(report['updated_assets'])} updated, "
        f"{len(report['missing_textures'])} missing textures, "
        f"{len(report['errors'])} errors. Report: {REPORT_PATH}"
    )


if __name__ == "__main__":
    main()
