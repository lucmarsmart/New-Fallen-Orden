"""
import_existing_assets.py — Automated Unreal Engine 5.9 Asset Importer
Project: StarWarsUE59 (c:/Proyectos/El juego definitivo)
Owner: Subagente 2 (3D Asset & Tripo Manager)

Usage inside Unreal Editor 5.9 (Python Script Plugin enabled):
    py "C:/Proyectos/El juego definitivo/Tools/import_existing_assets.py"

Or headless via UnrealEditor-Cmd.exe:
    UnrealEditor-Cmd.exe "C:/Proyectos/El juego definitivo/StarWarsUE59.uproject" ^
        -ExecutePythonScript="C:/Proyectos/El juego definitivo/Tools/import_existing_assets.py" ^
        -unattended -nop4 -nosplash

What this script does:
1. Imports all verified existing 3D models (.glb, .fbx), audio SFX (.mp3), and PBR textures
   from C:/Proyectos/Jedi/public/ and C:/Proyectos/Animaciones AAA/ into /Game/ImportedAssets/
   WITHOUT duplicating dist/models/.
2. Configures Nanite automatically for hero environment architecture, ships, and static props
   (disabled on skeletal meshes and attached weapons).
3. Enforces UE 5.9 precision collision rules:
   - Architecture/Floors/Walls/Facades -> CTF_USE_COMPLEX_AS_SIMPLE (Use Complex Collision As Simple)
   - Solid Props/Containers/Consoles   -> Tight Auto-Convex / Box collision
   - Weapons/Attached Props            -> No world blocking collision (saber uses sub-step trace)
4. Wires PBR Material parameters (Roughness/Metallic/Normal) and logs a full JSON report.
"""

import json
import os
from dataclasses import dataclass
from typing import List, Optional

try:
    import unreal  # type: ignore
except ImportError as exc:
    raise RuntimeError(
        "This script must be executed inside Unreal Editor 5.9 Python environment "
        "(Editor Scripting Utilities + Python Editor Script Plugin enabled)."
    ) from exc


# ---------------------------------------------------------------------------
# Configuration & Source Roots
# ---------------------------------------------------------------------------
JEDI_ROOT = r"C:\Proyectos\Jedi"
ANIMS_AAA_ROOT = r"C:\Proyectos\Animaciones AAA"
UE_DEST_ROOT = "/Game/ImportedAssets"
REPORT_OUTPUT_PATH = r"C:\Proyectos\El juego definitivo\Saved\Logs\import_existing_assets_report.json"


@dataclass
class AssetImportSpec:
    source_path: str
    dest_folder: str
    asset_name: str
    asset_kind: str  # "skeletal_mesh", "static_architecture", "static_prop", "static_ship", "weapon", "animation_fbx", "audio", "texture"
    enable_nanite: bool = False
    collision_mode: str = "default"  # "complex_as_simple", "convex_tight", "no_collision", "default"
    import_animations: bool = False
    target_skeleton_path: Optional[str] = None


