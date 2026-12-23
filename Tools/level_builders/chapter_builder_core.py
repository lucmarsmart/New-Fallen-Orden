"""
chapter_builder_core.py — Shared parametric builder for Chapters L02 through L10.
Constructs multi-sector levels with:
- Atmosphere, Lumen directional/sky/fog/PostProcess
- PlayerStart with exact SpawnTag
- Optional Mount Zone or Speeder Highway (e.g., 2.4km Lothal, 3.1km Tatooine)
- Parkour wall-run slabs & zipline endpoints
- Combat arenas with enemy spawn markers
- Optional Bounty Hunter mini-boss arena & spawn marker (L03, L06, L09)
- Force Echo pose actor(s)
- Chapter Boss multi-phase arena
- Solid BlockAll collision + JSON audit report
"""

import os
from typing import Dict, List, Optional, Tuple

import unreal  # type: ignore
import level_builder_utils as lbu


MESH_FLOOR_BIG = "/Game/ImportedAssets/Environments/SciFiModular/Floors/template-floor-big/StaticMeshes/SM_SciFi_template_floor_big"
MESH_BALCONY = "/Game/ImportedAssets/Environments/SciFiModular/Floors/balcony-floor/StaticMeshes/SM_SciFi_balcony_floor"
MESH_GANTRY = "/Game/ImportedAssets/Environments/Coruscant/coruscant_props_kit/StaticMeshes/IndustrialGantryArch"
MESH_CRATE = "/Game/ImportedAssets/Environments/Coruscant/coruscant_props_kit/StaticMeshes/ImperialCrateStack"
MESH_PYLON = "/Game/ImportedAssets/Environments/Coruscant/coruscant_props_kit/StaticMeshes/CoruscantHoloPylon"
MESH_CLIFF_L = "/Game/RuralAustralia/StaticMeshes/Rocks/Cliff_L_01/SM_Cliff_L_01_A"
MESH_CLIFF_M = "/Game/RuralAustralia/StaticMeshes/Rocks/Cliff_M_02/SM_Cliff_M_02_A"
MESH_ECHO_CHAR = "/Game/DeadBodies_Poses_nikoff/Demo/Mannequins/Meshes/SKM_Manny_Simple"
ANIM_ECHO_SIT = "/Game/DeadBodies_Poses_nikoff/Animations/AS_DeadBody_Pose_Sit_01"
VFX_FIRE_MED = "/Game/Vefects/Free_Fire/Shared/Particles/NS_Fire_Medium"


