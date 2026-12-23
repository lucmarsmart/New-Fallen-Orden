"""build_l04_lothal.py — Chapter 4: Lothal (Imperial Foundry + 2.4km Valkyrie-7 Speeder Highway)."""
import os, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import chapter_builder_core as core

SPEC = {
    "chapter_id": "L04_Lothal",
    "map_path": "/Game/Maps/L04_Lothal_ImperialFoundry",
    "spawn_tag": "Spawn_L04_SteppeOverlook",
    "mount_id": "Mount_Speeder_Valkyrie7",
    "speeder_highway_cm": 240000.0,
    "floor_material": "/Game/Fab/Megascans/Surfaces/Rusty_Metal_Sheet_tj4kedvcw/High/tj4kedvcw_tier_1/Materials/MI_tj4kedvcw",
    "cliff_material": "/Game/Fab/Megascans/Surfaces/Dirt_Ground_xdhhefr/High/xdhhefr_tier_1/Materials/MI_xdhhefr",
    "sun_rotation": (-20.0, -145.0, 0.0),
    "sun_color": (1.0, 0.72, 0.45),
    "sun_intensity": 4.2,
    "fog_density": 0.015,
    "fog_color": (0.38, 0.28, 0.2),
    "accent_light_color": (1.0, 0.45, 0.15),
    "arena_enemies": [["ENM_EX_04", "ENM_EX_02"], ["ENM_NEW_18", "ENM_NEW_19"]],
    "boss_tag": "ATST_Ironclad9",
}

if __name__ == "__main__":
    core.build_chapter_from_spec(SPEC)
