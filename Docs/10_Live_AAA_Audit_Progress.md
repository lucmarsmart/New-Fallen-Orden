# 10 — Live AAA Audit Progress vs. *Star Wars Jedi: Survivor*

> **Project:** *Star Wars: Ash of the Archive* (`StarWarsUE59`)  
> **Engine:** Unreal Engine 5.9 (DX12 / SM6)  
> **Baseline Audit Reference:** [08_AAA_Audit_Vs_Jedi_Survivor.md](file:///C:/Proyectos/El%20juego%20definitivo/Docs/08_AAA_Audit_Vs_Jedi_Survivor.md)  
> **Live Auditor:** `lookdev-qa`  
> **Status:** **Phase 1 Active — Scripts & Lookdev Authored; Waiting on UE 5.9 Execution Pipeline**

---

## 1. Protagonist Visual & Personality Override Locks (Enforced)

All lookdev materials, Sequencer shots, and level placements enforce these non-negotiable overrides over any conflicting legacy text in `Docs/05`:

- **Reference Image:** `Docs/Reference/Protagonist_Reference.jpg`
- **Facial Hair:** **SIN BARBA** (clean-shaven, zero stubble, zero beard groom)
- **Eyes:** **OJOS CELESTES OSCURO** (deep cerulean iris, wet cornea `IOR = 1.376`, `Roughness = 0.02`, POM radial stroma, tear line)
- **Personality & Posture:** **Exact Cal Kestis (*Star Wars Jedi: Fallen Order*)** — brave, determined, solitary, warm toward droid `K4-L`, agile athletic posture *(ignores any legacy "nervous/timid" wording)*
- **Outfit:** Short wavy sandy-auburn messy hair (Groom Strands), asymmetric olive/charcoal ribbed vest, brown leather diagonal shoulder strap, rolled-sleeve grey-green shirt, right forearm leather cuff, studded brown utility belt with weathered metal buckle, left thigh saber holster (`Saber_HolsterLeftThigh`), worn navy/charcoal cargo pants with round knee pads, tall dark buckled boots, driven by `MPC_EnvironmentWeather`.

---

## 2. Live Side-by-Side Audit Matrix (*Star Wars Jedi: Survivor* vs. Our UE 5.9 Build)

| Pillar | *Star Wars Jedi: Survivor* (Benchmark) | Current UE 5.9 State (Verified in Repo) | Score (Ours / Survivor) | Concrete Gaps to Reach/Surpass AAA |
| :--- | :--- | :--- | :---: | :--- |
| **1. Combat / Parry / Hitstop** | 5 stances, tight parry, Force Slow/Push/Pull, occasional wall clipping | **Compiled C++ (`UnrealEditor-StarWarsUE59.dll`):** `LightsaberCombatComponent`, `ForcePowersComponent`, `AnimNotifyState_SaberTrace` (adaptive sub-stepping anti-tunneling), Parry ~180 ms, Hitstop `0.05x / 0.06s`, 4 stances. | **8.5 / 9.3** *(Architecture 9.6, Playable BP Pending)* | Bind Montages (`AM_Jedi_*`) with `EnableRootMotion` and `AnimNotifyState_SaberTrace` on playable `BP_JediProtagonist`; tune enemy telegraph curves in live PIE. |
| **2. MetaHuman / Lookdev** | High-end custom hero, PBR leather/cloth, no ML Deformer | Spec locked + `Tools/lookdev/build_kaelen_materials_and_mpc.py` authored (`MPC_EnvironmentWeather`, `SP_Kaelen_Skin`, clean-shaven skin, `IOR 1.376` deep cerulean eyes, sandy-auburn hair, PolyHaven 4K leather/denim/metal/mud MIs). | **7.5 / 8.8** *(Pending UE Import & MetaHuman DNA)* | Run `build_kaelen_materials_and_mpc.py` after `@ue-assets-py` imports `PolyHaven4K`; assemble actual MetaHuman Creator body/head + Groom Strands + Chaos Cloth (`CA_Jedi_VestAndStraps`). |
| **3. Lumen / Nanite Lighting** | UE4 modified with RT stutter | `Config/DefaultEngine.ini` configured for DX12 SM6, Lumen GI/Reflections, Nanite + Tessellation, VSM, Substrate, Volumetric Fog, DBuffer Decals. | **8.0 / 8.2** *(Needs Live Map Bake/Capture)* | Verify GPU frametime <= 16.6 ms (60 FPS) inside `L01_Bracca_Scrapyard` with rain particles and dynamic saber `PointLight`. |
| **4. Mounts (Bio + Speeder)** | Nekko/Spamel (no repulsor speeder) | **Compiled C++:** `AStarWarsMountPawn` + `UMountRiderComponent` (`BiologicalCreature` + `RepulsorSpeeder` 4-raycast hover suspension, turbo, drift). | **8.2 / 8.0** *(Blueprint Tuning Pending)* | Build playable `BP_Mount_Korrak` / `BP_Speeder_Valkyrie7` and author 3-lane track splines for L02-L10. |
| **5. AI / 45+ Enemies + 3 Bounty Hunters** | ~25 enemy types | **Compiled C++:** `AStarWarsEnemyBase` + `AStarWarsAIController` (15 archetypes, multi-phase bosses). `@git-data` adding 3 Bounty Hunter mini-bosses (Levels 3, 6, 9) at 0 extra Tripo credits. | **7.8 / 8.9** *(Pending BH Data & BT Assets)* | Confirm `@git-data` Bounty Hunter IDs & regenerate `DT_Enemies_Catalog`; create Behavior Trees/EQS and assemble modular Paragon/ImportedAssets variants. |
| **6. Direct Chapter Selector 1–10** | Campaign replay only (no chapter select) | **Compiled C++:** `ChapterSelectorWidget` + `StarWarsGameInstance` (`bAllChaptersUnlockedByDefault = true`, QA jump L1/L5/L10). | **8.8 / 8.7** *(UMG Layout Pending)* | Author Widget Blueprints (`WBP_MainMenu`, `WBP_ChapterSelector`) binding the C++ classes and verify live level loads. |
| **7. Sequencer Cinematics** | Pre-rendered mix + real-time | Zero pre-render policy enforced. `Tools/lookdev/build_sequencer_l01.py` authored (`LS_L01_Intro` 35/50/85mm, `LS_L01_Outro` 50/35/24mm, PlayBlend return). | **6.5 / 9.0** *(Needs Character/Prop Tracks)* | Execute script in UE 5.9, bind `Kaelen`, `K4-L`, `Drax`, and `Aegis-9` tracks + MetaHuman Animator lip-sync curves. |
| **8. Audio (MetaSounds + Quartz)** | Large pre-baked banks | **Compiled C++:** `DynamicMusicAndSaberAudioComponent` (blade velocity/pitch/hum + Quartz bar quantization). Real SFX found in `/Game/ImportedAssets/Audio/SFX/` + `/Game/Essential_Foosteps_SK/CUE/`. `build_saber_vfx_and_audio_spec.py` authored (0 ElevenLabs credits for SFX). | **7.8 / 9.1** *(MetaSound Graphs Pending)* | Import curated Sonniss GDC 2026 SFX (`@ue-assets-py`), author `MS_Lightsaber_Core` & `MS_DynamicMusic_Master` graphs, reserve ElevenLabs strictly for main voice lines. |
| **9. Performance / Collision** | Traversal stutter on PC/console | `StarWarsUE59.uproject` + `UnrealEditor-StarWarsUE59.dll` compiled cleanly (0 errors). | **7.5 / 8.2** *(Needs Live Collision & FPS Pass)* | Audit solid collisions on every `L00` and `L01` mesh (wall-run slabs, zipline endpoints, Drax arena floor), profile draw calls & TSR % in PIE. |
| **10. Vertical Slice QA (L00 + L01)** | Shipped commercial vertical slice | Pending `@vs-levels` execution of `build_l00_main_menu.py` and `build_l01_bracca.py` after `@ue-assets-py` frees `UnrealEditor-Cmd`. | **4.5 / 9.2** *(Awaiting First Playable Maps)* | Save `/Game/Maps/L00_MainMenu_Sanctuary` and `/Game/Maps/L01_Bracca_Scrapyard`, verify 0 fatal log errors, run first PIE traversal/combat smoke test. |

**Current Live Build Average Score (Execution-Honest):** **7.51 / 10.0** *(Benchmark Jedi: Survivor: **8.74 / 10.0**)*  
**Architecture / Design Readiness Score (Ref: Doc 08):** **9.68 / 10.0**

---

## 3. Deliverables Authored by `lookdev-qa` (Ready to Execute Once `UnrealEditor-Cmd` Is Free)

| Script / Deliverable | Path | Key Outputs |
| :--- | :--- | :--- |
| Kaelen Materials & MPC | `Tools/lookdev/build_kaelen_materials_and_mpc.py` | `/Game/Lookdev/MPC/MPC_EnvironmentWeather`, `SP_Kaelen_Skin`, 7 Master Materials, 14 Material Instances |
| Saber VFX & Audio Spec | `Tools/lookdev/build_saber_vfx_and_audio_spec.py` | `M_KyberBlade_Master`, 7 Kyber MIs, `M_SaberScorch_Decal`, Spark/Dust/Ember/Force-Distortion materials, Niagara scaffolds, `Data/Audio_Bindings_Manifest.json` |
| L01 Sequencer Builder | `Tools/lookdev/build_sequencer_l01.py` | `/Game/Cinematics/LS_L01_Intro`, `/Game/Cinematics/LS_L01_Outro` (35/50/85mm & 50/35/24mm anamorphic CineCameraActor) |
| Live AAA Audit | `Docs/10_Live_AAA_Audit_Progress.md` | This living comparison matrix & Phase 2 priority list |

---

## 4. Top Priorities for Phase 2 (Levels 2–10)

1. **MetaHuman Hero Assembly & Animation Retarget:** Instantiate real MetaHuman Kaelen Varr (clean-shaven, deep cerulean eyes, Cal Kestis Fallen Order posture), apply `MI_Kaelen_*`, attach Groom Strands (no beard) and `RTG_Manny_To_MetaHuman` + GASP Motion Matching.
2. **Playable Combat Blueprint & AnimMontages:** Hook `AM_Jedi_LightCombo_01..04`, `AM_Jedi_HeavyAttack_01`, `AM_Jedi_ParryDeflect`, and `AM_Jedi_ForcePush` with `EnableRootMotion` + `AnimNotifyState_SaberTrace`.
3. **Bounty Hunter Mini-Boss Encounters:** Wire the 3 distinct Bounty Hunters (Levels 3, 6, 9) into DataTables, Behavior Trees, and level spawn markers.
4. **Biomes L02–L10 Rollout:** Clone the L01 lighting/collision/Sequencer pattern across Bogano, Felucia, Lothal, Tatooine, Ilum, Dathomir, Corellia, Moraband, and Tython using each planet's `RecommendedLightingProfile` and `MPC_EnvironmentWeather` tint.
5. **Automated PIE Smoke Test:** Capture screenshots + FPS/memory stats for `L00` and `L01` to verify zero collision fall-throughs, readable amber-vs-red Lumen framing, and crisp saber glow/SSS on Kaelen's face.
