"""build_l02_bogano.py — Chapter 2: Bogano (Sunken Spire + Mount_Bio_Korrak)."""
import os, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import chapter_builder_core as core

SPEC = {
    "chapter_id": "L02_Bogano",
    "map_path": "/Game/Maps/L02_Bogano_SunkenSpire",
    "spawn_tag": "Spawn_L02_AegisLandingPad",
    "mount_id": "Mount_Bio_Korrak",
    "floor_material": "/Game/Fab/Megascans/Surfaces/Icelandic_Rock_Cliff_sjggaija/High/sjggaija_tier_1/Materials/MI_sjggaija",
    "cliff_material": "/Game/Fab/Megascans/Surfaces/Dirt_Ground_xdhhefr/High/xdhhefr_tier_1/Materials/MI_xdhhefr",
    "sun_rotation": (-24.0, -110.0, 0.0),
    "sun_color": (1.0, 0.86, 0.62),
    "sun_intensity": 4.8,
    "fog_density": 0.012,
    "fog_color": (0.32, 0.44, 0.56),
    "accent_light_color": (0.28, 0.82, 1.0),
    "arena_enemies": [["ENM_EX_01", "ENM_EX_02"], ["ENM_NEW_05", "ENM_NEW_08"]],
    "boss_tag": "GuardianConstruct_MKIV",
}

if __name__ == "__main__":
    core.build_chapter_from_spec(SPEC)
