"""
level_builder_utils.py — Shared UE 5.9 Python utilities for StarWarsUE59 level builders.
Keeps level construction deterministic, collision-safe, and DRY.
"""

import json
import os
from typing import Dict, List, Optional, Tuple

import unreal  # type: ignore


def get_actor_subsystem():
    return unreal.get_editor_subsystem(unreal.EditorActorSubsystem)


def get_level_subsystem():
    return unreal.get_editor_subsystem(unreal.LevelEditorSubsystem)


def create_new_level(map_path: str) -> bool:
    """Creates a fresh level at map_path (e.g. /Game/Maps/L00_MainMenu_Sanctuary)."""
    level_sub = get_level_subsystem()
    if level_sub and hasattr(level_sub, "new_level"):
        ok = level_sub.new_level(map_path)
        if ok:
            unreal.log(f"[LevelBuilder] Created level via LevelEditorSubsystem: {map_path}")
            return True
    ok = unreal.EditorLevelLibrary.new_level(map_path)
    unreal.log(f"[LevelBuilder] Created level via EditorLevelLibrary ({ok}): {map_path}")
    return bool(ok)


def save_current_level(map_path: str) -> bool:
    """Saves the active level to disk."""
    level_sub = get_level_subsystem()
    if level_sub and hasattr(level_sub, "save_current_level"):
        ok = level_sub.save_current_level()
        if ok:
            unreal.log(f"[LevelBuilder] Saved level: {map_path}")
            return True
    ok = unreal.EditorLevelLibrary.save_current_level()
    unreal.log(f"[LevelBuilder] Saved level via EditorLevelLibrary ({ok}): {map_path}")
    return bool(ok)


def _vec(xyz: Tuple[float, float, float]) -> unreal.Vector:
    return unreal.Vector(float(xyz[0]), float(xyz[1]), float(xyz[2]))


def _rot(pyr: Tuple[float, float, float]) -> unreal.Rotator:
    # Unreal Rotator constructor order in Python: (roll, pitch, yaw) or named args
    return unreal.Rotator(pitch=float(pyr[0]), yaw=float(pyr[1]), roll=float(pyr[2]))


def spawn_actor(
    actor_class,
    location: Tuple[float, float, float],
    rotation: Tuple[float, float, float] = (0.0, 0.0, 0.0),
    scale: Tuple[float, float, float] = (1.0, 1.0, 1.0),
    label: Optional[str] = None,
    tags: Optional[List[str]] = None,
):
    actor_sub = get_actor_subsystem()
    loc = _vec(location)
    rot = _rot(rotation)
    if actor_sub:
        actor = actor_sub.spawn_actor_from_class(actor_class, loc, rot)
    else:
        actor = unreal.EditorLevelLibrary.spawn_actor_from_class(actor_class, loc, rot)
    if not actor:
        unreal.log_warning(f"[LevelBuilder] Failed to spawn {actor_class} at {location}")
        return None
    actor.set_actor_scale3d(_vec(scale))
    if label:
        actor.set_actor_label(label)
    if tags:
        actor.tags = [unreal.Name(t) for t in tags]
    return actor


def load_verified_asset(asset_path: str):
    if not asset_path:
        return None
    if unreal.EditorAssetLibrary.does_asset_exist(asset_path):
        return unreal.EditorAssetLibrary.load_asset(asset_path)
    unreal.log_warning(f"[LevelBuilder] Missing asset: {asset_path}")
    return None


