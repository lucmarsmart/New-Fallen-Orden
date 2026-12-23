"""build_l07_dathomir.py — Chapter 7: Dathomir (Blood Canyon + Mount_Bio_Siltback)."""
import os, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import chapter_builder_core as core

SPEC = {
    "chapter_id": "L07_Dathomir",
    "map_path": "/Game/Maps/L07_Dathomir_BloodCanyon",
    "spawn_tag": "Spawn_L07_MistMarshLanding",
    "mount_id": "Mount_Bio_Siltback",
    "floor_material": "/Game/Fab/Megascans/Surfaces/Volcanic_Stone_Wall_tkjmdhzew/High/tkjmdhzew_tier_1/Materials/MI_tkjmdhzew",
    "cliff_material": "/Game/Fab/Megascans/Surfaces/Icelandic_Rock_Cliff_sjggaija/High/sjggaija_tier_1/Materials/MI_sjggaija",
    "sun_rotation": (-25.0, -30.0, 0.0),
    "sun_color": (1.0, 0.35, 0.25),
    "sun_intensity": 2.6,
    "fog_density": 0.030,
    "fog_color": (0.35, 0.08, 0.08),
    "accent_light_color": (1.0, 0.18, 0.15),
    "arena_enemies": [["ENM_EX_01", "ENM_EX_03"], ["ENM_NEW_28", "ENM_NEW_29"]],
    "boss_tag": "DarkAcolyte_Vaelis",
}

if __name__ == "__main__":
    core.build_chapter_from_spec(SPEC)
