"""
UE 5.9 Sequencer Automation: Phase 2 Levels L02-L10 Intro/Outro & Bounty Hunter Reveals
========================================================================================
Creates real-time Level Sequences under /Game/Cinematics/:
- LS_L02_Intro / LS_L02_Outro  (Bogano - Korrak mount, Node 1 hologram)
- LS_L03_Intro / LS_L03_Outro + LS_L03_MB_Zaruk_Reveal  (Felucia - Vexar mount, ENM_MB_01 Zaruk)
- LS_L04_Intro / LS_L04_Outro  (Lothal - Valkyrie-7 Speeder highway)
- LS_L05_Intro / LS_L05_Outro  (Tatooine - Dune sea, Veyra Korr duel)
- LS_L06_Intro / LS_L06_Outro + LS_L06_MB_Vex_Reveal    (Ilum - Boreal mount, ENM_MB_02 Vex, Malakor holocall)
- LS_L07_Intro / LS_L07_Outro  (Dathomir - Siltback mount, Vaelis)
- LS_L08_Intro / LS_L08_Outro  (Corellia - Orbital Drydock, Valkyrie-7, Krall-09)
- LS_L09_Intro / LS_L09_Outro + LS_L09_MB_Brakka_Reveal (Moraband - Sith catacombs, ENM_MB_03 Brakka)
- LS_L10_Intro / LS_L10_Outro  (Tython - Storm ridge, Kyber Citadel, Lord Malakor finale)

Protagonist visual/personality locks:
- SIN BARBA (clean-shaven, zero stubble)
- OJOS CELESTES OSCURO (deep cerulean iris, wet cornea IOR 1.376, Roughness 0.02)
- Cal Kestis (Star Wars Jedi: Fallen Order) brave/determined/solitary tone, warm with K4-L

Zero pre-rendered video policy: 100% real-time Level Sequencer + CineCameraActor.
Matches Data/Dialogue_Subtitles_ES.json cue IDs and Docs/09.

Run headless (after UnrealEditor-Cmd is free):
  UnrealEditor-Cmd.exe "C:/Proyectos/El juego definitivo/StarWarsUE59.uproject" ^
    -run=pythonscript -script="C:/Proyectos/El juego definitivo/Tools/lookdev/build_sequencer_l02_to_l10.py" ^
    -unattended -nop4 -nosplash -NullRHI
"""

import json
import os
import unreal

PROJECT_ROOT = os.path.abspath(os.path.join(os.path.dirname(__file__), "..", ".."))
REPORT_PATH = os.path.join(PROJECT_ROOT, "Saved", "Logs", "lookdev_sequencer_l02_to_l10_report.json")
DIALOGUE_PATH = os.path.join(PROJECT_ROOT, "Data", "Dialogue_Subtitles_ES.json")

ASSET_TOOLS = unreal.AssetToolsHelpers.get_asset_tools()
EAL = unreal.EditorAssetLibrary
CINEMATICS_DIR = "/Game/Cinematics"

report = {
    "script": "build_sequencer_l02_to_l10.py",
    "created_sequences": [],
    "updated_sequences": [],
    "cue_ids_linked": {},
    "warnings": [],
    "errors": [],
}


def load_dialogue_index():
    """Indexes Data/Dialogue_Subtitles_ES.json cues by trigger name."""
    by_trigger = {}
    if not os.path.exists(DIALOGUE_PATH):
        report["warnings"].append(f"Dialogue file missing: {DIALOGUE_PATH}")
        return by_trigger
    try:
        with open(DIALOGUE_PATH, "r", encoding="utf-8") as f:
            data = json.load(f)
        for cue in data.get("cues", []):
            trig = cue.get("trigger", "")
            by_trigger.setdefault(trig, []).append(cue.get("id", ""))
    except Exception as exc:
        report["warnings"].append(f"Failed parsing Dialogue_Subtitles_ES.json: {exc}")
    return by_trigger


def ensure_dir(path):
    if not EAL.does_directory_exist(path):
        EAL.make_directory(path)