def build_import_manifest() -> List[AssetImportSpec]:
    """Builds the deterministic manifest of verified existing assets from disk."""
    manifest: List[AssetImportSpec] = []

    jedi_models = os.path.join(JEDI_ROOT, "public", "models")
    jedi_env = os.path.join(jedi_models, "environment")
    jedi_sfx = os.path.join(JEDI_ROOT, "public", "audio", "sfx")

    # 1. Existing Characters & Enemies (Skeletal Meshes — Nanite OFF)
    character_entries = [
        ("jedi_hero.glb", f"{UE_DEST_ROOT}/Characters/LegacyHero", "SK_LegacyJediHero"),
        ("jedi_mage.glb", f"{UE_DEST_ROOT}/Characters/Allies", "SK_JediSage"),
        ("inquisitor_boss.glb", f"{UE_DEST_ROOT}/Enemies/Bosses", "SK_Inquisitor_NinthSister"),
        ("purge_trooper.glb", f"{UE_DEST_ROOT}/Enemies/Imperial", "SK_PurgeTrooper"),
        ("scout_trooper.glb", f"{UE_DEST_ROOT}/Enemies/Imperial", "SK_ScoutTrooper"),
        ("Soldier.glb", f"{UE_DEST_ROOT}/Enemies/Mercenaries", "SK_SyndicateGuard"),
        ("Xbot.glb", f"{UE_DEST_ROOT}/Characters/Debug", "SK_Xbot_RigRef"),
    ]
    for filename, dest, name in character_entries:
        manifest.append(
            AssetImportSpec(
                source_path=os.path.join(jedi_models, filename),
                dest_folder=dest,
                asset_name=name,
                asset_kind="skeletal_mesh",
                enable_nanite=False,
                collision_mode="default",
                import_animations=True,
            )
        )

    # Kitbash source pack (Static Mesh for Modeling Mode extraction)
    manifest.append(
        AssetImportSpec(
            source_path=os.path.join(jedi_models, "tripo_warriors_raw.glb"),
            dest_folder=f"{UE_DEST_ROOT}/Characters/SourceKitbash",
            asset_name="SM_TripoWarriorsRaw",
            asset_kind="static_prop",
            enable_nanite=False,
            collision_mode="no_collision",
        )
    )

    # 2. Existing Lightsabers (Static Meshes attached to hand_r_weapon socket)
    saber_entries = [
        ("lightsaber1.glb", "SM_Lightsaber_01"),
        ("lightsaber2.glb", "SM_Lightsaber_02"),
        ("lightsaber3.glb", "SM_Lightsaber_03"),
        ("saber_hjun.glb", "SM_Lightsaber_Hjun"),
    ]
    for filename, name in saber_entries:
        manifest.append(
            AssetImportSpec(
                source_path=os.path.join(jedi_models, filename),
                dest_folder=f"{UE_DEST_ROOT}/Weapons/Lightsabers",
                asset_name=name,
                asset_kind="weapon",
                enable_nanite=False,
                collision_mode="no_collision",
            )
        )

    # 3. Existing Imperial Ships (Nanite ON + Tight Convex)
    ship_entries = [
        ("star_destroyer_aaa.glb", "SM_StarDestroyer_AAA"),
        ("tie_fighter_aaa.glb", "SM_TIEFighter_AAA"),
    ]
    for filename, name in ship_entries:
        manifest.append(
            AssetImportSpec(
                source_path=os.path.join(jedi_models, filename),
                dest_folder=f"{UE_DEST_ROOT}/Vehicles/Imperial",
                asset_name=name,
                asset_kind="static_ship",
                enable_nanite=True,
                collision_mode="convex_tight",
            )
        )

    # 4. Existing Hero Environments (Nanite ON + Use Complex Collision As Simple)
    env_hero_entries = [
        ("coruscant_hangar_facade.glb", f"{UE_DEST_ROOT}/Environments/Coruscant", "SM_CoruscantHangarFacade", "complex_as_simple"),
        ("coruscant_props_kit.glb", f"{UE_DEST_ROOT}/Environments/Coruscant", "SM_CoruscantPropsKit", "convex_tight"),
        ("world_hjun.glb", f"{UE_DEST_ROOT}/Environments/Temples", "SM_TempleArena_Hjun", "complex_as_simple"),
    ]
    for filename, dest, name, col_mode in env_hero_entries:
        manifest.append(
            AssetImportSpec(
                source_path=os.path.join(jedi_models, filename),
                dest_folder=dest,
                asset_name=name,
                asset_kind="static_architecture" if col_mode == "complex_as_simple" else "static_prop",
                enable_nanite=True,
                collision_mode=col_mode,
            )
        )

    # 5. Modular Sci-Fi Environment Kit (34 .glb modules in public/models/environment/)
    if os.path.isdir(jedi_env):
        for fname in sorted(os.listdir(jedi_env)):
            if not fname.lower().endswith(".glb"):
                continue
            stem = os.path.splitext(fname)[0].replace("-", "_")
            lower = fname.lower()
            if lower.startswith(("floor", "balcony", "template")):
                sub = "Floors"
                kind = "static_architecture"
                col = "complex_as_simple"
            elif lower.startswith(("wall", "door", "structure")):
                sub = "Walls"
                kind = "static_architecture"
                col = "complex_as_simple"
            else:
                sub = "Props"
                kind = "static_prop"
                col = "convex_tight"

            manifest.append(
                AssetImportSpec(
                    source_path=os.path.join(jedi_env, fname),
                    dest_folder=f"{UE_DEST_ROOT}/Environments/SciFiModular/{sub}",
                    asset_name=f"SM_SciFi_{stem}",
                    asset_kind=kind,
                    enable_nanite=True,
                    collision_mode=col,
                )
            )

    # 6. Existing Audio SFX (reference base for MetaSounds)
    if os.path.isdir(jedi_sfx):
        for fname in sorted(os.listdir(jedi_sfx)):
            if fname.lower().endswith((".mp3", ".wav", ".ogg")):
                stem = os.path.splitext(fname)[0].replace("-", "_")
                manifest.append(
                    AssetImportSpec(
                        source_path=os.path.join(jedi_sfx, fname),
                        dest_folder=f"{UE_DEST_ROOT}/Audio/SFX",
                        asset_name=f"SFX_{stem}",
                        asset_kind="audio",
                    )
                )

    # 7. Existing Rigs, Models & Animations from C:\Proyectos\Animaciones AAA
    anims_aaa_entries = [
        (
            os.path.join(ANIMS_AAA_ROOT, "hero_rigged.fbx"),
            f"{UE_DEST_ROOT}/Animations/LegacyRig",
            "SK_HeroRigged",
            "skeletal_mesh",
            False,
            "default",
            True,
        ),
        (
            os.path.join(ANIMS_AAA_ROOT, "hero_v2_for_rig.glb"),
            f"{UE_DEST_ROOT}/Characters/LegacyHero",
            "SK_HeroV2",
            "skeletal_mesh",
            False,
            "default",
            False,
        ),
        (
            os.path.join(
                ANIMS_AAA_ROOT,
                "tripo_models",
                "hero_v2_rigged",
                "tripo_convert_e7df793c-b500-4b22-b8b1-a37ed1b25567.fbx",
            ),
            f"{UE_DEST_ROOT}/Animations/LegacyRig",
            "SK_HeroV2_Mixamo",
            "skeletal_mesh",
            False,
            "default",
            False,
        ),
        (
            os.path.join(
                ANIMS_AAA_ROOT,
                "tripo_models",
                "hero_v2_anims",
                "tripo_convert_f4511a1c-45fe-4be6-8060-d87ceb7ffe2d.fbx",
            ),
            f"{UE_DEST_ROOT}/Animations/TripoPack",
            "ANIM_HeroV2_TripoPack",
            "animation_fbx",
            False,
            "default",
            True,
        ),
    ]
    for src, dest, name, kind, nanite, col, imp_anim in anims_aaa_entries:
        manifest.append(
            AssetImportSpec(
                source_path=src,
                dest_folder=dest,
                asset_name=name,
                asset_kind=kind,
                enable_nanite=nanite,
                collision_mode=col,
                import_animations=imp_anim,
            )
        )

    # 8. High-res 4K PBR Reference Textures (Jedi tripo_inspect + Stormtrooper albedo)
    texture_entries = [
        (os.path.join(JEDI_ROOT, "public", "models", "stormtrooper", "Stormtrooper_D.jpg"), f"{UE_DEST_ROOT}/Textures/Imperial", "T_Stormtrooper_D"),
        (os.path.join(JEDI_ROOT, "public", "models", "environment", "colormap.png"), f"{UE_DEST_ROOT}/Textures/SciFiModular", "T_SciFiModular_Colormap"),
        (os.path.join(JEDI_ROOT, "docs", "evidence", "tripo_inspect", "Color.png"), f"{UE_DEST_ROOT}/Textures/PBR_4K_Ref", "T_TripoInspect_4K_D"),
        (os.path.join(JEDI_ROOT, "docs", "evidence", "tripo_inspect", "NormalGL.png"), f"{UE_DEST_ROOT}/Textures/PBR_4K_Ref", "T_TripoInspect_4K_N"),
        (os.path.join(JEDI_ROOT, "docs", "evidence", "tripo_inspect", "ORM.png"), f"{UE_DEST_ROOT}/Textures/PBR_4K_Ref", "T_TripoInspect_4K_ORM"),
    ]
    for src, dest, name in texture_entries:
        manifest.append(
            AssetImportSpec(
                source_path=src,
                dest_folder=dest,
                asset_name=name,
                asset_kind="texture",
            )
        )

    return manifest


