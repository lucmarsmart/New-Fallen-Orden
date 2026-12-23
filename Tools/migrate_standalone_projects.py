"""Migrate standalone UE projects into /Game/Migrated/<Tag>/ preserving references.

Strategy: raw-copy selected Content subfolders at their ORIGINAL /Game path (so package
references resolve), scan registry, then rename_directory -> /Game/Migrated/<Tag>/<Sub>
(editor rewrites referencers + leaves redirectors), then fix up redirectors.
Run: UnrealEditor-Cmd StarWarsUE59.uproject -run=pythonscript -script=Tools/migrate_standalone_projects.py
Optional env: MIGRATE_ONLY=ScifiHallway,GASP,DarkRuins
"""
import os, shutil, unreal

PROJ = r"C:\Proyectos\El juego definitivo"
DST_CONTENT = os.path.join(PROJ, "Content")
SRC_ROOT = r"C:\Users\lucma\Documents\Unreal Projects"
EAL = unreal.EditorAssetLibrary
AR = unreal.AssetRegistryHelpers.get_asset_registry()

# tag -> (source project, [subfolders to copy], [subfolders kept at /Game root (not renamed)])
JOBS = {
    "ScifiHallway": ("ScifiHallway", ["Blueprints", "Maps", "Materials", "Particles", "Props", "Textures"], []),
    "GASP": ("GameAnimationSample",
             ["Audio", "Blueprints", "Input", "Widgets", "Misc", "Characters/UE5_Mannequins"], []),
    "DarkRuins": ("DarkRuinsMegascansSample",
                  ["MS/Surfaces", "MS/Decals", "MSPresets", "CustomAssets", "Materials", "Textures",
                   "Effects", "Geometry", "Smart"], ["MS", "MSPresets"]),
}
SKIP_EXT = {".umap"} if False else set()


def log(*a):
    unreal.log("MIGRATE: " + " ".join(str(x) for x in a))


def copy_tree(src, dst):
    n = 0
    for r, _, fs in os.walk(src):
        rel = os.path.relpath(r, src)
        for f in fs:
            if not f.lower().endswith((".uasset", ".umap", ".uexp", ".ubulk", ".uptnl")):
                continue
            od = os.path.join(dst, rel)
            os.makedirs(od, exist_ok=True)
            t = os.path.join(od, f)
            if not os.path.exists(t):
                shutil.copy2(os.path.join(r, f), t)
                n += 1
    return n


def fix_redirectors(root):
    at = unreal.AssetToolsHelpers.get_asset_tools()
    flt = unreal.ARFilter(package_paths=[root], recursive_paths=True,
                          class_names=["ObjectRedirector"])
    reds = AR.get_assets(flt)
    log("redirectors under", root, len(reds))
    objs = [a.get_asset() for a in reds]
    objs = [o for o in objs if o]
    names = [d for d in dir(at) if "redirect" in d.lower() or "fix" in d.lower()]
    log("fixup api candidates", names)
    if objs and names:
        getattr(at, names[0])(objs)
        log("fixup called", names[0], len(objs))


def run_job(tag):
    proj, subs, keep = JOBS[tag]
    src_content = os.path.join(SRC_ROOT, proj, "Content")
    copied = 0
    for s in subs:
        p = os.path.join(src_content, *s.split("/"))
        if os.path.isdir(p):
            copied += copy_tree(p, os.path.join(DST_CONTENT, *s.split("/")))
        else:
            log("missing source", p)
    log(tag, "files copied", copied)
    AR.scan_paths_synchronous(["/Game/" + s for s in subs], True)
    for s in subs:
        top_keep = any(s == k or s.startswith(k + "/") for k in keep)
        if top_keep:
            continue
        old = "/Game/" + s
        new = "/Game/Migrated/%s/%s" % (tag, s)
        if not EAL.does_directory_exist(old):
            continue
        ok = EAL.rename_directory(old, new)
        log("rename", old, "->", new, ok)
    for s in subs:
        old = "/Game/" + s
        if EAL.does_directory_exist(old):
            fix_redirectors(old)
    EAL.save_directory("/Game/Migrated/%s" % tag, only_if_is_dirty=True, recursive=True)
    for s in subs:
        old = "/Game/" + s
        if EAL.does_directory_exist(old) and not any(s == k or s.startswith(k + "/") for k in keep):
            if not EAL.does_directory_have_assets(old, True):
                EAL.delete_directory(old)
    for k in keep:
        if EAL.does_directory_exist("/Game/" + k):
            EAL.save_directory("/Game/" + k, only_if_is_dirty=True, recursive=True)


only = [x for x in os.environ.get("MIGRATE_ONLY", ",".join(JOBS)).split(",") if x]
for t in only:
    try:
        run_job(t)
    except Exception as e:
        unreal.log_error("MIGRATE: job %s failed: %s" % (t, e))
log("DONE", only)
