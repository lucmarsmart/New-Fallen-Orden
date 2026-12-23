"""build_l03_felucia.py — Chapter 3: Felucia (Biolume Canopy + Mount_Bio_Vexar + ENM_MB_01 Zaruk Spore-Hunter)."""
import os, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import chapter_builder_core as core

SPEC = {
    "chapter_id": "L03_Felucia",
    "map_path": "/Game/Maps/L03_Felucia_BiolumeCanopy",
    "spawn_tag": "Spawn_L03_CanopyOutpost",
    "mount_id": "Mount_Bio_Vexar",
    "floor_material": "/Game/Fab/Megascans/Surfaces/Dirt_Ground_xdhhefr/High/xdhhefr_tier_1/Materials/MI_xdhhefr",
    "cliff_material": "/Game/Fab/Megascans/Surfaces/Icelandic_Rock_Cliff_sjggaija/High/sjggaija_tier_1/Materials/MI_sjggaija",
    "sun_rotation": (-35.0, -75.0, 0.0),
    "sun_color": (0.85, 0.72, 1.0),
    "sun_intensity": 3.2,
    "fog_density": 0.022,
    "fog_color": (0.28, 0.16, 0.42),
    "accent_light_color": (0.55, 0.25, 1.0),
    "arena_enemies": [["ENM_EX_04", "ENM_NEW_11"], ["ENM_NEW_12", "ENM_EX_01"]],
    "bounty_hunter": {"id": "ENM_MB_01", "tag": "BossSpawn_MB_01_Felucia"},
    "boss_tag": "ApexRancor_MawSpore",
}

if __name__ == "__main__":
    core.build_chapter_from_spec(SPEC)
