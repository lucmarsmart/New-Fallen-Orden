"""build_l08_corellia.py — Chapter 8: Corellia (Orbital Drydock + Mount_Speeder_Valkyrie7)."""
import os, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import chapter_builder_core as core

SPEC = {
    "chapter_id": "L08_Corellia",
    "map_path": "/Game/Maps/L08_Corellia_OrbitalDrydock",
    "spawn_tag": "Spawn_L08_DrydockAirlock12",
    "mount_id": "Mount_Speeder_Valkyrie7",
    "speeder_highway_cm": 160000.0,
    "floor_material": "/Game/Fab/Megascans/Surfaces/Rusty_Metal_Sheet_tj4kedvcw/High/tj4kedvcw_tier_1/Materials/MI_tj4kedvcw",
    "cliff_material": "/Game/Fab/Megascans/Surfaces/Icelandic_Rock_Cliff_sjggaija/High/sjggaija_tier_1/Materials/MI_sjggaija",
    "sun_rotation": (-15.0, -120.0, 0.0),
    "sun_color": (0.75, 0.85, 1.0),
    "sun_intensity": 3.0,
    "fog_density": 0.016,
    "fog_color": (0.15, 0.22, 0.34),
    "accent_light_color": (1.0, 0.22, 0.18),
    "arena_enemies": [["ENM_EX_03", "ENM_NEW_31"], ["ENM_NEW_32", "ENM_NEW_33"]],
    "boss_tag": "Krall09_AssassinSquad",
}

if __name__ == "__main__":
    core.build_chapter_from_spec(SPEC)