def spawn_static_mesh(
    mesh_path: str,
    location: Tuple[float, float, float],
    rotation: Tuple[float, float, float] = (0.0, 0.0, 0.0),
    scale: Tuple[float, float, float] = (1.0, 1.0, 1.0),
    material_path: Optional[str] = None,
    collision_profile: str = "BlockAll",
    label: Optional[str] = None,
    tags: Optional[List[str]] = None,
    fallback_shape: str = "/Engine/BasicShapes/Cube",
):
    actor = spawn_actor(unreal.StaticMeshActor, location, rotation, scale, label=label, tags=tags)
    if not actor:
        return None

    sm_comp = actor.static_mesh_component
    mesh = load_verified_asset(mesh_path)
    if not mesh and fallback_shape:
        mesh = unreal.EditorAssetLibrary.load_asset(fallback_shape)
    if mesh:
        sm_comp.set_static_mesh(mesh)

    if material_path:
        mat = load_verified_asset(material_path)
        if mat:
            sm_comp.set_material(0, mat)

    if collision_profile == "NoCollision":
        sm_comp.set_collision_enabled(unreal.CollisionEnabled.NO_COLLISION)
        sm_comp.set_collision_profile_name("NoCollision")
    else:
        sm_comp.set_collision_enabled(unreal.CollisionEnabled.QUERY_AND_PHYSICS)
        sm_comp.set_collision_profile_name(collision_profile)
    return actor


def spawn_skeletal_mesh(
    mesh_path: str,
    location: Tuple[float, float, float],
    rotation: Tuple[float, float, float] = (0.0, 0.0, 0.0),
    scale: Tuple[float, float, float] = (1.0, 1.0, 1.0),
    anim_path: Optional[str] = None,
    label: Optional[str] = None,
    tags: Optional[List[str]] = None,
):
    actor = spawn_actor(unreal.SkeletalMeshActor, location, rotation, scale, label=label, tags=tags)
    if not actor:
        return None
    sk_comp = actor.skeletal_mesh_component
    sk_mesh = load_verified_asset(mesh_path)
    if sk_mesh:
        if hasattr(sk_comp, "set_skeletal_mesh_asset"):
            sk_comp.set_skeletal_mesh_asset(sk_mesh)
        else:
            sk_comp.set_skeletal_mesh(sk_mesh)
    if anim_path:
        anim = load_verified_asset(anim_path)
        if anim:
            sk_comp.set_animation_mode(unreal.AnimationMode.ANIMATION_SINGLE_NODE)
            sk_comp.set_animation(anim)
            sk_comp.play(True)
    return actor


def spawn_point_light(
    location: Tuple[float, float, float],
    color_rgb: Tuple[float, float, float],
    intensity: float = 5000.0,
    attenuation_radius: float = 1400.0,
    label: Optional[str] = None,
    tags: Optional[List[str]] = None,
):
    actor = spawn_actor(unreal.PointLight, location, (0.0, 0.0, 0.0), (1.0, 1.0, 1.0), label=label, tags=tags)
    if actor:
        lc = actor.point_light_component
        lc.set_intensity(intensity)
        lc.set_attenuation_radius(attenuation_radius)
        lc.set_light_color(unreal.LinearColor(color_rgb[0], color_rgb[1], color_rgb[2], 1.0))
    return actor


def spawn_spot_light(
    location: Tuple[float, float, float],
    rotation: Tuple[float, float, float],
    color_rgb: Tuple[float, float, float],
    intensity: float = 12000.0,
    attenuation_radius: float = 2200.0,
    inner_cone: float = 22.0,
    outer_cone: float = 44.0,
    label: Optional[str] = None,
    tags: Optional[List[str]] = None,
):
    actor = spawn_actor(unreal.SpotLight, location, rotation, (1.0, 1.0, 1.0), label=label, tags=tags)
    if actor:
        lc = actor.spot_light_component
        lc.set_intensity(intensity)
        lc.set_attenuation_radius(attenuation_radius)
        lc.set_inner_cone_angle(inner_cone)
        lc.set_outer_cone_angle(outer_cone)
        lc.set_light_color(unreal.LinearColor(color_rgb[0], color_rgb[1], color_rgb[2], 1.0))
    return actor


def spawn_niagara(
    asset_path: str,
    location: Tuple[float, float, float],
    rotation: Tuple[float, float, float] = (0.0, 0.0, 0.0),
    scale: Tuple[float, float, float] = (1.0, 1.0, 1.0),
    label: Optional[str] = None,
    tags: Optional[List[str]] = None,
):
    if not hasattr(unreal, "NiagaraActor"):
        unreal.log_warning("[LevelBuilder] NiagaraActor class unavailable in Python environment.")
        return None
    actor = spawn_actor(unreal.NiagaraActor, location, rotation, scale, label=label, tags=tags)
    if actor:
        ns = load_verified_asset(asset_path)
        if ns and hasattr(actor, "niagara_component"):
            actor.niagara_component.set_asset(ns)
    return actor


