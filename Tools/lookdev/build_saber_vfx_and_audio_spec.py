"""
UE 5.9 Lightsaber VFX, Kyber Blades, Combat/Force Materials & Audio Bindings Pipeline
=====================================================================================
- Zero ElevenLabs credits for SFX/foley (uses /Game/ImportedAssets/Audio/SFX, /Game/Audio/SFX,
  and /Game/Essential_Foosteps_SK/CUE).
- Creates Kyber blade master material + 7 Color Instances:
  Blue, Green, Emerald, Cyan, Gold, Purple, Crimson.
- Creates Scorch Decal, Spark, Ember, Dust, and Force Distortion materials.
- Scaffolds Niagara system assets if NiagaraSystemFactoryNew is exposed in UE 5.9 Python.
- Emits Data/Audio_Bindings_Manifest.json linking C++ audio components to real UE assets.

Run headless:
  UnrealEditor-Cmd.exe "C:/Proyectos/El juego definitivo/StarWarsUE59.uproject" ^
    -run=pythonscript -script="C:/Proyectos/El juego definitivo/Tools/lookdev/build_saber_vfx_and_audio_spec.py" ^
    -unattended -nop4 -nosplash -NullRHI
"""

import json
import os
import unreal

PROJECT_ROOT = os.path.abspath(os.path.join(os.path.dirname(__file__), "..", ".."))
REPORT_PATH = os.path.join(PROJECT_ROOT, "Saved", "Logs", "lookdev_saber_vfx_audio_report.json")
AUDIO_MANIFEST_PATH = os.path.join(PROJECT_ROOT, "Data", "Audio_Bindings_Manifest.json")

ASSET_TOOLS = unreal.AssetToolsHelpers.get_asset_tools()
MEL = unreal.MaterialEditingLibrary
EAL = unreal.EditorAssetLibrary

SABER_VFX_DIR = "/Game/VFX/Lightsaber"
SABER_INST_DIR = "/Game/VFX/Lightsaber/Instances"
COMBAT_VFX_DIR = "/Game/VFX/Combat"
ENV_VFX_DIR = "/Game/VFX/Environment"

KYBER_COLORS = {
    "Blue": (0.08, 0.55, 1.0, 1.0),
    "Green": (0.12, 1.0, 0.25, 1.0),
    "Emerald": (0.04, 0.88, 0.52, 1.0),
    "Cyan": (0.08, 0.92, 1.0, 1.0),
    "Gold": (1.0, 0.72, 0.10, 1.0),
    "Purple": (0.58, 0.12, 1.0, 1.0),
    "Crimson": (1.0, 0.04, 0.04, 1.0),
}

