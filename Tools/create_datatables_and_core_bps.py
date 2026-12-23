"""Create DataTables + core Blueprint/UMG scaffolds from the C++ module (UE 5.9 Python).
Run: UnrealEditor-Cmd StarWarsUE59.uproject -run=pythonscript -script=Tools/create_datatables_and_core_bps.py
Re-runnable (idempotent: existing assets are deleted/recreated for DataTables, skipped for Blueprints).
"""
import json, os, unreal

PROJ = r"C:\Proyectos\El juego definitivo"
EAL = unreal.EditorAssetLibrary
AT = unreal.AssetToolsHelpers.get_asset_tools()
CREATED, FAILED = [], []


def log(*a):
    unreal.log("DTBP: " + " ".join(str(x) for x in a))


def err(*a):
    unreal.log_error("DTBP: " + " ".join(str(x) for x in a))


# ----------------------------------------------------------------------------- DataTables
ARCH_FLAGS = {
    "RiotShield": dict(bHasFrontalShield=True, bCanUseCover=False),
    "MeleeFlanker": dict(bCanFlank=True, bCanUseCover=False),
    "AssassinDroid": dict(bCanFlank=True, bCanUseCover=False),
    "Jetpack": dict(bCanHoverJetpack=True),
    "MultiPhaseBoss": dict(bIsMultiPhaseBoss=True, bCanUseCover=False),
    "BountyHunter": dict(bIsMultiPhaseBoss=True),
    "WildBeast": dict(bCanFlank=True, bCanUseCover=False),
    "ArmoredBeast": dict(bCanUseCover=False),
    "DarkAcolyte": dict(bCanUseCover=False),
    "Inquisitor": dict(bCanUseCover=False),
    "HeavyDroid": dict(bCanUseCover=False),
    "ElectroStaff": dict(bCanUseCover=False),
}
TIER_XP = {"Trooper": 100, "Elite": 220, "MiniBoss": 600, "Boss": 1200}


def enemy_rows():
    d = json.load(open(os.path.join(PROJ, "Data", "Enemies_Catalog.json"), encoding="utf-8"))
    rows = []
    for e in d["enemies"]:
        st = e.get("stats", {})
        arch = e["archetype"]
        walk = float(st.get("move_speed_cms", 320))
        rng = float(st.get("attack_range_cm", 900))
        melee = arch in ("MeleeFlanker", "AssassinDroid", "RiotShield", "ElectroStaff", "WildBeast",
                         "ArmoredBeast", "DarkAcolyte", "Inquisitor", "HeavyDroid", "MultiPhaseBoss")
        row = {
            "Name": e["id"],
            "Archetype": arch,
            "DisplayName": e["name"],
            "MaxHealth": max(10.0, float(st.get("max_hp", 120))),
            "MaxPosture": float(st.get("max_posture", 80)),
            "PostureRegenPerSecond": 14.0,
            "WalkSpeed": max(100.0, walk * 0.65),
            "SprintSpeed": max(100.0, walk),
            "PreferredCombatRangeCm": max(50.0, rng if not melee else min(rng, 400.0)),
            "MeleeAttackRangeCm": max(50.0, min(rng, 260.0)) if melee else 210.0,
            "AttackHealthDamage": max(1.0, float(st.get("damage_base", 22))),
            "AttackPostureDamage": max(1.0, float(st.get("damage_base", 22)) * 1.2),
            "bHasFrontalShield": False, "bCanUseCover": True, "bCanFlank": False,
            "bCanHoverJetpack": False, "bIsMultiPhaseBoss": int(st.get("boss_phases", 1)) > 1,
            "SkillXPReward": float(TIER_XP.get(e.get("tier", "Trooper"), 150)),
        }
        row.update(ARCH_FLAGS.get(arch, {}))
        if int(st.get("boss_phases", 1)) > 1:
            row["bIsMultiPhaseBoss"] = True
        rows.append(row)
    return rows


def make_datatable(path, struct, rows):
    pkg, name = path.rsplit("/", 1)
    if EAL.does_asset_exist(path):
        EAL.delete_asset(path)
    f = unreal.DataTableFactory()
    f.set_editor_property("struct", struct)
    dt = AT.create_asset(name, pkg, unreal.DataTable, f)
    if not dt:
        err("cannot create", path)
        FAILED.append(path)
        return None
    res = unreal.DataTableFunctionLibrary.fill_data_table_from_json_string(dt, json.dumps(rows))
    names = [str(n) for n in unreal.DataTableFunctionLibrary.get_data_table_row_names(dt)]
    log(path, "rows imported:", len(names), "ok:", res)
    if not res or len(names) == 0:
        err("fill_data_table_from_json_string failed for", path)
        FAILED.append(path)
        return None
    EAL.save_loaded_asset(dt)
    CREATED.append(path)
    return dt


def build_enemy_dt():
    struct = unreal.load_object(None, "/Script/StarWarsUE59.EnemyArchetypeConfig")
    rows = enemy_rows()
    make_datatable("/Game/Data/DT_Enemies_Catalog", struct, rows)
    ids = [r["Name"] for r in rows]
    log("enemy ids:", len(ids), "mini-bosses:", [i for i in ids if i.startswith("ENM_MB")])