def create_sequence(seq_name, fps, start_frame, end_frame, shots_spec, cue_ids):
    ensure_dir(CINEMATICS_DIR)
    full_path = f"{CINEMATICS_DIR}/{seq_name}"
    if EAL.does_asset_exist(full_path):
        seq = EAL.load_asset(full_path)
        report["updated_sequences"].append(full_path)
    else:
        factory = unreal.LevelSequenceFactoryNew()
        seq = ASSET_TOOLS.create_asset(seq_name, CINEMATICS_DIR, unreal.LevelSequence, factory)
        if seq is None:
            report["errors"].append(f"Failed to create sequence {full_path}")
            return None
        report["created_sequences"].append(full_path)

    try:
        seq.set_display_rate(unreal.FrameRate(fps, 1))
        seq.set_playback_start(start_frame)
        seq.set_playback_end(end_frame)
    except Exception as exc:
        report["warnings"].append(f"Frame rate/range warning on {seq_name}: {exc}")

    try:
        cam_cut_track = seq.add_track(unreal.MovieSceneCameraCutTrack) if hasattr(seq, "add_track") else seq.add_master_track(unreal.MovieSceneCameraCutTrack)
        cam_binding = seq.add_spawnable_from_class(unreal.CineCameraActor)
        cam_binding_id = seq.get_binding_id(cam_binding)

        cam_obj = cam_binding.get_object_template()
        if cam_obj is not None:
            cine_comp = cam_obj.get_cine_camera_component()
            if cine_comp is not None:
                filmback = unreal.CameraFilmbackSettings()
                filmback.sensor_width = 36.0
                filmback.sensor_height = 15.06  # 2.39:1 anamorphic feel
                cine_comp.set_editor_property("filmback", filmback)
                cine_comp.set_editor_property("current_focal_length", float(shots_spec[0]["focal_length_mm"]))
                cine_comp.set_editor_property("current_aperture", float(shots_spec[0]["aperture"]))

        for shot in shots_spec:
            sec = cam_cut_track.add_section()
            sec.set_range(shot["start"], shot["end"])
            try:
                sec.set_camera_binding_id(cam_binding_id)
            except Exception as exc:
                report["warnings"].append(f"Camera binding id warning on {seq_name}: {exc}")

        tr_track = cam_binding.add_track(unreal.MovieScene3DTransformTrack)
        tr_sec = tr_track.add_section()
        tr_sec.set_range(start_frame, end_frame)
        channels = tr_sec.get_all_channels()
        if len(channels) >= 6:
            for shot in shots_spec:
                frame = unreal.FrameNumber(shot["start"])
                loc = shot["loc"]
                rot = shot["rot"]
                channels[0].add_key(frame, float(loc[0]))
                channels[1].add_key(frame, float(loc[1]))
                channels[2].add_key(frame, float(loc[2]))
                channels[3].add_key(frame, float(rot[0]))
                channels[4].add_key(frame, float(rot[1]))
                channels[5].add_key(frame, float(rot[2]))
    except Exception as exc:
        report["warnings"].append(f"Track authoring warning on {seq_name}: {exc}")

    try:
        EAL.save_loaded_asset(seq, only_if_is_dirty=False)
    except Exception as exc:
        report["warnings"].append(f"Save warning on {seq_name}: {exc}")

    report["cue_ids_linked"][seq_name] = cue_ids
    return seq