def build_chapter_from_spec(spec: Dict) -> Dict:
    map_path = spec["map_path"]
    chapter_id = spec["chapter_id"]
    report_path = rf"C:\Proyectos\El juego definitivo\Saved\Logs\{chapter_id.lower()}_report.json"

    lbu.create_new_level(map_path)

    # 1. Lighting & Atmosphere
    lbu.setup_base_lighting(
        sun_rotation=spec.get("sun_rotation", (-32.0, -60.0, 0.0)),
        sun_color=spec.get("sun_color", (1.0, 0.9, 0.78)),
        sun_intensity=spec.get("sun_intensity", 3.5),
        fog_density=spec.get("fog_density", 0.018),
        fog_color=spec.get("fog_color", (0.2, 0.25, 0.35)),
        sky_intensity=spec.get("sky_intensity", 1.0),
    )

    floor_mat = spec["floor_material"]
    cliff_mat = spec.get("cliff_material", floor_mat)
    accent_color = spec.get("accent_light_color", (0.35, 0.8, 1.0))

    # 2. Landing / Intro Platform + PlayerStart
    lbu.spawn_static_mesh(
        MESH_FLOOR_BIG,
        location=(0.0, 0.0, 0.0),
        scale=(6.0, 6.0, 1.0),
        material_path=floor_mat,
        collision_profile="BlockAll",
        label=f"{chapter_id}_IntroPlatform",
        tags=[chapter_id, "SolidFloor"],
    )
    ps = lbu.spawn_actor(
        unreal.PlayerStart,
        location=(0.0, -240.0, 110.0),
        rotation=(0.0, 90.0, 0.0),
        label=f"PlayerStart_{chapter_id}",
        tags=[spec["spawn_tag"]],
    )
    if ps:
        ps.player_start_tag = unreal.Name(spec["spawn_tag"])

    # Optional Aegis-9 parked silhouette at landing pad
    if spec.get("include_aegis_pad", True):
        lbu.spawn_static_mesh(
            "/Game/ImportedAssets/Vehicles/Imperial/star_destroyer_aaa/StaticMeshes/SM_StarDestroyer_AAA",
            location=(-550.0, -650.0, 180.0),
            rotation=(0.0, -45.0, 0.0),
            scale=(0.28, 0.28, 0.28),
            label=f"{chapter_id}_Aegis9_Docked",
            tags=["Aegis9"],
        )

    cursor_y = 1800.0

    # 3. Mount Zone or Speeder Highway
    mount_id = spec.get("mount_id", "")
    highway_len_cm = float(spec.get("speeder_highway_cm", 0.0))
    if highway_len_cm > 0.0:
        # Build segmented speeder highway (each big floor tile scaled 8x along Y)
        seg_count = max(4, int(highway_len_cm / 20000.0))
        seg_step = highway_len_cm / seg_count
        for s in range(seg_count):
            sy = cursor_y + s * seg_step
            lbu.spawn_static_mesh(
                MESH_FLOOR_BIG,
                location=(0.0, sy, 0.0),
                scale=(6.0, 14.0, 1.0),
                material_path=floor_mat,
                collision_profile="BlockAll",
                label=f"{chapter_id}_SpeederHighway_Seg{s+1}",
                tags=["SpeederHighway", "SolidFloor"],
            )
            lbu.spawn_point_light(
                (0.0, sy, 480.0),
                color_rgb=accent_color,
                intensity=4500.0,
                attenuation_radius=2200.0,
                label=f"{chapter_id}_HighwayBeacon_{s+1}",
            )
        lbu.spawn_marker((0.0, cursor_y - 400.0, 95.0), label=f"MountSpawn_{mount_id}", tags=["MountSpawn", mount_id])
        cursor_y += highway_len_cm + 1400.0
    elif mount_id:
        lbu.spawn_static_mesh(
            MESH_FLOOR_BIG,
            location=(0.0, cursor_y, 0.0),
            scale=(8.0, 8.0, 1.0),
            material_path=floor_mat,
            collision_profile="BlockAll",
            label=f"{chapter_id}_MountZone",
            tags=["MountZone", mount_id, "SolidFloor"],
        )
        lbu.spawn_marker((180.0, cursor_y - 200.0, 95.0), label=f"MountSpawn_{mount_id}", tags=["MountSpawn", mount_id])
        cursor_y += 2400.0

    # 4. Combat Arenas + Parkour + Zipline
    for idx, enemy_ids in enumerate(spec.get("arena_enemies", [["ENM_EX_01"], ["ENM_EX_02"]])):
        lbu.spawn_static_mesh(
            MESH_FLOOR_BIG,
            location=(0.0, cursor_y, float(idx * 120)),
            scale=(7.0, 7.0, 1.0),
            material_path=floor_mat,
            collision_profile="BlockAll",
            label=f"{chapter_id}_CombatArena_{idx+1}",
            tags=["CombatArena", f"Arena_{idx+1}", "SolidFloor"],
        )
        lbu.spawn_static_mesh(
            MESH_CRATE,
            location=(-340.0, cursor_y - 120.0, float(idx * 120) + 10.0),
            label=f"{chapter_id}_Arena{idx+1}_Cover",
            tags=["CoverProp"],
        )
        lbu.spawn_point_light(
            (0.0, cursor_y, float(idx * 120) + 460.0),
            color_rgb=accent_color,
            intensity=4800.0,
            attenuation_radius=1600.0,
            label=f"{chapter_id}_Arena{idx+1}_Light",
        )
        for e_idx, eid in enumerate(enemy_ids):
            ex = -260.0 + e_idx * 260.0
            lbu.spawn_marker(
                (ex, cursor_y + 180.0, float(idx * 120) + 95.0),
                label=f"EnemySpawn_A{idx+1}_{eid}_{e_idx+1}",
                tags=["EnemySpawn", eid, f"Arena_{idx+1}"],
            )

        # Add parkour wall-run slab between arenas
        if idx == 0:
            lbu.spawn_static_mesh(
                MESH_BALCONY,
                location=(-480.0, cursor_y + 1100.0, 220.0),
                rotation=(0.0, 0.0, 90.0),
                scale=(4.0, 1.0, 2.5),
                material_path=floor_mat,
                collision_profile="BlockAll",
                label=f"{chapter_id}_WallRunSlab_01",
                tags=["WallRunSlab"],
            )
        cursor_y += 2200.0

    # Force Echo Pose Actor
    lbu.spawn_skeletal_mesh(
        MESH_ECHO_CHAR,
        location=(-520.0, cursor_y - 1400.0, 140.0),
        rotation=(0.0, 35.0, 0.0),
        anim_path=ANIM_ECHO_SIT,
        label=f"ForceEcho_{chapter_id}_01",
        tags=["ForceEcho", f"Echo_{chapter_id}_01"],
    )

    # 5. Optional Bounty Hunter Mini-Boss Arena (L03, L06, L09)
    bounty_hunter = spec.get("bounty_hunter")
    if bounty_hunter:
        lbu.spawn_static_mesh(
            MESH_FLOOR_BIG,
            location=(0.0, cursor_y, 200.0),
            scale=(8.0, 8.0, 1.0),
            material_path=floor_mat,
            collision_profile="BlockAll",
            label=f"{chapter_id}_BountyHunterArena",
            tags=["BountyHunterArena", bounty_hunter["id"], "SolidFloor"],
        )
        lbu.spawn_point_light(
            (0.0, cursor_y, 680.0),
            color_rgb=(1.0, 0.28, 0.14),
            intensity=6500.0,
            attenuation_radius=1800.0,
            label=f"{chapter_id}_BountyHunter_WarningLight",
        )
        lbu.spawn_marker(
            (0.0, cursor_y + 240.0, 295.0),
            rotation=(0.0, -90.0, 0.0),
            label=f"BountyHunterSpawn_{bounty_hunter['id']}",
            tags=["BountyHunterSpawn", bounty_hunter["id"], bounty_hunter["tag"]],
        )
        cursor_y += 2500.0

    # 6. Chapter Boss Multi-Phase Arena
    lbu.spawn_static_mesh(
        MESH_FLOOR_BIG,
        location=(0.0, cursor_y, 240.0),
        scale=(10.0, 10.0, 1.0),
        material_path=floor_mat,
        collision_profile="BlockAll",
        label=f"{chapter_id}_BossArena",
        tags=["BossArena", "SolidFloor"],
    )
    lbu.spawn_static_mesh(
        MESH_GANTRY,
        location=(0.0, cursor_y + 450.0, 240.0),
        scale=(1.6, 1.6, 1.6),
        label=f"{chapter_id}_BossGate",
        tags=["BossArchitecture"],
    )
    lbu.spawn_niagara(VFX_FIRE_MED, location=(-640.0, cursor_y + 120.0, 260.0), label=f"{chapter_id}_BossVFX_L")
    lbu.spawn_niagara(VFX_FIRE_MED, location=(640.0, cursor_y + 120.0, 260.0), label=f"{chapter_id}_BossVFX_R")
    lbu.spawn_marker(
        (0.0, cursor_y + 320.0, 335.0),
        rotation=(0.0, -90.0, 0.0),
        label=f"BossSpawn_{chapter_id}",
        tags=["BossSpawn", spec["boss_tag"]],
    )

    # 7. RuralAustralia Cliffs Perimeter (Rocks ONLY — NO roads or poles)
    for i, (cx, cy_ratio) in enumerate([(-2200.0, 0.2), (2300.0, 0.45), (-2400.0, 0.7), (2400.0, 0.92)]):
        lbu.spawn_static_mesh(
            MESH_CLIFF_L if i % 2 == 0 else MESH_CLIFF_M,
            location=(cx, cursor_y * cy_ratio, -160.0),
            rotation=(0.0, float(i * 55), 0.0),
            scale=(2.4, 2.4, 2.4),
            material_path=cliff_mat,
            label=f"{chapter_id}_PerimeterCliff_{i+1}",
            tags=["BackdropCliff"],
        )

    summary = lbu.audit_and_write_report(map_path, report_path)
    lbu.save_current_level(map_path)
    return summary