report = {
    "script": "build_saber_vfx_and_audio_spec.py",
    "created_assets": [],
    "updated_assets": [],
    "niagara_systems": [],
    "audio_assets_found": 0,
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


def load_or_create(pkg_path, name, asset_class, factory):
    full = f"{pkg_path}/{name}"
    ensure_dir(pkg_path)
    if EAL.does_asset_exist(full):
        report["updated_assets"].append(full)
        return EAL.load_asset(full), False
    obj = ASSET_TOOLS.create_asset(name, pkg_path, asset_class, factory)
    if obj is None:
        report["errors"].append(f"Failed to create {full}")
        return None, False
    report["created_assets"].append(full)
    return obj, True


def add_scalar(mat, name, val, x, y):
    n = MEL.create_material_expression(mat, unreal.MaterialExpressionScalarParameter, x, y)
    n.set_editor_property("parameter_name", name)
    n.set_editor_property("default_value", float(val))
    return n


def add_vector(mat, name, col, x, y):
    n = MEL.create_material_expression(mat, unreal.MaterialExpressionVectorParameter, x, y)
    n.set_editor_property("parameter_name", name)
    n.set_editor_property("default_value", unreal.LinearColor(*col))
    return n


def safe_recompile(mat):
    try:
        MEL.recompile_material(mat)
    except Exception as exc:
        report["warnings"].append(f"Skipped recompile (headless/no-RHI) for {mat.get_name()}: {exc}")


def build_kyber_blade_master():
    mat, _ = load_or_create(SABER_VFX_DIR, "M_KyberBlade_Master", unreal.Material, unreal.MaterialFactoryNew())
    if mat is None:
        return None
    MEL.delete_all_material_expressions(mat)
    try:
        mat.set_editor_property("shading_model", unreal.MaterialShadingModel.MSM_UNLIT)
        mat.set_editor_property("blend_mode", unreal.BlendMode.BLEND_OPAQUE)
    except Exception:
        pass

    kyber = add_vector(mat, "KyberColor", KYBER_COLORS["Blue"], -700, -180)
    core = add_vector(mat, "CoreColor", (1.0, 1.0, 1.0, 1.0), -700, -20)
    intensity = add_scalar(mat, "EmissiveIntensity", 22.0, -700, 140)
    _ = add_scalar(mat, "UnstableIntensity", 0.0, -700, 260)
    _ = add_scalar(mat, "BladeExtensionAlpha", 1.0, -700, 380)

    fresnel = MEL.create_material_expression(mat, unreal.MaterialExpressionFresnel, -700, -340)
    lerp = MEL.create_material_expression(mat, unreal.MaterialExpressionLinearInterpolate, -420, -140)
    MEL.connect_material_expressions(core, "", lerp, "A")
    MEL.connect_material_expressions(kyber, "", lerp, "B")
    MEL.connect_material_expressions(fresnel, "", lerp, "Alpha")

    mul = MEL.create_material_expression(mat, unreal.MaterialExpressionMultiply, -180, -40)
    MEL.connect_material_expressions(lerp, "", mul, "A")
    MEL.connect_material_expressions(intensity, "", mul, "B")
    MEL.connect_material_property(mul, "", unreal.MaterialProperty.MP_EMISSIVE_COLOR)

    safe_recompile(mat)
    save_asset(mat)
    return mat


def build_kyber_instances(master):
    if master is None:
        return
    for name, rgba in KYBER_COLORS.items():
        mi, _ = load_or_create(
            SABER_INST_DIR,
            f"MI_Kyber_{name}",
            unreal.MaterialInstanceConstant,
            unreal.MaterialInstanceConstantFactoryNew(),
        )
        if mi is None:
            continue
        MEL.set_material_instance_parent(mi, master)
        MEL.set_material_instance_vector_parameter_value(mi, "KyberColor", unreal.LinearColor(*rgba))
        unstable = 0.65 if name == "Crimson" else 0.0
        MEL.set_material_instance_scalar_parameter_value(mi, "UnstableIntensity", unstable)
        MEL.set_material_instance_scalar_parameter_value(mi, "EmissiveIntensity", 24.0 if name != "Gold" else 20.0)
        save_asset(mi)


def build_scorch_decal_material():
    mat, _ = load_or_create(SABER_VFX_DIR, "M_SaberScorch_Decal", unreal.Material, unreal.MaterialFactoryNew())
    if mat is None:
        return None
    MEL.delete_all_material_expressions(mat)
    try:
        mat.set_editor_property("material_domain", unreal.MaterialDomain.MD_DEFERRED_DECAL)
        mat.set_editor_property("blend_mode", unreal.BlendMode.BLEND_TRANSLUCENT)
    except Exception:
        pass

    base_char = add_vector(mat, "CharColor", (0.03, 0.03, 0.03, 1.0), -640, -180)
    hot_col = add_vector(mat, "MoltenColor", (1.0, 0.34, 0.04, 1.0), -640, 20)
    heat = add_scalar(mat, "HeatIntensity", 1.0, -640, 200)
    rough = add_scalar(mat, "CharRoughness", 0.88, -640, 320)

    em_mul = MEL.create_material_expression(mat, unreal.MaterialExpressionMultiply, -320, 60)
    MEL.connect_material_expressions(hot_col, "", em_mul, "A")
    MEL.connect_material_expressions(heat, "", em_mul, "B")
    em_boost = MEL.create_material_expression(mat, unreal.MaterialExpressionMultiply, -140, 60)
    boost_val = add_scalar(mat, "EmissiveBoost", 18.0, -320, 220)
    MEL.connect_material_expressions(em_mul, "", em_boost, "A")
    MEL.connect_material_expressions(boost_val, "", em_boost, "B")

    MEL.connect_material_property(base_char, "", unreal.MaterialProperty.MP_BASE_COLOR)
    MEL.connect_material_property(rough, "", unreal.MaterialProperty.MP_ROUGHNESS)
    MEL.connect_material_property(em_boost, "", unreal.MaterialProperty.MP_EMISSIVE_COLOR)

    safe_recompile(mat)
    save_asset(mat)
    return mat


def build_simple_emissive_vfx_mat(pkg, name, color, intensity, additive=True):
    mat, _ = load_or_create(pkg, name, unreal.Material, unreal.MaterialFactoryNew())
    if mat is None:
        return None
    MEL.delete_all_material_expressions(mat)
    try:
        mat.set_editor_property("shading_model", unreal.MaterialShadingModel.MSM_UNLIT)
        mat.set_editor_property(
            "blend_mode",
            unreal.BlendMode.BLEND_ADDITIVE if additive else unreal.BlendMode.BLEND_TRANSLUCENT,
        )
    except Exception:
        pass
    col = add_vector(mat, "TintColor", color, -560, -80)
    pwr = add_scalar(mat, "Intensity", intensity, -560, 100)
    mul = MEL.create_material_expression(mat, unreal.MaterialExpressionMultiply, -260, 0)
    MEL.connect_material_expressions(col, "", mul, "A")
    MEL.connect_material_expressions(pwr, "", mul, "B")
    MEL.connect_material_property(mul, "", unreal.MaterialProperty.MP_EMISSIVE_COLOR)
    safe_recompile(mat)
    save_asset(mat)
    return mat


def build_force_distortion_material():
    mat, _ = load_or_create(COMBAT_VFX_DIR, "M_ForceDistortion_Refraction", unreal.Material, unreal.MaterialFactoryNew())
    if mat is None:
        return None
    MEL.delete_all_material_expressions(mat)
    try:
        mat.set_editor_property("shading_model", unreal.MaterialShadingModel.MSM_UNLIT)
        mat.set_editor_property("blend_mode", unreal.BlendMode.BLEND_TRANSLUCENT)
    except Exception:
        pass
    opacity = add_scalar(mat, "DistortionAlpha", 0.18, -500, -40)
    refract = add_scalar(mat, "DistortionIOR", 1.12, -500, 100)
    edge_col = add_vector(mat, "EdgeTint", (0.28, 0.72, 1.0, 1.0), -500, -200)
    MEL.connect_material_property(edge_col, "", unreal.MaterialProperty.MP_EMISSIVE_COLOR)
    MEL.connect_material_property(opacity, "", unreal.MaterialProperty.MP_OPACITY)
    try:
        MEL.connect_material_property(refract, "", unreal.MaterialProperty.MP_REFRACTION)
    except Exception:
        pass
    safe_recompile(mat)
    save_asset(mat)
    return mat


def scaffold_niagara_systems():
    targets = [
        (SABER_VFX_DIR, "NS_Lightsaber_Blade"),
        (COMBAT_VFX_DIR, "NS_Saber_Sparks_Metal"),
        (COMBAT_VFX_DIR, "NS_Saber_Sparks_Stone"),
        (COMBAT_VFX_DIR, "NS_Saber_ClashFlare"),
        (COMBAT_VFX_DIR, "NS_Force_PushWave"),
        (ENV_VFX_DIR, "NS_Environment_Embers"),
        (ENV_VFX_DIR, "NS_Environment_Dust"),
    ]
    factory_cls = getattr(unreal, "NiagaraSystemFactoryNew", None)
    sys_cls = getattr(unreal, "NiagaraSystem", None)
    if factory_cls is None or sys_cls is None:
        report["warnings"].append("NiagaraSystemFactoryNew not exposed in this UE 5.9 Python env; materials ready for manual/template binding.")
        return

    for pkg, name in targets:
        try:
            obj, _ = load_or_create(pkg, name, sys_cls, factory_cls())
            if obj is not None:
                save_asset(obj)
                report["niagara_systems"].append(f"{pkg}/{name}")
        except Exception as exc:
            report["warnings"].append(f"Niagara scaffold skipped for {pkg}/{name}: {exc}")


def build_audio_bindings_manifest():
    scan_roots = [
        "/Game/ImportedAssets/Audio/SFX",
        "/Game/Audio/SFX",
        "/Game/Essential_Foosteps_SK/CUE",
    ]
    found_by_root = {}
    total = 0
    for root in scan_roots:
        if EAL.does_directory_exist(root):
            assets = EAL.list_assets(root, recursive=True, include_folder=False)
            found_by_root[root] = [str(a) for a in assets[:200]]
            total += len(assets)
        else:
            found_by_root[root] = []

    report["audio_assets_found"] = total
    manifest = {
        "SchemaVersion": "1.0",
        "ElevenLabsCreditsSpentOnSFX": 0,
        "MetaSoundContracts": {
            "MS_Lightsaber_Core": {
                "Parameters": ["BladeVelocity", "SwingPitch", "HumIntensity", "IsIgnited", "ImpactForce", "WallScrapeIntensity"],
                "Triggers": ["OnIgnite", "OnRetract", "OnImpact", "OnClash"],
                "SeedAssets": [
                    "/Game/ImportedAssets/Audio/SFX/SFX_lightsaber_open",
                    "/Game/ImportedAssets/Audio/SFX/SFX_lightsaber_close",
                    "/Game/ImportedAssets/Audio/SFX/SFX_lightsaber_hum",
                    "/Game/ImportedAssets/Audio/SFX/SFX_lightsaber_swing",
                ],
            },
            "MS_DynamicMusic_Master": {
                "QuartzClock": "StarWarsMusicClock",
                "States": ["Exploration", "Stealth", "Combat", "BossFight", "Cinematic"],
                "BPM": {"Exploration": 88, "Stealth": 76, "Combat": 124, "BossFight": 138, "Cinematic": 84},
            },
        },
        "ScannedAssets": found_by_root,
    }
    os.makedirs(os.path.dirname(AUDIO_MANIFEST_PATH), exist_ok=True)
    with open(AUDIO_MANIFEST_PATH, "w", encoding="utf-8") as f:
        json.dump(manifest, f, indent=2)


def main():
    unreal.log("=== Saber VFX, Kyber Blades & Audio Bindings Builder ===")
    kyber_master = build_kyber_blade_master()
    build_kyber_instances(kyber_master)
    build_scorch_decal_material()
    build_simple_emissive_vfx_mat(COMBAT_VFX_DIR, "M_SaberSpark_Emissive", (1.0, 0.78, 0.32, 1.0), 16.0, True)
    build_simple_emissive_vfx_mat(ENV_VFX_DIR, "M_Ember_Particle", (1.0, 0.36, 0.08, 1.0), 10.0, True)
    build_simple_emissive_vfx_mat(ENV_VFX_DIR, "M_DustMote_Particle", (0.72, 0.66, 0.56, 1.0), 1.2, False)
    build_force_distortion_material()
    scaffold_niagara_systems()
    build_audio_bindings_manifest()

    os.makedirs(os.path.dirname(REPORT_PATH), exist_ok=True)
    with open(REPORT_PATH, "w", encoding="utf-8") as f:
        json.dump(report, f, indent=2)

    unreal.log(
        f"Saber VFX/Audio done: {len(report['created_assets'])} created, "
        f"{report['audio_assets_found']} audio assets indexed, "
        f"{len(report['errors'])} errors. Report: {REPORT_PATH}"
    )


if __name__ == "__main__":
    main()
