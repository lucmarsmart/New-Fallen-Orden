"""Post-migration audit + cleanup: report leftovers, delete unreferenced redirectors, list missing deps, save dirty."""
import unreal
EAL = unreal.EditorAssetLibrary
AR = unreal.AssetRegistryHelpers.get_asset_registry()
AR.search_all_assets(True)
def log(*a): unreal.log("AUDIT: " + " ".join(str(x) for x in a))

LEFT = ["Audio", "Blueprints", "Characters", "CustomAssets", "Effects", "Geometry", "Materials", "Particles", "Props", "Smart", "Textures", "Input", "Widgets", "Misc", "Maps"]
for d in LEFT:
    root = "/Game/" + d
    if not EAL.does_directory_exist(root):
        continue
    flt = unreal.ARFilter(package_paths=[root], recursive_paths=True)
    assets = AR.get_assets(flt)
    reds = [a for a in assets if str(a.asset_class_path.asset_name) == "ObjectRedirector"]
    real = [a for a in assets if a not in reds]
    log(root, "total", len(assets), "redirectors", len(reds), "REAL", len(real))
    for a in real[:15]:
        log("   REAL", a.package_name, a.asset_class_path.asset_name)
    deleted = 0
    if not real:
        for a in reds:
            refs = [str(r) for r in AR.get_referencers(a.package_name, unreal.AssetRegistryDependencyOptions(True, True, True, True, True))
                    if not str(r).startswith(root)]
            if refs:
                log("   redirector still referenced", a.package_name, refs[:2])
            else:
                if EAL.delete_asset(str(a.package_name)):
                    deleted += 1
        log(root, "redirectors deleted", deleted)
        if not EAL.does_directory_have_assets(root, True):
            EAL.delete_directory(root)

# missing dependency report
missing = {}
for tag in ("ScifiHallway", "GASP", "DarkRuins"):
    flt = unreal.ARFilter(package_paths=["/Game/Migrated/" + tag], recursive_paths=True)
    for a in AR.get_assets(flt):
        for dep in AR.get_dependencies(a.package_name, unreal.AssetRegistryDependencyOptions(True, True, True, True, True)):
            s = str(dep)
            if s.startswith("/Game/") and not s.startswith("/Game/Migrated") and not EAL.does_asset_exist(s):
                missing.setdefault(tag, {}).setdefault(s, 0)
                missing[tag][s] += 1
    log(tag, "assets", len(AR.get_assets(flt)))
for tag, m in missing.items():
    tops = {}
    for s in m:
        k = "/".join(s.split("/")[:4])
        tops[k] = tops.get(k, 0) + 1
    log("MISSING deps", tag, len(m), tops)
    for s in list(m)[:12]:
        log("   missing", s)
EAL.save_directory("/Game/Migrated", only_if_is_dirty=True, recursive=True)
log("DONE")

