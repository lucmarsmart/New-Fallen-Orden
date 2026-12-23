"""
build_l00_main_menu.py — UE 5.9 Level Builder for /Game/Maps/L00_MainMenu_Sanctuary
Real-time cinematic main menu scene:
- Aegis-9 landing pad & ship silhouette
- Kaelen Varr hero spot (no beard, dark cerulean eyes, Fallen Order determined posture) + BD-1/K4-L droid companion
- Warm amber sanctuary rim vs cool twilight/cerulean Lumen volumetric lighting
- SkyAtmosphere, DirectionalLight, ExponentialHeightFog, PostProcessVolume
- CineCameraActor framed at 35mm, PlayerStart
"""

import os
import sys

SCRIPT_DIR = os.path.dirname(os.path.abspath(__file__))
if SCRIPT_DIR not in sys.path:
    sys.path.insert(0, SCRIPT_DIR)

import unreal  # type: ignore
import level_builder_utils as lbu


MAP_PATH = "/Game/Maps/L00_MainMenu_Sanctuary"
REPORT_PATH = r"C:\Proyectos\El juego definitivo\Saved\Logs\l00_main_menu_report.json"


def build_l00_main_menu() -> None:
    lbu.create_new_level(MAP_PATH)

    # 1. Atmospheric & Lumen Volumetric Lighting
    lbu.setup_base_lighting(
        sun_rotation=(-18.0, -135.0, 0.0),
        sun_color=(1.0, 0.78, 0.56),
        sun_intensity=4.5,
        fog_density=0.018,
        fog_color=(0.14, 0.24, 0.38),
        sky_intensity=1.2,
    )

    # 2. Sanctuary Cliff Backdrop & Landing Pad
    lbu.spawn_static_mesh(
        "/Game/ImportedAssets/Environments/SciFiModular/Floors/template-floor-big/StaticMeshes/SM_SciFi_template_floor_big",
        location=(0.0, 0.0, 0.0),
        scale=(6.0, 6.0, 1.0),
        material_path="/Game/Fab/Megascans/Surfaces/Rusty_Metal_Sheet_tj4kedvcw/High/tj4kedvcw_tier_1/Materials/MI_tj4kedvcw",
        label="LandingPad_Base",
        tags=["LandingPad", "L00_Geo"],
    )

    # Landing pad rim trim & perimeter pylons
    for idx, (px, py, yaw) in enumerate(
        [
            (-420.0, -320.0, 25.0),
            (420.0, -320.0, -25.0),
            (-460.0, 320.0, 155.0),
            (460.0, 320.0, -155.0),
        ]
    ):
        lbu.spawn_static_mesh(
            "/Game/ImportedAssets/Environments/Coruscant/coruscant_props_kit/StaticMeshes/CoruscantHoloPylon",
            location=(px, py, 10.0),
            rotation=(0.0, yaw, 0.0),
            scale=(1.2, 1.2, 1.2),
            label=f"PadBeacon_Pylon_{idx+1}",
            tags=["LandingPadBeacon"],
        )
        lbu.spawn_point_light(
            location=(px, py, 140.0),
            color_rgb=(1.0, 0.62, 0.22),
            intensity=2800.0,
            attenuation_radius=900.0,
            label=f"PadBeacon_WarmLight_{idx+1}",
        )

    # Surrounding rocky cliff silhouette
    cliff_specs = [
        ("/Game/RuralAustralia/StaticMeshes/Rocks/Cliff_L_01/SM_Cliff_L_01_A", (-1800.0, 1600.0, -180.0), (0.0, 45.0, 0.0), (2.2, 2.2, 2.2)),
        ("/Game/RuralAustralia/StaticMeshes/Rocks/Cliff_L_01/SM_Cliff_L_01_B", (1950.0, 1400.0, -200.0), (0.0, -55.0, 0.0), (2.4, 2.4, 2.4)),
        ("/Game/RuralAustralia/StaticMeshes/Rocks/Cliff_M_01/SM_Cliff_M_01_A", (0.0, 2600.0, -120.0), (0.0, 90.0, 0.0), (3.0, 3.0, 2.6)),
    ]
    for i, (mesh, loc, rot, scl) in enumerate(cliff_specs):
        lbu.spawn_static_mesh(mesh, loc, rot, scl, label=f"Sanctuary_Cliff_{i+1}", tags=["L00_Backdrop"])

    # 3. Aegis-9 Ship Silhouette (background landing pad centerpiece)
    lbu.spawn_static_mesh(
        "/Game/ImportedAssets/Vehicles/Imperial/star_destroyer_aaa/StaticMeshes/SM_StarDestroyer_AAA",
        location=(-320.0, 820.0, 210.0),
        rotation=(4.0, -118.0, -3.0),
        scale=(0.35, 0.35, 0.35),
        label="Aegis9_ShipSilhouette",
        tags=["Aegis9", "HeroProp"],
    )
    # Cool engine/underbelly rim light on Aegis-9
    lbu.spawn_spot_light(
        location=(-320.0, 620.0, 450.0),
        rotation=(-35.0, 90.0, 0.0),
        color_rgb=(0.25, 0.68, 1.0),
        intensity=18000.0,
        attenuation_radius=2400.0,
        label="Aegis9_CoolRimLight",
    )

    # 4. Kaelen Varr Hero Spot (Fallen Order determined posture, no beard, dark cerulean eyes) + K4-L Droid
    lbu.spawn_skeletal_mesh(
        "/Game/ImportedAssets/Characters/LegacyHero/jedi_hero/SkeletalMeshes/jedi_hero_Mesh",
        location=(95.0, -60.0, 18.0),
        rotation=(0.0, -155.0, 0.0),
        scale=(1.0, 1.0, 1.0),
        anim_path="/Game/ImportedAssets/Characters/LegacyHero/jedi_hero/SkeletalMeshes/SK_LegacyJediHeroJedi_Idle",
        label="KaelenVarr_MenuHero",
        tags=["HeroSpot", "KaelenVarr", "NoBeard_CeruleanEyes"],
    )
    lbu.spawn_skeletal_mesh(
        "/Game/ImportedAssets/Characters/LegacyHero/jedi_hero/SkeletalMeshes/BD1_Droid",
        location=(145.0, -35.0, 18.0),
        rotation=(0.0, -140.0, 0.0),
        scale=(1.0, 1.0, 1.0),
        label="K4L_DroidCompanion",
        tags=["HeroSpot", "DroidCompanion"],
    )
    # Warm key light + cool cerulean rim for Kaelen Varr
    lbu.spawn_spot_light(
        location=(280.0, -240.0, 210.0),
        rotation=(-25.0, 135.0, 0.0),
        color_rgb=(1.0, 0.78, 0.52),
        intensity=14000.0,
        attenuation_radius=1200.0,
        inner_cone=18.0,
        outer_cone=36.0,
        label="Kaelen_WarmKeyLight",
    )
    lbu.spawn_spot_light(
        location=(-80.0, 120.0, 185.0),
        rotation=(-20.0, -45.0, 0.0),
        color_rgb=(0.25, 0.72, 1.0),
        intensity=11000.0,
        attenuation_radius=1000.0,
        inner_cone=20.0,
        outer_cone=40.0,
        label="Kaelen_CeruleanRimLight",
    )

    # Campfire / Landing Pad Ember VFX
    lbu.spawn_niagara(
        "/Game/Vefects/Free_Fire/Shared/Particles/NS_Fire_Small",
        location=(240.0, 80.0, 22.0),
        label="Sanctuary_Brazier_VFX",
    )

    # 5. CineCameraActor framed at 35mm
    cam = lbu.spawn_actor(
        unreal.CineCameraActor,
        location=(310.0, -310.0, 148.0),
        rotation=(-4.5, 132.0, 0.0),
        label="CineCam_MainMenu_35mm",
        tags=["MainMenuCamera"],
    )
    if cam:
        cc = cam.get_cine_camera_component()
        cc.current_focal_length = 35.0
        cc.current_aperture = 2.8
        cc.focus_settings.focus_method = unreal.CameraFocusMethod.MANUAL
        cc.focus_settings.manual_focus_distance = 330.0

    # 6. PlayerStart
    ps = lbu.spawn_actor(
        unreal.PlayerStart,
        location=(0.0, -180.0, 110.0),
        rotation=(0.0, 90.0, 0.0),
        label="PlayerStart_L00_MainMenu",
        tags=["Spawn_L00_MainMenu"],
    )
    if ps:
        ps.player_start_tag = unreal.Name("Spawn_L00_MainMenu")

    lbu.audit_and_write_report(MAP_PATH, REPORT_PATH)
    lbu.save_current_level(MAP_PATH)


if __name__ == "__main__":
    build_l00_main_menu()
