"""build_l10_tython.py — Chapter 10: Tython (Kyber Citadel Finale + Korrak & Valkyrie-7)."""
import os, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import chapter_builder_core as core

SPEC = {
    "chapter_id": "L10_Tython",
    "map_path": "/Game/Maps/L10_Tython_KyberCitadel",
    "spawn_tag": "Spawn_L10_StormRidgeAssault",
    "mount_id": "Mount_Bio_Korrak",
    "speeder_highway_cm": 120000.0,
    "floor_material": "/Game/Fab/Megascans/Surfaces/Icelandic_Rock_Cliff_sjggaija/High/sjggaija_tier_1/Materials/MI_sjggaija",
    "cliff_material": "/Game/Fab/Megascans/Surfaces/Volcanic_Stone_Wall_tkjmdhzew/High/tkjmdhzew_tier_1/Materials/MI_tkjmdhzew",
    "sun_rotation": (-26.0, -135.0, 0.0),
    "sun_color": (0.88, 0.92, 1.0),
    "sun_intensity": 4.0,
    "fog_density": 0.020,
    "fog_color": (0.22, 0.30, 0.48),
    "accent_light_color": (0.30, 0.85, 1.0),
    "arena_enemies": [["ENM_NEW_39", "ENM_NEW_38"], ["ENM_NEW_40", "ENM_EX_03"]],
    "boss_tag": "LordMalakor_FinalBoss",
}

if __name__ == "__main__":
    core.build_chapter_from_spec(SPEC)
