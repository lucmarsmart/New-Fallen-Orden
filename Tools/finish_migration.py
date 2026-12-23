"""Finish migration per-asset (tolerant). Moves leftover assets in root dirs into /Game/Migrated/<tag>/..."""
import unreal
EAL = unreal.EditorAssetLibrary
AR = unreal.AssetRegistryHelpers.get_asset_registry()
AR.search_all_assets(True)
def log(*a): unreal.log("FIXMIG: " + " ".join(str(x) for x in a))

MAP = {
    "GASP": ["Audio", "Blueprints", "Characters", "Input", "Widgets", "Misc"],
    "DarkRuins": ["CustomAssets", "Effects", "Geometry", "Materials", "Smart", "Textures"],
}
fails = []
for tag, roots in MAP.items():
    for d in roots:
        root = "/Game/" + d
        if not EAL.does_directory_exist(root):
            continue
        flt = unreal.ARFilter(package_paths=[root], recursive_paths=True)
        assets = [a for a in AR.get_assets(flt) if str(a.asset_class_path.asset_name) != "ObjectRedirector"]
        ok = 0
        # move non-pose assets first, rig poses last
        assets.sort(key=lambda a: "/Poses/" in str(a.package_name))
        for a in assets:
            old = str(a.package_name)
            new = "/Game/Migrated/%s/%s" % (tag, old[len("/Game/"):])
            try:
                if EAL.does_asset_exist(new):
                    if EAL.delete_asset(old):
                        dup = globals().setdefault("DUP", [])
                        dup.append(old); ok += 1
                    else:
                        fails.append(old)
                elif EAL.rename_asset(old, new):
                    ok += 1
                else:
                    fails.append(old)
            except Exception as ex:
                fails.append(old)
                log("rename error", old, str(ex)[:120])
        log(root, "->", tag, "moved", ok, "of", len(assets))
EAL.save_directory("/Game/Migrated", only_if_is_dirty=True, recursive=True)
log("FAILED_COUNT", len(fails))
for f in fails[:40]:
    log("FAILED", f)
log("DONE")