def build_levels_dt():
    """FChapterLevelData is not an FTableRowBase, so no native row struct exists.
    Create a UserDefinedStruct-free fallback: a DataTable over the engine-agnostic JSON is not possible,
    so we expose the chapter table as DT via a generated Blueprint struct when the API allows."""
    d = json.load(open(os.path.join(PROJ, "Data", "Levels_1_To_10.json"), encoding="utf-8"))
    lv = d["Levels"]
    path = "/Game/Data/DT_Levels_1_To_10"
    try:
        su = getattr(unreal, "StructureEditorUtils", None)
        sf = unreal.StructureFactory() if hasattr(unreal, "StructureFactory") else None
        if su is None or sf is None or not hasattr(su, "add_variable"):
            raise RuntimeError("UserDefinedStruct editing not exposed to Python in this build")
        st = AT.create_asset("F_LevelRow", "/Game/Data", unreal.UserDefinedStruct, sf)
        raise RuntimeError("variable authoring path not implemented")
    except Exception as ex:
        err("DT_Levels_1_To_10 not created as native DataTable:", ex)
        FAILED.append(path + " (needs FTableRowBase C++ row struct; see report)")


# ----------------------------------------------------------------------------- Blueprints
def make_bp(path, parent_cls, widget=False):
    pkg, name = path.rsplit("/", 1)
    if EAL.does_asset_exist(path):
        log("exists", path)
        CREATED.append(path + " (existing)")
        return
    if parent_cls is None:
        err("missing parent for", path)
        FAILED.append(path)
        return
    if widget:
        f = unreal.WidgetBlueprintFactory()
        f.set_editor_property("parent_class", parent_cls)
        asset = AT.create_asset(name, pkg, unreal.WidgetBlueprint, f)
    else:
        f = unreal.BlueprintFactory()
        f.set_editor_property("parent_class", parent_cls)
        asset = AT.create_asset(name, pkg, unreal.Blueprint, f)
    if asset:
        EAL.save_loaded_asset(asset)
        CREATED.append(path)
        cname = getattr(parent_cls, "__name__", None) or parent_cls.get_name()
        log("created", path, "parent", cname)
    else:
        err("failed", path)
        FAILED.append(path)


def cls(n):
    c = unreal.load_class(None, "/Script/StarWarsUE59." + n)
    if c is None:
        err("class not found", n)
    return c


def build_blueprints():
    B = "/Game/Blueprints"
    make_bp(B + "/Core/BP_StarWarsGameInstance", cls("StarWarsGameInstance"))
    make_bp(B + "/Core/BP_StarWarsGameMode", unreal.GameModeBase)
    make_bp(B + "/Core/BP_StarWarsPlayerController", unreal.PlayerController)
    make_bp(B + "/Core/BP_KaelenVarrCharacter", unreal.Character)
    make_bp(B + "/AI/BP_StarWarsAIController", cls("StarWarsAIController"))
    make_bp(B + "/AI/BP_EnemyBase", cls("StarWarsEnemyBase"))
    make_bp(B + "/AI/BP_BountyHunterBase", cls("StarWarsEnemyBase"))
    make_bp(B + "/Mounts/BP_MountPawn_Base", cls("StarWarsMountPawn"))
    for m in ("Korrak", "Vexar", "Valkyrie7", "Boreal", "Siltback"):
        make_bp(B + "/Mounts/BP_Mount_" + m, cls("StarWarsMountPawn"))
    make_bp(B + "/Animation/ABP_Jedi_Base", cls("JediAnimInstance"))
    make_bp(B + "/Components/BP_LightsaberCombatComponent", cls("LightsaberCombatComponent"))
    make_bp(B + "/Components/BP_ForcePowersComponent", cls("ForcePowersComponent"))
    make_bp(B + "/Components/BP_SkillTreeComponent", cls("SkillTreeComponent"))
    make_bp(B + "/Components/BP_MountRiderComponent", cls("MountRiderComponent"))
    make_bp(B + "/Components/BP_LightsaberVFXComponent", cls("LightsaberVFXComponent"))
    make_bp(B + "/Components/BP_DynamicMusicAndSaberAudio", cls("DynamicMusicAndSaberAudioComponent"))
    U = "/Game/UI"
    make_bp(U + "/WBP_MainMenu", cls("MainMenuWidget"), True)
    make_bp(U + "/WBP_ChapterSelector", cls("ChapterSelectorWidget"), True)
    make_bp(U + "/WBP_ChapterCard", cls("ChapterCardWidget"), True)
    make_bp(U + "/WBP_MinimalHUD", cls("MinimalHUDWidget"), True)
    make_bp(U + "/WBP_DiegeticTutorial", cls("DiegeticTutorialWidget"), True)


for fn in (build_enemy_dt, build_levels_dt, build_blueprints):
    try:
        fn()
    except Exception as ex:
        err(fn.__name__, "exception:", ex)
        FAILED.append(fn.__name__)

log("CREATED_COUNT", len(CREATED))
for c in CREATED:
    log("CREATED", c)
for f in FAILED:
    log("FAILED", f)
log("DONE")
