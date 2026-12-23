"""build_l06_ilum.py — Chapter 6: Ilum (Shattered Glacier + Mount_Bio_Boreal + ENM_MB_02 Vex Kryo-Sniper)."""
import os, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import chapter_builder_core as core

SPEC = {
    "chapter_id": "L06_Ilum",
    "map_path": "/Game/Maps/L06_Ilum_ShatteredGlacier",
    "spawn_tag": "Spawn_L06_GlacierCamp",
    "mount_id": "Mount_Bio_Boreal",
    "floor_material": "/Game/Fab/Megascans/Surfaces/Fresh_Snow_ugkieimdy/High/ugkieimdy_tier_1/Materials/MI_ugkieimdy",
    "cliff_material": "/Game/Fab/Megascans/Surfaces/Ice_Wall_uebjabcr/High/uebjabcr_tier_1/Materials/MI_uebjabcr",
    "sun_rotation": (-18.0, -50.0, 0.0),
    "sun_color": (0.72, 0.88, 1.0),
    "sun_intensity": 3.8,
    "fog_density": 0.025,
    "fog_color": (0.48, 0.65, 0.85),
    "accent_light_color": (0.35, 0.85, 1.0),
    "arena_enemies": [["ENM_EX_02", "ENM_NEW_24"], ["ENM_NEW_25", "ENM_NEW_26"]],
    "bounty_hunter": {"id": "ENM_MB_02", "tag": "BossSpawn_MB_02_Ilum"},
    "boss_tag": "WampaAlpha_KryoFang",
}

if __name__ == "__main__":
    core.build_chapter_from_spec(SPEC)
