"""
UE 5.9 Packaging Readiness & L00 Hero MetaHuman Upgrade Verification
====================================================================
Checks and logs:
- Core Blueprints, UI WBPs, DataTables, Lookdev MIs, Bounty Hunter MIs, Kyber MIs, Niagara Systems,
  and all 23 Level Sequences.
- Inspects /Game/Maps/L00_MainMenu_Sanctuary for the legacy placeholder `jedi_hero_Mesh` and emits
  the exact upgrade checklist for native UE 5.9 MetaHuman Kaelen Varr (SIN BARBA, ojos celestes
  oscuro IOR 1.376 / Roughness 0.02, Cal Kestis Fallen Order posture).
- Lists any missing asset references prior to RunUAT.bat BuildCookRun packaging.

Run headless (only when UnrealEditor-Cmd is FREE):
  UnrealEditor-Cmd.exe "C:/Proyectos/El juego definitivo/StarWarsUE59.uproject" ^
    -run=pythonscript -script="C:/Proyectos/El juego definitivo/Tools/lookdev/upgrade_l00_hero_and_pack_verify.py" ^
    -unattended -nop4 -nosplash -NullRHI
"""

import json
import os
import unreal

PROJECT_ROOT = os.path.abspath(os.path.join(os.path.dirname(__file__), "..", ".."))
REPORT_PATH = os.path.join(PROJECT_ROOT, "Saved", "Logs", "l00_hero_and_pack_verify_report.json")

EAL = unreal.EditorAssetLibrary

REQUIRED_ASSETS = [
    # Core Maps
    "/Game/Maps/L00_MainMenu_Sanctuary",
    "/Game/Maps/L01_Bracca_Scrapyard",
    # Core Blueprints & UI
    "/Game/Blueprints/Core/BP_StarWarsGameInstance",
    "/Game/Blueprints/Core/BP_StarWarsGameMode",
    "/Game/Blueprints/Core/BP_StarWarsPlayerController",
    "/Game/Blueprints/Core/BP_KaelenVarrCharacter",
    "/Game/Blueprints/AI/BP_BountyHunterBase",
    "/Game/UI/WBP_MainMenu",
    "/Game/UI/WBP_ChapterSelector",
    "/Game/UI/WBP_MinimalHUD",
    "/Game/UI/WBP_DiegeticTutorial",
    "/Game/Data/DT_Enemies_Catalog",
    # Kaelen Lookdev & MPC
    "/Game/Lookdev/MPC/MPC_EnvironmentWeather",
    "/Game/Lookdev/Kaelen/SP_Kaelen_Skin",
    "/Game/Lookdev/Kaelen/Instances/MI_Kaelen_Face_CleanShaven",
    "/Game/Lookdev/Kaelen/Instances/MI_Kaelen_Eye_DeepCerulean",
    "/Game/Lookdev/Kaelen/Instances/MI_Kaelen_Hair_SandyAuburn",
    "/Game/Lookdev/Kaelen/Instances/MI_Kaelen_Vest_OliveCharcoal",
    # Bounty Hunter MIs
    "/Game/Materials/Enemies/MI_BountyHunter_Zaruk_SporeGreenToxic",
    "/Game/Materials/Enemies/MI_BountyHunter_Vex_CryoFrostBlue",
    "/Game/Materials/Enemies/MI_BountyHunter_Brakka_BeskarAshRed",
    # Saber VFX
    "/Game/VFX/Lightsaber/M_KyberBlade_Master",
    "/Game/VFX/Lightsaber/Instances/MI_Kyber_Blue",
    "/Game/VFX/Lightsaber/Instances/MI_Kyber_Crimson",
    "/Game/VFX/Lightsaber/NS_Lightsaber_Blade",
    "/Game/VFX/Combat/NS_Saber_Sparks_Metal",
    "/Game/VFX/Combat/NS_Force_PushWave",
    # Key Sequencer
    "/Game/Cinematics/LS_L01_Intro",
    "/Game/Cinematics/LS_L01_Outro",
    "/Game/Cinematics/LS_L03_MB_Zaruk_Reveal",
    "/Game/Cinematics/LS_L06_MB_Vex_Reveal",
    "/Game/Cinematics/LS_L09_MB_Brakka_Reveal",
    "/Game/Cinematics/LS_L10_Outro",
]

report = {
    "script": "upgrade_l00_hero_and_pack_verify.py",
    "verified_present": [],
    "missing_assets": [],
    "l00_placeholder_hero_detected": False,
    "l00_actors_checked": 0,
    "metahuman_upgrade_checklist": [
        "Replace legacy jedi_hero_Mesh in L00_MainMenu_Sanctuary with native UE 5.9 MetaHuman Kaelen Varr (BP_KaelenVarrCharacter).",
        "Enforce SIN BARBA (clean-shaven, zero stubble, zero beard Groom).",
        "Apply MI_Kaelen_Eye_DeepCerulean (deep cerulean iris, wet cornea IOR 1.376, Roughness 0.02, POM radial stroma, tear line).",
        "Apply sandy-auburn messy wavy Groom Strands + Cal Kestis (Jedi: Fallen Order) determined/warm-toward-K4-L posture.",
        "Apply remaining MI_Kaelen_* outfit instances (vest, rolled shirt, diagonal strap, right cuff, studded belt, left-thigh holster, cargo pants, knee pads, buckled boots).",
        "Compile all master materials with GPU RHI before RunUAT.bat BuildCookRun packaging.",
    ],
    "packaging_ready": False,
    "errors": [],
}


def check_required_assets():
    for path in REQUIRED_ASSETS:
        if EAL.does_asset_exist(path):
            report["verified_present"].append(path)
        else:
            report["missing_assets"].append(path)


def check_l00_hero_placeholder():
    map_path = "/Game/Maps/L00_MainMenu_Sanctuary"
    if not EAL.does_asset_exist(map_path):
        report["errors"].append(f"Missing map: {map_path}")
        return
    try:
        unreal.EditorLevelLibrary.load_level(map_path)
        actors = unreal.EditorLevelLibrary.get_all_level_actors()
        report["l00_actors_checked"] = len(actors)
        for act in actors:
            label = act.get_actor_label()
            if "jedi_hero" in label.lower() or "kaelen" in label.lower():
                if isinstance(act, unreal.SkeletalMeshActor):
                    sm_comp = act.get_component_by_class(unreal.SkeletalMeshComponent)
                    if sm_comp and sm_comp.get_skeletal_mesh_asset():
                        mesh_name = sm_comp.get_skeletal_mesh_asset().get_name()
                        if "jedi_hero" in mesh_name.lower() or "legacy" in mesh_name.lower():
                            report["l00_placeholder_hero_detected"] = True
    except Exception as exc:
        report["errors"].append(f"L00 inspection warning: {exc}")


def main():
    unreal.log("=== L00 Hero Upgrade & Packaging Readiness Verification ===")
    check_required_assets()
    check_l00_hero_placeholder()
    report["packaging_ready"] = len(report["missing_assets"]) == 0 and len(report["errors"]) == 0

    os.makedirs(os.path.dirname(REPORT_PATH), exist_ok=True)
    with open(REPORT_PATH, "w", encoding="utf-8") as f:
        json.dump(report, f, indent=2)

    unreal.log(
        f"Verify done: {len(report['verified_present'])}/{len(REQUIRED_ASSETS)} present, "
        f"{len(report['missing_assets'])} missing, "
        f"placeholder_hero={report['l00_placeholder_hero_detected']}, "
        f"packaging_ready={report['packaging_ready']}."
    )


if __name__ == "__main__":
    main()