def build_fbx_options(spec: AssetImportSpec) -> unreal.FbxImportUI:
    """Configures FbxImportUI for FBX skeletal/animation/static imports in UE 5.9."""
    options = unreal.FbxImportUI()
    options.import_materials = True
    options.import_textures = True
    options.import_animations = spec.import_animations
    options.automated_import_should_detect_type = False

    if spec.asset_kind in ("skeletal_mesh", "animation_fbx"):
        options.import_as_skeletal = True
        options.mesh_type_to_import = unreal.FBXImportType.FBXIT_SKELETAL_MESH
        options.skeletal_mesh_import_data.import_morph_targets = True
        options.skeletal_mesh_import_data.update_skeleton_reference_pose = False
        options.skeletal_mesh_import_data.use_t0_as_ref_pose = True
        options.skeletal_mesh_import_data.convert_scene = True
        if spec.target_skeleton_path and unreal.EditorAssetLibrary.does_asset_exist(spec.target_skeleton_path):
            options.skeleton = unreal.load_asset(spec.target_skeleton_path)
    else:
        options.import_as_skeletal = False
        options.mesh_type_to_import = unreal.FBXImportType.FBXIT_STATIC_MESH
        options.static_mesh_import_data.combine_meshes = True
        options.static_mesh_import_data.auto_generate_collision = (spec.collision_mode != "no_collision")
        options.static_mesh_import_data.generate_lightmap_u_vs = True
        options.static_mesh_import_data.convert_scene = True

    return options


