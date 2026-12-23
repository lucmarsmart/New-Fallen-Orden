"""build_l09_moraband.py — Chapter 9: Moraband (Sith Catacombs + ENM_MB_03 Brakka Ironhide)."""
import os, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import chapter_builder_core as core

SPEC = {
    "chapter_id": "L09_Moraband",
    "map_path": "/Game/Maps/L09_Moraband_SithCatacombs",
    "spawn_tag": "Spawn_L09_ValleyThreshold",
    "mount_id": "",
    "floor_material": "/Game/Fab/Megascans/Surfaces/Volcanic_Stone_Wall_tkjmdhzew/High/tkjmdhzew_tier_1/Materials/MI_tkjmdhzew",
    "cliff_material": "/Game/Fab/Megascans/Surfaces/Dirt_Ground_xdhhefr/High/xdhhefr_tier_1/Materials/MI_xdhhefr",
    "sun_rotation": (-30.0, -85.0, 0.0),
    "sun_color": (1.0, 0.42, 0.28),
    "sun_intensity": 2.4,
    "fog_density": 0.028,
    "fog_color": (0.32, 0.10, 0.08),
    "accent_light_color": (1.0, 0.12, 0.12),
    "arena_enemies": [["ENM_EX_01", "ENM_EX_03"], ["ENM_NEW_38", "ENM_EX_03"]],
    "bounty_hunter": {"id": "ENM_MB_03", "tag": "BossSpawn_MB_03_Moraband"},
    "boss_tag": "Specter_DarthVelor",
}

if __name__ == "__main__":
    core.build_chapter_from_spec(SPEC)
