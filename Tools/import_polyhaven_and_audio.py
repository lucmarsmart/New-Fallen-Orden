"""Import PolyHaven 4K PBR textures + curated Sonniss GDC2026 SFX into the UE 5.9 project.
Run inside UE:  UnrealEditor-Cmd StarWarsUE59.uproject -run=pythonscript -script=Tools/import_polyhaven_and_audio.py
Dry-run selection preview (plain python):  python Tools/import_polyhaven_and_audio.py --preview
"""
import os, re, sys

PH_SRC = r"C:\Proyectos\El juego definitivo\ExternalAssets\PolyHaven_4K"
SFX_SRC = r"C:\Proyectos\Audio_SFX\Sonniss_GDC2026"
PH_DST = "/Game/ExternalTextures/PolyHaven4K"
SFX_DST = "/Game/Audio/SFX"
MAX_MB = 45.0
PER_CAT = 8

# category -> (regex on "folder/filename", max files)
CATS = {
    "Ambience_Wind_Rain": r"\b(rain|wind|storm|hurricane|thunder|gust)",
    "Metal_Impacts": r"(metal|steel|anvil|clang|iron|scrape|screech)",
    "Stone_Impacts": r"(stone|rock|rubble|debris|concrete|boulder|crumbl|gravel)",
    "SciFi_Energy": r"(energy|laser|plasma|electric|electro|hum\b|power ?(up|down)|synth|sci-?fi|drone|glitch|spark|zap|beam|force|magic|ethereal)",
    "Whooshes": r"(whoosh|swish|swoosh|swing|pass ?by|riser|sweep|air designed|jet)",
    "Explosions": r"(explos|blast|detonat|boom|impact|bomb|demolition|destruct|collapse)",
    "Industrial_Ambience": r"(industrial|factory|machin|crane|ship|engine|mechanic|alarm|siren)",
    "Creatures": r"(creature|beast|monster|roar|growl|insectoid|humanoid creature)",
}


def pick_sfx():
    chosen = {}
    allf = []
    for r, _, fs in os.walk(SFX_SRC):
        for f in fs:
            if f.lower().endswith(".wav"):
                p = os.path.join(r, f)
                allf.append(p)
    used = set()
    for cat, rx in CATS.items():
        rg = re.compile(rx, re.I)
        hits = []
        for p in allf:
            if p in used:
                continue
            try:
                mb = os.path.getsize(p) / 1048576.0
            except OSError:
                continue
            if mb > MAX_MB or mb < 0.02:
                continue
            key = os.path.basename(os.path.dirname(p)) + "/" + os.path.basename(p)
            if re.search(r"(anime|voice|vox|crowd|walla|music box|spanish|bar|restaurant|swimming|volleyball|firework|flip flop)", key, re.I) and cat != "Creatures":
                continue
            if rg.search(key):
                hits.append(p)
        # prefer diversity across packs
        seen_dirs, sel = set(), []
        for p in sorted(hits):
            d = os.path.dirname(p)
            if d not in seen_dirs:
                sel.append(p); seen_dirs.add(d)
            if len(sel) >= PER_CAT:
                break
        for p in sel:
            used.add(p)
        chosen[cat] = sel
    return chosen


def safe_name(p):
    n = os.path.splitext(os.path.basename(p))[0]
    n = re.sub(r"[^A-Za-z0-9]+", "_", n).strip("_")
    return ("SFX_" + n)[:60]


if "--preview" in sys.argv:
    for c, l in pick_sfx().items():
        print(c)
        for p in l:
            print("   ", safe_name(p), round(os.path.getsize(p) / 1048576.0, 1), "MB")
    sys.exit(0)

import unreal


def log(*a):
    unreal.log("IMPORT: " + " ".join(str(x) for x in a))


def make_task(src, dst_path, name):
    t = unreal.AssetImportTask()
    t.set_editor_property("filename", src)
    t.set_editor_property("destination_path", dst_path)
    t.set_editor_property("destination_name", name)
    t.set_editor_property("automated", True)
    t.set_editor_property("replace_existing", True)
    t.set_editor_property("save", True)
    return t


def import_textures():
    tasks, meta = [], []
    for r, _, fs in os.walk(PH_SRC):
        folder = os.path.basename(r)
        for f in fs:
            if not f.lower().endswith((".jpg", ".png", ".exr")):
                continue
            n = os.path.splitext(f)[0]
            n = re.sub(r"[^A-Za-z0-9]+", "_", n)
            tasks.append(make_task(os.path.join(r, f), "%s/%s" % (PH_DST, folder), "T_" + n))
            meta.append((folder, f))
    unreal.AssetToolsHelpers.get_asset_tools().import_asset_tasks(tasks)
    ok = 0
    for t, (folder, f) in zip(tasks, meta):
        paths = [str(p) for p in t.get_editor_property("imported_object_paths")]
        if not paths:
            unreal.log_error("IMPORT: FAILED texture " + f)
            continue
        ok += 1
        tex = unreal.load_asset(paths[0].split(".")[0])
        low = f.lower()
        if tex and isinstance(tex, unreal.Texture2D):
            if "nor_dx" in low or "normal" in low:
                tex.set_editor_property("compression_settings", unreal.TextureCompressionSettings.TC_NORMALMAP)
                tex.set_editor_property("srgb", False)
            elif any(k in low for k in ("rough", "ao_", "_ao", "displacement", "metal_")):
                tex.set_editor_property("compression_settings", unreal.TextureCompressionSettings.TC_MASKS)
                tex.set_editor_property("srgb", False)
            unreal.EditorAssetLibrary.save_loaded_asset(tex)
        log("texture", paths[0])
    log("textures imported %d/%d" % (ok, len(tasks)))


def import_sfx():
    tasks, meta = [], []
    for cat, files in pick_sfx().items():
        for p in files:
            tasks.append(make_task(p, "%s/%s" % (SFX_DST, cat), safe_name(p)))
            meta.append(cat)
    unreal.AssetToolsHelpers.get_asset_tools().import_asset_tasks(tasks)
    ok = 0
    for t in tasks:
        paths = [str(p) for p in t.get_editor_property("imported_object_paths")]
        if paths:
            ok += 1
            log("sfx", paths[0])
        else:
            unreal.log_error("IMPORT: FAILED sfx " + str(t.get_editor_property("filename")))
    log("sfx imported %d/%d" % (ok, len(tasks)))


import_textures()
import_sfx()
log("DONE")
