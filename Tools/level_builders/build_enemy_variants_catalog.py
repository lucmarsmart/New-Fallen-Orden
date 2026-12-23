"""
build_enemy_variants_catalog.py — Modular Enemy Variants & Bounty Hunter Assembly Script
Generates Data/Enemy_Modular_Variants.json for all 48 archetypes (5 existing + 40 new + 3 Bounty Hunters)
using verified Paragon / ImportedAssets / Manny / Quinn base meshes + Material Instances (0 extra Tripo credits).
Can be run standalone in Python 3 OR inside UE 5.9 Python.
"""

import json
import os
from typing import Dict, List


CATALOG_JSON = r"C:\Proyectos\El juego definitivo\Data\Enemies_Catalog.json"
OUTPUT_VARIANTS_JSON = r"C:\Proyectos\El juego definitivo\Data\Enemy_Modular_Variants.json"

# Verified base skeletal meshes available in Content/
BASE_BODY_BY_ARCHETYPE: Dict[str, str] = {
    "RangedCover": "/Game/ImportedAssets/Enemies/Mercenaries/Soldier/SkeletalMeshes/vanguard_Mesh",
    "MeleeFlanker": "/Game/ImportedAssets/Enemies/Imperial/scout_trooper/SkeletalMeshes/SK_ScoutTrooper",
    "Sniper": "/Game/ParagonGideon/Characters/Heroes/Gideon/Meshes/Gideon",
    "RiotShield": "/Game/ParagonRampage/Characters/Heroes/Rampage/Meshes/Rampage",
    "ElectroStaff": "/Game/ImportedAssets/Enemies/Imperial/purge_trooper/SkeletalMeshes/SK_PurgeTrooper",
    "Jetpack": "/Game/ParagonCountess/Characters/Heroes/Countess/Meshes/SM_Countess",
    "ProbeDroid": "/Game/ParagonMinions/Characters/Minions/Down_Minions/Meshes/Minion_Lane_Ranged_Dawn",
    "AssassinDroid": "/Game/ParagonKwang/Characters/Heroes/Kwang/Meshes/Kwang_GDC",
    "HeavyDroid": "/Game/ParagonMinions/Characters/Minions/Down_Minions/Meshes/Minion_Lane_Melee_Dawn",
    "BountyHunter": "/Game/ParagonGideon/Characters/Heroes/Gideon/Skins/Inquisitor/Meshes/Gideon_Inquisitor",
    "WildBeast": "/Game/ParagonGrux/Characters/Heroes/Grux/Meshes/Grux",
    "ArmoredBeast": "/Game/ParagonGrux/Characters/Heroes/Grux/Skins/Tier_1_5/Chestplate/Meshes/GruxChestplate",
    "DarkAcolyte": "/Game/ParagonCountess/Characters/Heroes/Countess/Skins/Tier2/Shogun/Meshes/SM_Countess_Shogun",
    "Inquisitor": "/Game/ImportedAssets/Enemies/Bosses/inquisitor_boss/SkeletalMeshes/SK_Inquisitor_NinthSister",
    "MultiPhaseBoss": "/Game/ParagonRampage/Characters/Heroes/Rampage/Skins/Tier2/Elemental/Meshes/Rampage_Elemental",
}

BOUNTY_HUNTER_OVERRIDES: Dict[str, Dict] = {
    "ENM_MB_01": {
        "level_number": 3,
        "level_id": "L03_Felucia",
        "base_mesh": "/Game/ParagonCountess/Characters/Heroes/Countess/Skins/Tier1/Count_RedRevo/Meshes/SM_Countess_RedRevo",
        "spawn_marker_tag": "BossSpawn_MB_01_Felucia",
    },
    "ENM_MB_02": {
        "level_number": 6,
        "level_id": "L06_Ilum",
        "base_mesh": "/Game/ParagonGideon/Characters/Heroes/Gideon/Skins/Undertow/Meshes/Gideon_Undertow",
        "spawn_marker_tag": "BossSpawn_MB_02_Ilum",
    },
    "ENM_MB_03": {
        "level_number": 9,
        "level_id": "L09_Moraband",
        "base_mesh": "/Game/ParagonRampage/Characters/Heroes/Rampage/Meshes/Rampage",
        "spawn_marker_tag": "BossSpawn_MB_03_Moraband",
    },
}


def build_variants_manifest() -> Dict:
    with open(CATALOG_JSON, "r", encoding="utf-8") as f:
        catalog = json.load(f)

    enemies = catalog.get("enemies", [])
    variants: List[Dict] = []

    for entry in enemies:
        eid = entry["id"]
        archetype = entry.get("archetype", "RangedCover")
        base_mesh = BASE_BODY_BY_ARCHETYPE.get(
            archetype,
            "/Game/DeadBodies_Poses_nikoff/Demo/Mannequins/Meshes/SKM_Manny_Simple",
        )
        if eid in BOUNTY_HUNTER_OVERRIDES:
            base_mesh = BOUNTY_HUNTER_OVERRIDES[eid]["base_mesh"]

        variant = {
            "id": eid,
            "name": entry.get("name", eid),
            "archetype": archetype,
            "tier": entry.get("tier", "Trooper"),
            "faction": entry.get("faction", "Empire"),
            "verified_base_skeletal_mesh": base_mesh,
            "material_instance": entry.get("material_instance", ""),
            "modular_attachments": entry.get("modular_attachments", {}),
            "levels": entry.get("levels", []),
            "tripo_credits_spent": 0,
        }
        if eid in BOUNTY_HUNTER_OVERRIDES:
            variant["bounty_hunter_encounter"] = BOUNTY_HUNTER_OVERRIDES[eid]
        variants.append(variant)

    output = {
        "schema_version": "1.0.0",
        "total_variants": len(variants),
        "tripo_credits_spent": 0,
        "bounty_hunter_levels": [3, 6, 9],
        "variants": variants,
    }

    os.makedirs(os.path.dirname(OUTPUT_VARIANTS_JSON), exist_ok=True)
    with open(OUTPUT_VARIANTS_JSON, "w", encoding="utf-8") as f:
        json.dump(output, f, indent=2, ensure_ascii=False)

    print(f"[EnemyVariants] Generated {len(variants)} modular variants -> {OUTPUT_VARIANTS_JSON}")
    return output


if __name__ == "__main__":
    build_variants_manifest()
