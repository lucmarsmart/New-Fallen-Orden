"""
build_l01_bracca.py — UE 5.9 Level Builder for /Game/Maps/L01_Bracca_Scrapyard
Multi-sector industrial Venator scrapyard under acid rain atmosphere:
- Lumen narrative lighting (amber safe-path beacons vs red Imperial danger lights)
- Parkour wall-run slabs & zipline endpoints
- 4 combat arenas + Sargento-Comandante Drax 3-phase boss platform
- Force Echo pose actor (DeadBodies_Poses_nikoff)
- Solid collision setup, PlayerStart (Spawn_L01_ScrapyardIntro), Sky/Fog/PostProcess
"""

import os
import sys

SCRIPT_DIR = os.path.dirname(os.path.abspath(__file__))
if SCRIPT_DIR not in sys.path:
    sys.path.insert(0, SCRIPT_DIR)

import unreal  # type: ignore
import level_builder_utils as lbu


MAP_PATH = "/Game/Maps/L01_Bracca_Scrapyard"
REPORT_PATH = r"C:\Proyectos\El juego definitivo\Saved\Logs\l01_bracca_report.json"

MAT_RUSTY_METAL = "/Game/Fab/Megascans/Surfaces/Rusty_Metal_Sheet_tj4kedvcw/High/tj4kedvcw_tier_1/Materials/MI_tj4kedvcw"
MAT_DIRT_GROUND = "/Game/Fab/Megascans/Surfaces/Dirt_Ground_xdhhefr/High/xdhhefr_tier_1/Materials/MI_xdhhefr"
MESH_FLOOR_BIG = "/Game/ImportedAssets/Environments/SciFiModular/Floors/template-floor-big/StaticMeshes/SM_SciFi_template_floor_big"
MESH_BALCONY = "/Game/ImportedAssets/Environments/SciFiModular/Floors/balcony-floor/StaticMeshes/SM_SciFi_balcony_floor"
MESH_GANTRY = "/Game/ImportedAssets/Environments/Coruscant/coruscant_props_kit/StaticMeshes/IndustrialGantryArch"
MESH_CRATE_STACK = "/Game/ImportedAssets/Environments/Coruscant/coruscant_props_kit/StaticMeshes/ImperialCrateStack"
MESH_CONTAINER = "/Game/ImportedAssets/Environments/SciFiModular/Props/container-wide/StaticMeshes/SM_SciFi_container_wide"
MESH_PYLON = "/Game/ImportedAssets/Environments/Coruscant/coruscant_props_kit/StaticMeshes/CoruscantHoloPylon"


def _build_sector_platform(name: str, center_x: float, center_y: float, z: float, scale_xy: float = 5.0):
    return lbu.spawn_static_mesh(
        MESH_FLOOR_BIG,
        location=(center_x, center_y, z),
        scale=(scale_xy, scale_xy, 1.0),
        material_path=MAT_RUSTY_METAL,
        collision_profile="BlockAll",
        label=name,
        tags=["BraccaSector", "SolidFloor"],
    )


def _add_amber_beacon(name: str, loc):
    lbu.spawn_static_mesh(MESH_PYLON, loc, scale=(0.9, 0.9, 0.9), label=f"{name}_Mesh", tags=["SafePathBeacon"])
    lbu.spawn_point_light(
        (loc[0], loc[1], loc[2] + 130.0),
        color_rgb=(1.0, 0.62, 0.16),
        intensity=4200.0,
        attenuation_radius=1200.0,
        label=f"{name}_AmberLight",
    )


def _add_imperial_danger_light(name: str, loc):
    lbu.spawn_point_light(
        loc,
        color_rgb=(1.0, 0.12, 0.12),
        intensity=5500.0,
        attenuation_radius=1400.0,
        label=f"{name}_RedDangerLight",
        tags=["ImperialDangerLight"],
    )