def build_sequence_specs():
    """Returns dict of sequence_name -> (fps, start, end, shots_spec, dialogue_trigger)."""
    kaelen_note = "Clean-shaven Kaelen, deep cerulean eyes (IOR 1.376), Cal Kestis Fallen Order resolve."
    playblend_note = "Cubic PlayBlend back to player SpringArm camera (0.65s)."

    return {
        # L02 Bogano
        "LS_L02_Intro": (30, 0, 360, [
            {"name": "Establish_BoganoMesas", "start": 0, "end": 120, "focal_length_mm": 24.0, "aperture": 2.8,
             "loc": [-1600.0, -900.0, 520.0], "rot": [-12.0, 30.0, 0.0], "note": "Golden sunbeams over limestone mesas."},
            {"name": "Sera_IonicStormWarn", "start": 120, "end": 240, "focal_length_mm": 35.0, "aperture": 2.0,
             "loc": [-480.0, -240.0, 185.0], "rot": [-4.0, 18.0, 0.0], "note": "Sera Vance cockpit warning (L02_INTRO_SERA)."},
            {"name": "Kaelen_StepOut_PlayBlend", "start": 240, "end": 360, "focal_length_mm": 50.0, "aperture": 1.6,
             "loc": [-260.0, -90.0, 165.0], "rot": [-3.0, 8.0, 0.0], "note": f"{kaelen_note} {playblend_note}"},
        ], "LS_L02_Intro"),
        "LS_L02_Outro": (30, 0, 360, [
            {"name": "Node1_TahlHologram", "start": 0, "end": 180, "focal_length_mm": 50.0, "aperture": 1.8,
             "loc": [1800.0, -160.0, 175.0], "rot": [-5.0, 172.0, 0.0], "note": "Master Orin Tahl hologram (L02_OUTRO_TAHL)."},
            {"name": "Kaelen_WarmToK4L", "start": 180, "end": 270, "focal_length_mm": 85.0, "aperture": 2.0,
             "loc": [1920.0, -110.0, 168.0], "rot": [-3.0, 160.0, 0.0], "note": f"{kaelen_note} L02_OUTRO_KAELEN."},
            {"name": "Aegis9_Depart_Bogano", "start": 270, "end": 360, "focal_length_mm": 24.0, "aperture": 2.8,
             "loc": [2800.0, -950.0, 620.0], "rot": [10.0, 140.0, 0.0], "note": "Departure toward Felucia."},
        ], "LS_L02_Outro"),

        # L03 Felucia + Bounty Hunter ENM_MB_01 Zaruk
        "LS_L03_Intro": (30, 0, 360, [
            {"name": "Establish_BiolumeCanopy", "start": 0, "end": 150, "focal_length_mm": 24.0, "aperture": 2.8,
             "loc": [-1500.0, -820.0, 460.0], "rot": [-10.0, 26.0, 0.0], "note": "Bioluminescent fungal jungle canopy."},
            {"name": "Vexar_MountReveal", "start": 150, "end": 270, "focal_length_mm": 35.0, "aperture": 2.2,
             "loc": [-520.0, -210.0, 195.0], "rot": [-4.0, 14.0, 0.0], "note": "Mount_Bio_Vexar scouting canopy."},
            {"name": "Kaelen_PlayBlend", "start": 270, "end": 360, "focal_length_mm": 50.0, "aperture": 1.8,
             "loc": [-290.0, -80.0, 165.0], "rot": [-2.0, 6.0, 0.0], "note": f"{kaelen_note} {playblend_note}"},
        ], "LS_L03_Intro"),
        "LS_L03_MB_Zaruk_Reveal": (30, 0, 240, [
            {"name": "Jetpack_DropIn", "start": 0, "end": 90, "focal_length_mm": 35.0, "aperture": 2.2,
             "loc": [420.0, -340.0, 340.0], "rot": [-16.0, 128.0, 0.0], "note": "ENM_MB_01 Zaruk Spore-Hunter aerial drop."},
            {"name": "Zaruk_CloseUp_Taunt", "start": 90, "end": 180, "focal_length_mm": 85.0, "aperture": 2.0,
             "loc": [240.0, -140.0, 210.0], "rot": [-6.0, 145.0, 0.0], "note": "MI_BountyHunter_Zaruk_SporeGreenToxic highlight (L03_MB_INTRO_ZARUK)."},
            {"name": "Arena_PlayBlend", "start": 180, "end": 240, "focal_length_mm": 35.0, "aperture": 2.4,
             "loc": [520.0, 120.0, 190.0], "rot": [-4.0, -162.0, 0.0], "note": playblend_note},
        ], "MiniBoss_ENM_MB_01_Intro"),
        "LS_L03_Outro": (30, 0, 300, [
            {"name": "DoubleBladed_Ready", "start": 0, "end": 150, "focal_length_mm": 50.0, "aperture": 1.8,
             "loc": [2100.0, -160.0, 175.0], "rot": [-3.0, 168.0, 0.0], "note": f"{kaelen_note} L03_OUTRO_KAELEN."},
            {"name": "Depart_Lothal", "start": 150, "end": 300, "focal_length_mm": 24.0, "aperture": 2.8,
             "loc": [3000.0, -1100.0, 600.0], "rot": [12.0, 138.0, 0.0], "note": "Ascent toward Lothal."},
        ], "LS_L03_Outro"),

        # L04 Lothal
        "LS_L04_Intro": (30, 0, 360, [
            {"name": "Foundry_OchreDusk", "start": 0, "end": 120, "focal_length_mm": 24.0, "aperture": 2.8,
             "loc": [-1700.0, -980.0, 480.0], "rot": [-8.0, 28.0, 0.0], "note": "2.4km Valkyrie-7 highway + Plasma Foundry."},
            {"name": "Sera_Radio_Brief", "start": 120, "end": 240, "focal_length_mm": 35.0, "aperture": 2.0,
             "loc": [-440.0, -210.0, 175.0], "rot": [-3.0, 15.0, 0.0], "note": "L04_INTRO_SERA / L04_INTRO_KAELEN."},
            {"name": "Speeder_Mount_PlayBlend", "start": 240, "end": 360, "focal_length_mm": 50.0, "aperture": 1.8,
             "loc": [-320.0, -120.0, 155.0], "rot": [-5.0, 4.0, 0.0], "note": f"{kaelen_note} {playblend_note}"},
        ], "LS_L04_Intro"),
        "LS_L04_Outro": (30, 0, 300, [
            {"name": "Trap_Discussion", "start": 0, "end": 180, "focal_length_mm": 50.0, "aperture": 1.8,
             "loc": [2400.0, -220.0, 170.0], "rot": [-2.0, 165.0, 0.0], "note": "L04_OUTRO_SERA / L04_OUTRO_KAELEN."},
            {"name": "Depart_Tatooine", "start": 180, "end": 300, "focal_length_mm": 24.0, "aperture": 2.8,
             "loc": [3200.0, -1000.0, 560.0], "rot": [10.0, 140.0, 0.0], "note": "Aegis-9 leaps to Tatooine."},
        ], "LS_L04_Outro"),

        # L05 Tatooine
        "LS_L05_Intro": (30, 0, 360, [
            {"name": "TwinSun_DuneSea", "start": 0, "end": 150, "focal_length_mm": 24.0, "aperture": 2.8,
             "loc": [-1800.0, -920.0, 540.0], "rot": [-10.0, 32.0, 0.0], "note": "3.1km Valkyrie-7 dune sea chase vista."},
            {"name": "Veyra_Ambush_85mm", "start": 150, "end": 270, "focal_length_mm": 85.0, "aperture": 2.0,
             "loc": [-460.0, 80.0, 190.0], "rot": [-6.0, -14.0, 0.0], "note": "Veyra Korr crimson saber reveal (L05_INTRO_VEYRA)."},
            {"name": "Kaelen_PlayBlend", "start": 270, "end": 360, "focal_length_mm": 50.0, "aperture": 1.8,
             "loc": [-280.0, -90.0, 165.0], "rot": [-3.0, 8.0, 0.0], "note": f"{kaelen_note} {playblend_note}"},
        ], "LS_L05_Intro"),
        "LS_L05_Outro": (30, 0, 390, [
            {"name": "Veyra_Defeated_Duel", "start": 0, "end": 150, "focal_length_mm": 50.0, "aperture": 1.6,
             "loc": [2200.0, -180.0, 165.0], "rot": [-4.0, 170.0, 0.0], "note": "L05_OUTRO_KAELEN_1 / L05_OUTRO_VEYRA."},
            {"name": "Kaelen_Resolve_Ilum", "start": 150, "end": 270, "focal_length_mm": 85.0, "aperture": 2.0,
             "loc": [2320.0, -110.0, 172.0], "rot": [-2.0, 158.0, 0.0], "note": f"{kaelen_note} L05_OUTRO_KAELEN_2."},
            {"name": "TwinSun_Departure", "start": 270, "end": 390, "focal_length_mm": 24.0, "aperture": 2.8,
             "loc": [3400.0, -1200.0, 640.0], "rot": [10.0, 132.0, 0.0], "note": "Departure to Ilum."},
        ], "LS_L05_Outro"),

        # L06 Ilum + Bounty Hunter ENM_MB_02 Vex
        "LS_L06_Intro": (30, 0, 360, [
            {"name": "SapphireGlacier_Blizzard", "start": 0, "end": 150, "focal_length_mm": 24.0, "aperture": 2.8,
             "loc": [-1600.0, -900.0, 460.0], "rot": [-10.0, 28.0, 0.0], "note": "Ilum Kyber caverns & Mount_Bio_Boreal."},
            {"name": "CrackedCrystal_CloseUp", "start": 150, "end": 270, "focal_length_mm": 50.0, "aperture": 1.6,
             "loc": [-320.0, -110.0, 165.0], "rot": [-5.0, 16.0, 0.0], "note": kaelen_note},
            {"name": "Glacier_PlayBlend", "start": 270, "end": 360, "focal_length_mm": 35.0, "aperture": 2.2,
             "loc": [-420.0, -40.0, 180.0], "rot": [-3.0, 4.0, 0.0], "note": playblend_note},
        ], "LS_L06_Intro"),
        "LS_L06_MB_Vex_Reveal": (30, 0, 240, [
            {"name": "LaserSight_SnowMist", "start": 0, "end": 90, "focal_length_mm": 85.0, "aperture": 2.0,
             "loc": [640.0, -240.0, 290.0], "rot": [-8.0, 152.0, 0.0], "note": "Cryo sniper glint in blizzard."},
            {"name": "Vex_Reveal_Tele", "start": 90, "end": 180, "focal_length_mm": 85.0, "aperture": 1.8,
             "loc": [480.0, -180.0, 255.0], "rot": [-5.0, 160.0, 0.0], "note": "ENM_MB_02 MI_BountyHunter_Vex_CryoFrostBlue (L06_MB_INTRO_VEX)."},
            {"name": "Cover_PlayBlend", "start": 180, "end": 240, "focal_length_mm": 35.0, "aperture": 2.4,
             "loc": [220.0, 90.0, 185.0], "rot": [-4.0, -172.0, 0.0], "note": playblend_note},
        ], "MiniBoss_ENM_MB_02_Intro"),
        "LS_L06_Outro": (30, 0, 360, [
            {"name": "Malakor_Hologram", "start": 0, "end": 180, "focal_length_mm": 85.0, "aperture": 2.0,
             "loc": [2100.0, -160.0, 180.0], "rot": [-4.0, 172.0, 0.0], "note": "L06_OUTRO_MALAKOR."},
            {"name": "Kaelen_NewCrystal_Promise", "start": 180, "end": 360, "focal_length_mm": 50.0, "aperture": 1.6,
             "loc": [2220.0, -90.0, 170.0], "rot": [-2.0, 156.0, 0.0], "note": f"{kaelen_note} L06_OUTRO_KAELEN."},
        ], "LS_L06_Outro"),

        # L07 Dathomir
        "LS_L07_Intro": (30, 0, 330, [
            {"name": "CrimsonBasalt_EmeraldMist", "start": 0, "end": 140, "focal_length_mm": 24.0, "aperture": 2.8,
             "loc": [-1550.0, -880.0, 440.0], "rot": [-9.0, 26.0, 0.0], "note": "Dathomir swamps & Mount_Bio_Siltback."},
            {"name": "Sera_Kaelen_Exchange", "start": 140, "end": 260, "focal_length_mm": 35.0, "aperture": 2.0,
             "loc": [-380.0, -160.0, 175.0], "rot": [-3.0, 12.0, 0.0], "note": "L07_INTRO_SERA / L07_INTRO_KAELEN."},
            {"name": "Marsh_PlayBlend", "start": 260, "end": 330, "focal_length_mm": 50.0, "aperture": 1.8,
             "loc": [-290.0, -70.0, 165.0], "rot": [-2.0, 5.0, 0.0], "note": f"{kaelen_note} {playblend_note}"},
        ], "LS_L07_Intro"),
        "LS_L07_Outro": (30, 0, 270, [
            {"name": "Crossguard_PurifyNode", "start": 0, "end": 150, "focal_length_mm": 50.0, "aperture": 1.8,
             "loc": [2050.0, -140.0, 172.0], "rot": [-4.0, 166.0, 0.0], "note": "Sixth Kyber node purified."},
            {"name": "Ascent_Corellia", "start": 150, "end": 270, "focal_length_mm": 24.0, "aperture": 2.8,
             "loc": [2900.0, -960.0, 580.0], "rot": [12.0, 138.0, 0.0], "note": "Aegis-9 leaves Dathomir."},
        ], "LS_L07_Outro"),

        # L08 Corellia
        "LS_L08_Intro": (30, 0, 330, [
            {"name": "Orbital_Drydock12", "start": 0, "end": 140, "focal_length_mm": 24.0, "aperture": 2.8,
             "loc": [-1650.0, -920.0, 520.0], "rot": [-10.0, 28.0, 0.0], "note": "Upper-atmosphere Destroyer hull + Valkyrie-7."},
            {"name": "Sera_HomeTurf", "start": 140, "end": 250, "focal_length_mm": 35.0, "aperture": 2.0,
             "loc": [-410.0, -180.0, 178.0], "rot": [-3.0, 16.0, 0.0], "note": "L08_INTRO_SERA."},
            {"name": "Airlock_PlayBlend", "start": 250, "end": 330, "focal_length_mm": 50.0, "aperture": 1.8,
             "loc": [-280.0, -80.0, 165.0], "rot": [-2.0, 6.0, 0.0], "note": f"{kaelen_note} {playblend_note}"},
        ], "LS_L08_Intro"),
        "LS_L08_Outro": (30, 0, 330, [
            {"name": "Moraband_Brief", "start": 0, "end": 210, "focal_length_mm": 50.0, "aperture": 1.8,
             "loc": [2250.0, -190.0, 174.0], "rot": [-3.0, 168.0, 0.0], "note": "L08_OUTRO_SERA / L08_OUTRO_KAELEN."},
            {"name": "DropPod_Departure", "start": 210, "end": 330, "focal_length_mm": 24.0, "aperture": 2.8,
             "loc": [3150.0, -1080.0, 640.0], "rot": [10.0, 134.0, 0.0], "note": "Departure to Moraband."},
        ], "LS_L08_Outro"),

        # L09 Moraband + Bounty Hunter ENM_MB_03 Brakka
        "LS_L09_Intro": (30, 0, 330, [
            {"name": "Obsidian_Valley", "start": 0, "end": 140, "focal_length_mm": 24.0, "aperture": 2.8,
             "loc": [-1500.0, -860.0, 420.0], "rot": [-8.0, 26.0, 0.0], "note": "Volcanic black sand & saber-lit catacombs."},
            {"name": "Kaelen_IgniteSaber_GI", "start": 140, "end": 250, "focal_length_mm": 50.0, "aperture": 1.5,
             "loc": [-310.0, -110.0, 165.0], "rot": [-3.0, 14.0, 0.0], "note": f"{kaelen_note} L09_INTRO_KAELEN."},
            {"name": "Catacomb_PlayBlend", "start": 250, "end": 330, "focal_length_mm": 35.0, "aperture": 2.2,
             "loc": [-420.0, -40.0, 180.0], "rot": [-3.0, 4.0, 0.0], "note": playblend_note},
        ], "LS_L09_Intro"),
        "LS_L09_MB_Brakka_Reveal": (30, 0, 240, [
            {"name": "HeavyFootsteps_Ash", "start": 0, "end": 90, "focal_length_mm": 35.0, "aperture": 2.2,
             "loc": [380.0, -260.0, 130.0], "rot": [6.0, 136.0, 0.0], "note": "Low angle intimidating Beskar entrance."},
            {"name": "Brakka_CloseUp_85mm", "start": 90, "end": 180, "focal_length_mm": 85.0, "aperture": 2.0,
             "loc": [290.0, -130.0, 185.0], "rot": [-2.0, 152.0, 0.0], "note": "ENM_MB_03 MI_BountyHunter_Brakka_BeskarAshRed (L09_MB_INTRO_BRAKKA)."},
            {"name": "CatacombArena_PlayBlend", "start": 180, "end": 240, "focal_length_mm": 35.0, "aperture": 2.4,
             "loc": [480.0, 110.0, 190.0], "rot": [-4.0, -160.0, 0.0], "note": playblend_note},
        ], "MiniBoss_ENM_MB_03_Intro"),
        "LS_L09_Outro": (30, 0, 300, [
            {"name": "Nodes8_9_Reflection", "start": 0, "end": 180, "focal_length_mm": 50.0, "aperture": 1.6,
             "loc": [2100.0, -150.0, 170.0], "rot": [-3.0, 168.0, 0.0], "note": f"{kaelen_note} L09_OUTRO_KAELEN."},
            {"name": "Ascend_Tython", "start": 180, "end": 300, "focal_length_mm": 24.0, "aperture": 2.8,
             "loc": [3000.0, -1000.0, 620.0], "rot": [12.0, 136.0, 0.0], "note": "Final approach to Tython."},
        ], "LS_L09_Outro"),

        # L10 Tython Finale
        "LS_L10_Intro": (30, 0, 360, [
            {"name": "KyberCitadel_Storm", "start": 0, "end": 150, "focal_length_mm": 24.0, "aperture": 2.8,
             "loc": [-1900.0, -1050.0, 620.0], "rot": [-10.0, 30.0, 0.0], "note": "Golden storm shafts on floating citadel."},
            {"name": "Sera_FinalDropoff", "start": 150, "end": 270, "focal_length_mm": 35.0, "aperture": 2.0,
             "loc": [-440.0, -190.0, 185.0], "rot": [-4.0, 14.0, 0.0], "note": "L10_INTRO_SERA."},
            {"name": "Assault_PlayBlend", "start": 270, "end": 360, "focal_length_mm": 50.0, "aperture": 1.8,
             "loc": [-280.0, -80.0, 165.0], "rot": [-3.0, 6.0, 0.0], "note": f"{kaelen_note} {playblend_note}"},
        ], "LS_L10_Intro"),
        "LS_L10_Outro": (30, 0, 420, [
            {"name": "Malakor_Clash_Echo", "start": 0, "end": 150, "focal_length_mm": 85.0, "aperture": 1.8,
             "loc": [2400.0, -140.0, 175.0], "rot": [-3.0, 165.0, 0.0], "note": "L10_BOSS_MALAKOR / L10_BOSS_KAELEN."},
            {"name": "JediKnight_Horizon", "start": 150, "end": 290, "focal_length_mm": 50.0, "aperture": 1.8,
             "loc": [2580.0, -180.0, 178.0], "rot": [-2.0, 152.0, 0.0], "note": f"{kaelen_note} L10_OUTRO_SERA / L10_OUTRO_KAELEN."},
            {"name": "Final_Starfield_Pullback", "start": 290, "end": 420, "focal_length_mm": 24.0, "aperture": 2.8,
             "loc": [3600.0, -1400.0, 780.0], "rot": [14.0, 128.0, 0.0], "note": "Campaign ending wide shot."},
        ], "LS_L10_Outro"),
    }


def main():
    unreal.log("=== Sequencer L02-L10 & Bounty Hunter Reveals Builder ===")
    dialogue_index = load_dialogue_index()
    specs = build_sequence_specs()

    for seq_name, (fps, start_f, end_f, shots, trigger) in specs.items():
        cues = dialogue_index.get(trigger, [])
        create_sequence(seq_name, fps, start_f, end_f, shots, cues)

    os.makedirs(os.path.dirname(REPORT_PATH), exist_ok=True)
    with open(REPORT_PATH, "w", encoding="utf-8") as f:
        json.dump(report, f, indent=2)

    unreal.log(
        f"Sequencer L02-L10 done: {len(report['created_sequences'])} created, "
        f"{len(report['updated_sequences'])} updated, "
        f"{len(report['errors'])} errors. Report: {REPORT_PATH}"
    )


if __name__ == "__main__":
    main()
