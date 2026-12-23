"""build_l05_tatooine.py — Chapter 5: Tatooine (Dune Sea Chase + 3.1km Valkyrie-7 Speeder Highway)."""
import os, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import chapter_builder_core as core

SPEC = {
    "chapter_id": "L05_Tatooine",
    "map_path": "/Game/Maps/L05_Tatooine_DuneSeaChase",
    "spawn_tag": "Spawn_L05_BeggarsCanyonRidge",
    "mount_id": "Mount_Speeder_Valkyrie7",
    "speeder_highway_cm": 310000.0,
    "floor_material": "/Game/Fab/Megascans/Surfaces/Dirt_Ground_xdhhefr/High/xdhhefr_tier_1/Materials/MI_xdhhefr",
    "cliff_material": "/Game/Fab/Megascans/Surfaces/Volcanic_Stone_Wall_tkjmdhzew/High/tkjmdhzew_tier_1/Materials/MI_tkjmdhzew",
    "sun_rotation": (-42.0, -90.0, 0.0),
    "sun_color": (1.0, 0.85, 0.58),
    "sun_intensity": 6.0,
    "fog_density": 0.010,
    "fog_color": (0.55, 0.42, 0.25),
    "accent_light_color": (1.0, 0.65, 0.22),
    "arena_enemies": [["ENM_EX_01", "ENM_EX_03"], ["ENM_NEW_20", "ENM_NEW_22"]],
    "boss_tag": "TenthSister_VeyraKorr",
}

if __name__ == "__main__":
    core.build_chapter_from_spec(SPEC)
