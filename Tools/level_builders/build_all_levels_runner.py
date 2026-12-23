"""
build_all_levels_runner.py — Sequential UE 5.9 Level Builder Runner (L00 + L01-L10)
Executes each level builder in a single UnrealEditor-Cmd Python session (no concurrent locks)
and writes a consolidated report to Saved/Logs/all_levels_build_report.json.
"""

import json
import os
import sys
import traceback

SCRIPT_DIR = os.path.dirname(os.path.abspath(__file__))
if SCRIPT_DIR not in sys.path:
    sys.path.insert(0, SCRIPT_DIR)

import build_l00_main_menu
import build_l01_bracca
import chapter_builder_core
import build_l02_bogano
import build_l03_felucia
import build_l04_lothal
import build_l05_tatooine
import build_l06_ilum
import build_l07_dathomir
import build_l08_corellia
import build_l09_moraband
import build_l10_tython


REPORT_PATH = r"C:\Proyectos\El juego definitivo\Saved\Logs\all_levels_build_report.json"


def run_phase1_vertical_slice() -> dict:
    results = {}
    for name, fn in [
        ("L00_MainMenu_Sanctuary", build_l00_main_menu.build_l00_main_menu),
        ("L01_Bracca_Scrapyard", build_l01_bracca.build_l01_bracca),
    ]:
        try:
            fn()
            results[name] = {"status": "ok"}
        except Exception as exc:
            results[name] = {"status": "error", "error": str(exc), "trace": traceback.format_exc()}
    return results


def run_phase2_chapters() -> dict:
    results = {}
    specs = [
        build_l02_bogano.SPEC,
        build_l03_felucia.SPEC,
        build_l04_lothal.SPEC,
        build_l05_tatooine.SPEC,
        build_l06_ilum.SPEC,
        build_l07_dathomir.SPEC,
        build_l08_corellia.SPEC,
        build_l09_moraband.SPEC,
        build_l10_tython.SPEC,
    ]
    for spec in specs:
        cid = spec["chapter_id"]
        try:
            summary = chapter_builder_core.build_chapter_from_spec(spec)
            results[cid] = {"status": "ok", "summary": summary}
        except Exception as exc:
            results[cid] = {"status": "error", "error": str(exc), "trace": traceback.format_exc()}
    return results


def run_all() -> None:
    report = {
        "phase1": run_phase1_vertical_slice(),
        "phase2": run_phase2_chapters(),
    }
    os.makedirs(os.path.dirname(REPORT_PATH), exist_ok=True)
    with open(REPORT_PATH, "w", encoding="utf-8") as f:
        json.dump(report, f, indent=2)
    print(f"[AllLevelsRunner] Completed. Report -> {REPORT_PATH}")


if __name__ == "__main__":
    run_all()