def build_l01_bracca() -> None:
    lbu.create_new_level(MAP_PATH)

    # 1. Acid Rain Night Atmosphere & Lumen Volumetric Fog
    lbu.setup_base_lighting(
        sun_rotation=(-28.0, -45.0, 0.0),
        sun_color=(0.45, 0.62, 0.85),
        sun_intensity=1.8,
        fog_density=0.032,
        fog_color=(0.12, 0.18, 0.24),
        sky_intensity=0.85,
    )

    # 2. Sector 0: Scrapyard Intro Deck & PlayerStart
    _build_sector_platform("Sector0_IntroDeck", 0.0, 0.0, 0.0, scale_xy=5.5)
    ps = lbu.spawn_actor(
        unreal.PlayerStart,
        location=(0.0, -250.0, 110.0),
        rotation=(0.0, 90.0, 0.0),
        label="PlayerStart_L01_ScrapyardIntro",
        tags=["Spawn_L01_ScrapyardIntro"],
    )
    if ps:
        ps.player_start_tag = unreal.Name("Spawn_L01_ScrapyardIntro")
    _add_amber_beacon("Beacon_Intro_01", (-280.0, 320.0, 10.0))

    # Venator Wreckage Silhouette & Burning Debris
    lbu.spawn_static_mesh(
        "/Game/ImportedAssets/Vehicles/Imperial/star_destroyer_aaa/StaticMeshes/SM_StarDestroyer_AAA",
        location=(-2400.0, 5200.0, 950.0),
        rotation=(18.0, -35.0, 22.0),
        scale=(1.4, 1.4, 1.4),
        label="Venator_Wreckage_Silhouette",
        tags=["VenatorWreck"],
    )
    lbu.spawn_niagara(
        "/Game/Vefects/Free_Fire/Shared/Particles/NS_Fire_Big",
        location=(-650.0, 1100.0, 60.0),
        label="Scrapyard_Fire_01",
    )

    # 3. Combat Arena 1 (Stormtroopers + Scout Trooper)
    _build_sector_platform("Arena1_ScrapyardDeck", 0.0, 1800.0, 0.0, scale_xy=6.5)
    lbu.spawn_static_mesh(MESH_CRATE_STACK, (-320.0, 1650.0, 10.0), label="Arena1_Cover_Left", tags=["CoverProp"])
    lbu.spawn_static_mesh(MESH_CONTAINER, (360.0, 1950.0, 10.0), rotation=(0.0, 25.0, 0.0), label="Arena1_Cover_Right", tags=["CoverProp"])
    _add_imperial_danger_light("Arena1_Imperial", (0.0, 1800.0, 420.0))
    lbu.spawn_marker((-220.0, 1950.0, 95.0), label="EnemySpawn_A1_Stormtrooper_1", tags=["EnemySpawn", "ENM_EX_01", "Arena_1"])
    lbu.spawn_marker((240.0, 2020.0, 95.0), label="EnemySpawn_A1_Scout_1", tags=["EnemySpawn", "ENM_EX_02", "Arena_1"])

    # 4. Parkour Wall-Run Corridor -> Arena 2
    lbu.spawn_static_mesh(
        MESH_BALCONY,
        location=(-460.0, 3100.0, 220.0),
        rotation=(0.0, 0.0, 90.0),
        scale=(4.0, 1.0, 2.5),
        material_path=MAT_RUSTY_METAL,
        collision_profile="BlockAll",
        label="WallRun_Slab_01",
        tags=["WallRunSlab"],
    )
    lbu.spawn_static_mesh(
        MESH_BALCONY,
        location=(460.0, 3850.0, 260.0),
        rotation=(0.0, 0.0, -90.0),
        scale=(4.0, 1.0, 2.5),
        material_path=MAT_RUSTY_METAL,
        collision_profile="BlockAll",
        label="WallRun_Slab_02",
        tags=["WallRunSlab"],
    )
    _add_amber_beacon("Beacon_WallRun_Entry", (-220.0, 2650.0, 10.0))

    # Combat Arena 2
    _build_sector_platform("Arena2_GantryYard", 0.0, 4900.0, 180.0, scale_xy=7.0)
    lbu.spawn_static_mesh(MESH_GANTRY, (0.0, 4900.0, 180.0), scale=(1.5, 1.5, 1.5), label="Arena2_GantryArch", tags=["BraccaArchitecture"])
    _add_imperial_danger_light("Arena2_Imperial", (0.0, 4900.0, 620.0))
    lbu.spawn_marker((-300.0, 5050.0, 275.0), label="EnemySpawn_A2_Stormtrooper_1", tags=["EnemySpawn", "ENM_EX_01", "Arena_2"])
    lbu.spawn_marker((300.0, 5050.0, 275.0), label="EnemySpawn_A2_Syndicate_1", tags=["EnemySpawn", "ENM_EX_04", "Arena_2"])

    # Force Echo Pose Actor (DeadBodies_Poses_nikoff) in side alcove of Arena 2
    lbu.spawn_skeletal_mesh(
        "/Game/DeadBodies_Poses_nikoff/Demo/Mannequins/Meshes/SKM_Manny_Simple",
        location=(-640.0, 4750.0, 195.0),
        rotation=(0.0, 35.0, 0.0),
        anim_path="/Game/DeadBodies_Poses_nikoff/Animations/AS_DeadBody_Pose_Sit_01",
        label="ForceEcho_Scrapper_01",
        tags=["ForceEcho", "Echo_L01_01"],
    )
    lbu.spawn_point_light((-640.0, 4750.0, 280.0), color_rgb=(0.35, 0.8, 1.0), intensity=2400.0, attenuation_radius=550.0, label="ForceEcho_Glow_01")

    # 5. Zipline Gap -> Combat Arena 3 -> Combat Arena 4
    lbu.spawn_marker((0.0, 5550.0, 320.0), label="Zipline_01_Start", tags=["ZiplineStart", "Zipline_01"])
    lbu.spawn_marker((0.0, 6900.0, 140.0), label="Zipline_01_End", tags=["ZiplineEnd", "Zipline_01"])
    _add_amber_beacon("Beacon_Zipline_Start", (120.0, 5520.0, 190.0))

    _build_sector_platform("Arena3_ReactorCatwalk", 0.0, 7400.0, 120.0, scale_xy=6.5)
    _add_imperial_danger_light("Arena3_Imperial", (0.0, 7400.0, 520.0))
    lbu.spawn_marker((-250.0, 7550.0, 215.0), label="EnemySpawn_A3_Purge_1", tags=["EnemySpawn", "ENM_EX_03", "Arena_3"])
    lbu.spawn_marker((250.0, 7550.0, 215.0), label="EnemySpawn_A3_Scout_2", tags=["EnemySpawn", "ENM_EX_02", "Arena_3"])

    _build_sector_platform("Arena4_PreBossHangar", 0.0, 9300.0, 120.0, scale_xy=7.0)
    lbu.spawn_static_mesh(
        "/Game/ImportedAssets/Environments/Coruscant/coruscant_hangar_facade/StaticMeshes/SM_CoruscantHangarFacade",
        location=(0.0, 10150.0, 120.0),
        rotation=(0.0, 180.0, 0.0),
        scale=(1.3, 1.3, 1.3),
        label="Arena4_ImperialGateFacade",
        tags=["BraccaArchitecture"],
    )
    lbu.spawn_marker((0.0, 9500.0, 215.0), label="EnemySpawn_A4_Purge_Squad", tags=["EnemySpawn", "ENM_EX_03", "Arena_4"])

    # 6. Boss Arena: Sargento-Comandante Drax 3-Phase Boss Platform
    _build_sector_platform("BossArena_DraxPlatform", 0.0, 11800.0, 200.0, scale_xy=9.5)
    lbu.spawn_niagara(
        "/Game/Vefects/Free_Fire/Shared/Particles/NS_Fire_Medium",
        location=(-680.0, 11900.0, 220.0),
        label="BossArena_Fire_Left",
    )
    lbu.spawn_niagara(
        "/Game/Vefects/Free_Fire/Shared/Particles/NS_Fire_Medium",
        location=(680.0, 11900.0, 220.0),
        label="BossArena_Fire_Right",
    )
    _add_imperial_danger_light("BossArena_RedKey", (0.0, 12000.0, 760.0))
    lbu.spawn_marker((0.0, 12150.0, 295.0), rotation=(0.0, -90.0, 0.0), label="BossSpawn_Drax_3Phase", tags=["BossSpawn", "Drax_Boss", "Arena_Boss"])

    # Surrounding canyon rocks (RuralAustralia rocks only — NO roads or poles)
    for i, (rx, ry, rz) in enumerate([(-2200.0, 2400.0, -200.0), (2300.0, 4600.0, -180.0), (-2400.0, 8200.0, -160.0), (2500.0, 11400.0, -150.0)]):
        lbu.spawn_static_mesh(
            "/Game/RuralAustralia/StaticMeshes/Rocks/Cliff_M_02/SM_Cliff_M_02_A",
            location=(rx, ry, rz),
            rotation=(0.0, float(i * 65), 0.0),
            scale=(2.5, 2.5, 2.5),
            material_path=MAT_DIRT_GROUND,
            label=f"Bracca_OuterCliff_{i+1}",
            tags=["BraccaBackdrop"],
        )

    lbu.audit_and_write_report(MAP_PATH, REPORT_PATH)
    lbu.save_current_level(MAP_PATH)


if __name__ == "__main__":
    build_l01_bracca()