def spawn_marker(
    location: Tuple[float, float, float],
    rotation: Tuple[float, float, float] = (0.0, 0.0, 0.0),
    label: str = "Marker",
    tags: Optional[List[str]] = None,
):
    return spawn_actor(unreal.TargetPoint, location, rotation, (1.0, 1.0, 1.0), label=label, tags=tags)


def setup_base_lighting(
    sun_rotation: Tuple[float, float, float],
    sun_color: Tuple[float, float, float],
    sun_intensity: float,
    fog_density: float,
    fog_color: Tuple[float, float, float],
    sky_intensity: float = 1.0,
):
    """Spawns DirectionalLight, SkyAtmosphere, SkyLight, ExponentialHeightFog, and unbound PostProcessVolume."""
    sun = spawn_actor(unreal.DirectionalLight, (0.0, 0.0, 500.0), sun_rotation, label="DL_Sun")
    if sun:
        lc = sun.light_component
        lc.set_intensity(sun_intensity)
        lc.set_light_color(unreal.LinearColor(sun_color[0], sun_color[1], sun_color[2], 1.0))
        if hasattr(lc, "set_atmosphere_sun_light"):
            lc.set_atmosphere_sun_light(True)

    spawn_actor(unreal.SkyAtmosphere, (0.0, 0.0, 0.0), label="SkyAtmosphere_Main")

    sky = spawn_actor(unreal.SkyLight, (0.0, 0.0, 600.0), label="SkyLight_Main")
    if sky:
        sc = sky.light_component
        sc.set_intensity(sky_intensity)
        if hasattr(sc, "set_real_time_capture"):
            sc.set_real_time_capture(True)

    fog = spawn_actor(unreal.ExponentialHeightFog, (0.0, 0.0, 100.0), label="ExponentialHeightFog_Main")
    if fog:
        fc = fog.component
        fc.set_fog_density(fog_density)
        fc.set_fog_inscattering_color(unreal.LinearColor(fog_color[0], fog_color[1], fog_color[2], 1.0))
        if hasattr(fc, "set_volumetric_fog"):
            fc.set_volumetric_fog(True)

    pp = spawn_actor(unreal.PostProcessVolume, (0.0, 0.0, 0.0), label="PPV_Global_Lumen")
    if pp:
        pp.unbound = True
        pp.priority = 1.0


def audit_and_write_report(level_name: str, report_path: str) -> Dict:
    """Audits all spawned actors and static mesh collisions, then writes a JSON report."""
    actor_sub = get_actor_subsystem()
    actors = actor_sub.get_all_level_actors() if actor_sub else unreal.EditorLevelLibrary.get_all_level_actors()

    total_actors = len(actors)
    static_mesh_actors = 0
    solid_collision_actors = 0
    no_collision_actors = 0
    missing_mesh_actors = 0

    for a in actors:
        if isinstance(a, unreal.StaticMeshActor):
            static_mesh_actors += 1
            comp = a.static_mesh_component
            if not comp.static_mesh:
                missing_mesh_actors += 1
            if comp.get_collision_enabled() == unreal.CollisionEnabled.NO_COLLISION:
                no_collision_actors += 1
            else:
                solid_collision_actors += 1

    summary = {
        "level": level_name,
        "total_actors": total_actors,
        "static_mesh_actors": static_mesh_actors,
        "solid_collision_actors": solid_collision_actors,
        "no_collision_actors": no_collision_actors,
        "missing_mesh_actors": missing_mesh_actors,
    }

    os.makedirs(os.path.dirname(report_path), exist_ok=True)
    with open(report_path, "w", encoding="utf-8") as f:
        json.dump(summary, f, indent=2)

    unreal.log(f"[LevelBuilder] Audit for {level_name}: {json.dumps(summary)}")
    return summary