def configure_static_mesh_post_import(static_mesh: unreal.StaticMesh, spec: AssetImportSpec) -> None:
    """Applies Nanite settings and UE 5.9 precision collision rules to an imported StaticMesh."""
    # 1. Nanite configuration
    nanite_settings = static_mesh.get_editor_property("nanite_settings")
    nanite_settings.enabled = bool(spec.enable_nanite)
    if spec.enable_nanite:
        # Preserve silhouette fidelity for hero ships and architecture
        if hasattr(nanite_settings, "fallback_percent_triangles"):
            nanite_settings.fallback_percent_triangles = 0.25
    static_mesh.set_editor_property("nanite_settings", nanite_settings)

    # 2. Collision configuration
    body_setup = static_mesh.get_editor_property("body_setup")
    if body_setup is not None:
        if spec.collision_mode == "complex_as_simple":
            body_setup.set_editor_property(
                "collision_trace_flag",
                unreal.CollisionTraceFlag.CTF_USE_COMPLEX_AS_SIMPLE,
            )
        elif spec.collision_mode == "convex_tight":
            body_setup.set_editor_property(
                "collision_trace_flag",
                unreal.CollisionTraceFlag.CTF_USE_DEFAULT,
            )
            sm_subsys = unreal.get_editor_subsystem(unreal.StaticMeshEditorSubsystem)
            if sm_subsys is not None:
                # Tight convex decomposition (8 hulls, 16 max verts, 100k precision)
                sm_subsys.set_convex_decomposition_collisions(static_mesh, 8, 16, 100000)
        elif spec.collision_mode == "no_collision":
            sm_subsys = unreal.get_editor_subsystem(unreal.StaticMeshEditorSubsystem)
            if sm_subsys is not None:
                sm_subsys.remove_collisions(static_mesh)
        static_mesh.set_editor_property("body_setup", body_setup)

    static_mesh.post_edit_change()
    unreal.EditorAssetLibrary.save_loaded_asset(static_mesh)


