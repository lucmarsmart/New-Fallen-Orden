"""
UE 5.9 Sequencer Automation: L01_Bracca_Scrapyard Intro & Outro Level Sequences
================================================================================
Creates:
- /Game/Cinematics/LS_L01_Intro  (30fps, 450 frames = 15s, 35mm -> 50mm Kaelen hero -> 85mm Drax tension -> PlayBlend)
- /Game/Cinematics/LS_L01_Outro  (30fps, 360 frames = 12s, 50mm Kaelen & K4-L -> 35mm Aegis-9 boarding -> 24mm ascent)

Zero pre-rendered video policy: 100% real-time Level Sequencer + CineCameraActor.

Run headless:
  UnrealEditor-Cmd.exe "C:/Proyectos/El juego definitivo/StarWarsUE59.uproject" ^
    -run=pythonscript -script="C:/Proyectos/El juego definitivo/Tools/lookdev/build_sequencer_l01.py" ^
    -unattended -nop4 -nosplash -NullRHI
"""

import json
import os
import unreal

PROJECT_ROOT = os.path.abspath(os.path.join(os.path.dirname(__file__), "..", ".."))
REPORT_PATH = os.path.join(PROJECT_ROOT, "Saved", "Logs", "lookdev_sequencer_l01_report.json")

ASSET_TOOLS = unreal.AssetToolsHelpers.get_asset_tools()
EAL = unreal.EditorAssetLibrary
CINEMATICS_DIR = "/Game/Cinematics"

report = {
    "script": "build_sequencer_l01.py",
    "created_sequences": [],
    "shots": {},
    "warnings": [],
    "errors": [],
}


def ensure_dir(path):
    if not EAL.does_directory_exist(path):
        EAL.make_directory(path)


def create_sequence(seq_name, fps, start_frame, end_frame, shots_spec):
    ensure_dir(CINEMATICS_DIR)
    full_path = f"{CINEMATICS_DIR}/{seq_name}"
    if EAL.does_asset_exist(full_path):
        seq = EAL.load_asset(full_path)
    else:
        factory = unreal.LevelSequenceFactoryNew()
        seq = ASSET_TOOLS.create_asset(seq_name, CINEMATICS_DIR, unreal.LevelSequence, factory)
    if seq is None:
        report["errors"].append(f"Failed to create sequence {full_path}")
        return None

    try:
        seq.set_display_rate(unreal.FrameRate(fps, 1))
        seq.set_playback_start(start_frame)
        seq.set_playback_end(end_frame)
    except Exception as exc:
        report["warnings"].append(f"Frame rate/range warning on {seq_name}: {exc}")

    # Create CineCameraActor binding + Camera Cut track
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
                report["warnings"].append(f"Camera binding id warning: {exc}")

        # Add transform keyframes for smooth cinematic move + PlayBlend exit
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

    report["created_sequences"].append(full_path)
    report["shots"][seq_name] = shots_spec
    return seq


def main():
    unreal.log("=== L01_Bracca_Scrapyard Sequencer Builder ===")

    intro_shots = [
        {
            "name": "Shot01_Establish_ScrapyardRain",
            "start": 0,
            "end": 150,
            "focal_length_mm": 35.0,
            "aperture": 2.8,
            "loc": [-1400.0, -900.0, 420.0],
            "rot": [-10.0, 28.0, 0.0],
            "note": "Establishing Venator scrapyard under acid rain, amber guide beacons.",
        },
        {
            "name": "Shot02_Kaelen_HeroCloseUp",
            "start": 150,
            "end": 300,
            "focal_length_mm": 50.0,
            "aperture": 1.6,
            "loc": [-320.0, -140.0, 165.0],
            "rot": [-4.0, 18.0, 0.0],
            "note": "Clean-shaven Kaelen, deep cerulean eyes (IOR 1.376), Cal Kestis Fallen Order determined expression.",
        },
        {
            "name": "Shot03_ImperialTension_PlayBlend",
            "start": 300,
            "end": 450,
            "focal_length_mm": 85.0,
            "aperture": 2.0,
            "loc": [-420.0, 40.0, 185.0],
            "rot": [-8.0, -4.0, 0.0],
            "note": "Imperial spotlight tension -> cubic PlayBlend back to player SpringArm camera (0.65s).",
        },
    ]

    outro_shots = [
        {
            "name": "Shot01_Kaelen_And_K4L_Resolve",
            "start": 0,
            "end": 120,
            "focal_length_mm": 50.0,
            "aperture": 1.8,
            "loc": [2100.0, -180.0, 175.0],
            "rot": [-3.0, 165.0, 0.0],
            "note": "Post-Drax boss victory, warm expression toward droid K4-L.",
        },
        {
            "name": "Shot02_Board_Aegis9",
            "start": 120,
            "end": 240,
            "focal_length_mm": 35.0,
            "aperture": 2.4,
            "loc": [2650.0, -480.0, 260.0],
            "rot": [-6.0, 145.0, 0.0],
            "note": "Kaelen boards the Aegis-9 shuttle ramp under acid rain.",
        },
        {
            "name": "Shot03_OrbitalAscent",
            "start": 240,
            "end": 360,
            "focal_length_mm": 24.0,
            "aperture": 2.8,
            "loc": [3400.0, -1200.0, 680.0],
            "rot": [12.0, 130.0, 0.0],
            "note": "Wide establishing departure toward Bogano (L02).",
        },
    ]

    create_sequence("LS_L01_Intro", 30, 0, 450, intro_shots)
    create_sequence("LS_L01_Outro", 30, 0, 360, outro_shots)

    os.makedirs(os.path.dirname(REPORT_PATH), exist_ok=True)
    with open(REPORT_PATH, "w", encoding="utf-8") as f:
        json.dump(report, f, indent=2)

    unreal.log(
        f"Sequencer L01 done: {len(report['created_sequences'])} sequences, "
        f"{len(report['errors'])} errors. Report: {REPORT_PATH}"
    )


if __name__ == "__main__":
    main()