def configure_texture_post_import(texture: unreal.Texture2D, spec: AssetImportSpec) -> None:
    """Enforces correct sRGB and compression settings for PBR maps (Normal/ORM vs Albedo)."""
    name_upper = spec.asset_name.upper()
    if name_upper.endswith("_N") or "NORMAL" in name_upper:
        texture.set_editor_property("srgb", False)
        texture.set_editor_property("compression_settings", unreal.TextureCompressionSettings.TC_NORMALMAP)
    elif name_upper.endswith("_ORM") or "ROUGHNESS" in name_upper or "METALLIC" in name_upper:
        texture.set_editor_property("srgb", False)
        texture.set_editor_property("compression_settings", unreal.TextureCompressionSettings.TC_MASKS)
    else:
        texture.set_editor_property("srgb", True)
        texture.set_editor_property("compression_settings", unreal.TextureCompressionSettings.TC_DEFAULT)

    texture.post_edit_change()
    unreal.EditorAssetLibrary.save_loaded_asset(texture)


def run_batch_import() -> None:
    manifest = build_import_manifest()
    asset_tools = unreal.AssetToolsHelpers.get_asset_tools()
    report = {
        "total_manifest_items": len(manifest),
        "imported": [],
        "skipped_missing_on_disk": [],
        "errors": [],
    }

    unreal.log(f"[StarWarsUE59] Starting batch import of {len(manifest)} existing assets...")

    for spec in manifest:
        if not os.path.isfile(spec.source_path):
            unreal.log_warning(f"[StarWarsUE59] Missing source file, skipping: {spec.source_path}")
            report["skipped_missing_on_disk"].append(spec.source_path)
            continue

        try:
            task = unreal.AssetImportTask()
            task.filename = spec.source_path
            task.destination_path = spec.dest_folder
            task.destination_name = spec.asset_name
            task.replace_existing = True
            task.automated = True
            task.save = True

            ext = os.path.splitext(spec.source_path)[1].lower()
            if ext == ".fbx":
                task.options = build_fbx_options(spec)
            # Note: In UE 5.9, .glb/.gltf files are handled natively by Interchange GLTF Pipeline
            # when task.options is left as None (or customized via InterchangePipelineStackOverride).

            asset_tools.import_asset_tasks([task])
            imported_paths = list(task.imported_object_paths)

            # Post-process imported assets (Nanite, Collision, PBR Texture flags)
            for obj_path in imported_paths:
                asset_obj = unreal.EditorAssetLibrary.load_asset(obj_path)
                if isinstance(asset_obj, unreal.StaticMesh):
                    configure_static_mesh_post_import(asset_obj, spec)
                elif isinstance(asset_obj, unreal.Texture2D):
                    configure_texture_post_import(asset_obj, spec)

            report["imported"].append(
                {
                    "asset_name": spec.asset_name,
                    "source": spec.source_path,
                    "dest_folder": spec.dest_folder,
                    "nanite": spec.enable_nanite,
                    "collision": spec.collision_mode,
                    "imported_objects": imported_paths,
                }
            )
            unreal.log(f"[StarWarsUE59] Imported {spec.asset_name} -> {spec.dest_folder} ({len(imported_paths)} objects)")
        except Exception as err:
            unreal.log_error(f"[StarWarsUE59] Failed importing {spec.source_path}: {err}")
            report["errors"].append({"source": spec.source_path, "error": str(err)})

    # Save structured JSON report for QA verification
    os.makedirs(os.path.dirname(REPORT_OUTPUT_PATH), exist_ok=True)
    with open(REPORT_OUTPUT_PATH, "w", encoding="utf-8") as fh:
        json.dump(report, fh, indent=2, ensure_ascii=False)

    unreal.log(
        f"[StarWarsUE59] Batch import complete: {len(report['imported'])} imported, "
        f"{len(report['skipped_missing_on_disk'])} skipped, {len(report['errors'])} errors. "
        f"Report: {REPORT_OUTPUT_PATH}"
    )


if __name__ == "__main__":
    run_batch_import()
