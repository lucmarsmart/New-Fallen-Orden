# 03 — Inventario de Assets Existentes y Catálogo Maestro de Enemigos (UE 5.9)

> **Proyecto:** Star Wars AAA — Unreal Engine 5.9 (`StarWarsUE59`)  
> **Responsable:** Subagente 2 — 3D Asset & Tripo Manager  
> **Principio Rector:** **Cero Recreación de Assets Existentes** + **Arquitectura Modular UE 5.9 (MetaHuman/Manny + Kitbashing + Material Instances)** para superar la variedad visual y táctica de *Star Wars Jedi: Survivor*.

---

## 1. Inventario Completo de Assets Existentes (Conservar e Integrar)

Todos los archivos listados a continuación han sido auditados directamente en disco (`C:\Proyectos\Jedi` y `C:\Proyectos\Animaciones AAA`) y deben ser importados automáticamente a Unreal Engine 5.9 mediante [`Tools/import_existing_assets.py`](../Tools/import_existing_assets.py) **sin recrearlos ni gastar créditos de Tripo AI**.

### 1.1 Personajes y Enemigos Existentes (`C:\Proyectos\Jedi\public\models\`)

| ID | Archivo en Disco (Ruta Exacta) | Formato / Peso | Rol Original | Destino en UE 5.9 (`/Game/...`) | Acción de Integración UE 5.9 |
|---|---|---|---|---|---|
| `EX_CHAR_01` | `C:\Proyectos\Jedi\public\models\jedi_hero.glb` | GLB · 8,814 KB | Protagonista previo | `/Game/ImportedAssets/Characters/LegacyHero/SK_LegacyJediHero` | Conservar como referencia de escala / NPC aliado Jedi. El protagonista jugable migra a **MetaHuman 4K/8K**. |
| `EX_CHAR_02` | `C:\Proyectos\Jedi\public\models\jedi_mage.glb` | GLB · 9,946 KB | Aliado / Sabio Jedi | `/Game/ImportedAssets/Characters/Allies/SK_JediSage` | Conservar e integrar como Maestro Jedi / NPC en cinemáticas y base de túnica. |
| `EX_CHAR_03` | `C:\Proyectos\Jedi\public\models\inquisitor_boss.glb` | GLB · 6,601 KB | La Novena Hermana (Jefe) | `/Game/ImportedAssets/Enemies/Bosses/SK_Inquisitor_NinthSister` | **Conservar 1:1** + Upgrade de materiales PBR 4K (MI) y retargeting IK Rig para combates Multi-Fase. |
| `EX_CHAR_04` | `C:\Proyectos\Jedi\public\models\purge_trooper.glb` | GLB · 4,599 KB | Purge Trooper | `/Game/ImportedAssets/Enemies/Imperial/SK_PurgeTrooper` | **Conservar 1:1** + Upgrade PBR + sockets de arma para variantes Electro-Pica y Comandante. |
| `EX_CHAR_05` | `C:\Proyectos\Jedi\public\models\scout_trooper.glb` | GLB · 7,563 KB | Scout Trooper | `/Game/ImportedAssets/Enemies/Imperial/SK_ScoutTrooper` | **Conservar 1:1** + retarget IK Rig + base de animaciones de flanqueo. |
| `EX_CHAR_06` | `C:\Proyectos\Jedi\public\models\stormtrooper\stormtrooper.dae` (+ `Stormtrooper_D.jpg`) | DAE · 2,138 KB (+ JPG 269 KB) | Stormtrooper Imperial | `/Game/ImportedAssets/Enemies/Imperial/SK_Stormtrooper` | Convertir vía Blender/FBX o importar directo; aplicar MI PBR Imperial con desgaste. |
| `EX_CHAR_07` | `C:\Proyectos\Jedi\public\models\Soldier.glb` | GLB · 2,110 KB | Guardia / Mercenario | `/Game/ImportedAssets/Enemies/Mercenaries/SK_SyndicateGuard` | **Conservar** como Guardia Corporativo / Mercenario base + variaciones cromáticas vía MI. |
| `EX_CHAR_08` | `C:\Proyectos\Jedi\public\models\Xbot.glb` | GLB · 2,861 KB | Rig base humanoide | `/Game/ImportedAssets/Characters/Debug/SK_Xbot_RigRef` | Conservar solo como referencia de retargeting Mixamo → UE5 Mannequin. |
| `EX_CHAR_09` | `C:\Proyectos\Jedi\public\models\tripo_warriors_raw.glb` | GLB · 19,591 KB | Pack crudo Tripo guerreros | `/Game/ImportedAssets/Characters/SourceKitbash/SM_TripoWarriorsRaw` | Extraer piezas de armadura (hombreras/cascos) en Modeling Mode UE 5.9 para kitbashing sin coste. |

> **Nota sobre duplicados en `dist/models/`:** `C:\Proyectos\Jedi\dist\models\` contiene la copia de build de `public/models/`. La fuente canónica de importación es **`C:\Proyectos\Jedi\public\models\`** para evitar duplicar `.uasset`.

### 1.2 Sables de Luz, Naves y Mundo Hero Existentes (`C:\Proyectos\Jedi\public\models\`)

| ID | Archivo en Disco (Ruta Exacta) | Formato / Peso | Categoría | Destino en UE 5.9 (`/Game/...`) | Acción de Integración UE 5.9 |
|---|---|---|---|---|---|
| `EX_WPN_01` | `C:\Proyectos\Jedi\public\models\lightsaber1.glb` | GLB · 2,870 KB | Empuñadura Sable #1 | `/Game/ImportedAssets/Weapons/Lightsabers/SM_Lightsaber_01` | **Conservar** + Nanite OFF (skeletal/attached prop) + socket `BladeEmitter` para Niagara. |
| `EX_WPN_02` | `C:\Proyectos\Jedi\public\models\lightsaber2.glb` | GLB · 205 KB | Empuñadura Sable #2 | `/Game/ImportedAssets/Weapons/Lightsabers/SM_Lightsaber_02` | **Conservar** como empuñadura desbloqueable en banco de trabajo. |
| `EX_WPN_03` | `C:\Proyectos\Jedi\public\models\lightsaber3.glb` | GLB · 310 KB | Empuñadura Sable #3 | `/Game/ImportedAssets/Weapons/Lightsabers/SM_Lightsaber_03` | **Conservar** como empuñadura desbloqueable / sable de Acólito Oscuro. |
| `EX_WPN_04` | `C:\Proyectos\Jedi\public\models\saber_hjun.glb` | GLB · 268 KB | Empuñadura Sable #4 | `/Game/ImportedAssets/Weapons/Lightsabers/SM_Lightsaber_Hjun` | **Conservar** como variante de empuñadura ceremonial Jedi. |
| `EX_SHP_01` | `C:\Proyectos\Jedi\public\models\star_destroyer_aaa.glb` | GLB · 3,684 KB | Nave Capital Imperial | `/Game/ImportedAssets/Vehicles/Imperial/SM_StarDestroyer_AAA` | **Conservar** con **Nanite ON** para skybox orbital, cinemáticas Sequencer y llegadas planetarias. |
| `EX_SHP_02` | `C:\Proyectos\Jedi\public\models\tie_fighter_aaa.glb` | GLB · 1,967 KB | Caza TIE Imperial | `/Game/ImportedAssets/Vehicles/Imperial/SM_TIEFighter_AAA` | **Conservar** con **Nanite ON** para patrullas aéreas en Spline, persecuciones y hangares. |
| `EX_ENV_01` | `C:\Proyectos\Jedi\public\models\coruscant_hangar_facade.glb` | GLB · 4,540 KB | Fachada Hangar Coruscant | `/Game/ImportedAssets/Environments/Coruscant/SM_CoruscantHangarFacade` | **Conservar** con **Nanite ON** + `Use Complex Collision As Simple`. |
| `EX_ENV_02` | `C:\Proyectos\Jedi\public\models\coruscant_props_kit.glb` | GLB · 4,320 KB | Kit Props Coruscant | `/Game/ImportedAssets/Environments/Coruscant/SM_CoruscantPropsKit` | **Conservar** + dividir en Modeling Mode / instanciar con Hierarchical Instanced Static Mesh (HISM). |
| `EX_ENV_03` | `C:\Proyectos\Jedi\public\models\world_hjun.glb` | GLB · 3,254 KB | Arena / Templo Base | `/Game/ImportedAssets/Environments/Temples/SM_TempleArena_Hjun` | **Conservar** como base de cámara de entrenamiento / pruebas de combate. |

### 1.3 Kit Modular de Entorno Sci-Fi (`C:\Proyectos\Jedi\public\models\environment\`) — 34 Módulos + Textura

| Grupo | Archivos Exactos (34 `.glb` + `colormap.png`) | Destino en UE 5.9 | Colisión y Nanite |
|---|---|---|---|
| **Suelos y Balcones (9)** | `balcony-floor.glb`, `balcony-floor-center.glb`, `balcony-rail-center.glb`, `floor-corner.glb`, `floor-detail.glb`, `floor-panel.glb`, `floor-panel-corner.glb`, `floor-panel-straight.glb`, `template-floor-big.glb` | `/Game/ImportedAssets/Environments/SciFiModular/Floors/` | Nanite ON · `Use Complex Collision As Simple` |
| **Muros, Puertas y Estructuras (13)** | `door-double.glb`, `structure.glb`, `structure-barrier.glb`, `structure-barrier-high.glb`, `structure-panel.glb`, `wall.glb`, `wall-corner.glb`, `wall-detail.glb`, `wall-door.glb`, `wall-door-wide.glb`, `wall-pillar.glb`, `wall-pillar-banner.glb`, `wall-window.glb` | `/Game/ImportedAssets/Environments/SciFiModular/Walls/` | Nanite ON · `Use Complex Collision As Simple` |
| **Consolas, Contenedores y Tuberías (12)** | `computer-screen.glb`, `computer-system.glb`, `computer-wide.glb`, `container.glb`, `container-tall.glb`, `container-wide.glb`, `display-wall.glb`, `display-wall-wide.glb`, `pipe.glb`, `pipe-bend.glb`, `pipe-ring-colored.glb` + `colormap.png` | `/Game/ImportedAssets/Environments/SciFiModular/Props/` | Nanite ON · Box/Convex Collision ajustada |

### 1.4 Audio SFX y Referencias Visuales Existentes (`C:\Proyectos\Jedi\`)

- **Audio SFX (`C:\Proyectos\Jedi\public\audio\sfx\` → `/Game/ImportedAssets/Audio/SFX/`):**
  - `lightsaber-open.mp3` (26.5 KB), `lightsaber-close.mp3` (18.8 KB), `lightsaber-hum.mp3` (433.5 KB), `lightsaber-swing.mp3` (10.2 KB), `spaceship-ambience.mp3` (6,955 KB). Se importan como base de referencia para MetaSounds.
- **Referencias Visuales y Texturas PBR de Inspección (`C:\Proyectos\Jedi\docs\`):**
  - `docs\references\ref_01_hero_vista.png` a `ref_05_inquisitor_boss.png` (5 láminas clave de dirección de arte).
  - `docs\evidence\tripo_inspect\Color.png` (15.5 MB), `NormalGL.png` (4.8 MB), `ORM.png` (15.2 MB) — mapas PBR 4K reutilizables para validar shaders.
  - `galactic_heavy_trooper_apose.jpg`, `galactic_heavy_trooper_apose_shield.jpg`, `galactic_heavy_trooper_apose_noshield.jpg` — concept art listo para referencia de *Heavy Assault Gunner* y *Riot Shield Trooper*.
  - `docs\coruscant_mapa_oficial_nivel1_4K.png`, `docs\coruscant_plano_cad_detallado.png`, `docs\coruscant_build_spec.md` — planos de referencia del Nivel 1.
- **Pack Secundario (`C:\Proyectos\Jedi\temp_adventures\addons\kaykit_character_pack_adventures\`):**
  - Contiene assets low-poly estilizados (fantasía medieval). **NO importar al juego final AAA** (rompería la dirección fotorrealista), mantener archivado solo como referencia de prototipado rápido si se requiere.

### 1.5 Modelos, Rigs y Animaciones Existentes (`C:\Proyectos\Animaciones AAA\`)

| ID | Archivo en Disco (Ruta Exacta) | Formato / Peso | Contenido | Destino en UE 5.9 (`/Game/...`) | Acción de Integración |
|---|---|---|---|---|---|
| `EX_ANM_01` | `C:\Proyectos\Animaciones AAA\hero_rigged.fbx` | FBX · 6,543 KB | Rig humanoide completo | `/Game/ImportedAssets/Animations/LegacyRig/SK_HeroRigged` | Fuente de esqueleto para IK Retargeter hacia MetaHuman/Manny. |
| `EX_ANM_02` | `C:\Proyectos\Animaciones AAA\hero_v2_for_rig.glb` | GLB · 6,585 KB | Héroe V2 ensamblado | `/Game/ImportedAssets/Characters/LegacyHero/SK_HeroV2` | Referencia de proporciones y ropa; reemplazado por MetaHuman 4K/8K. |
| `EX_ANM_03` | `C:\Proyectos\Animaciones AAA\tripo_models\hero_v2_rigged\tripo_convert_e7df793c-b500-4b22-b8b1-a37ed1b25567.fbx` (+ 10 mapas PBR `.fbm`) | FBX · 2,906 KB | Héroe V2 Mixamo Rigged | `/Game/ImportedAssets/Animations/LegacyRig/SK_HeroV2_Mixamo` | Rig origen para retargeting directo con `IK_MixamoToUE5`. |
| `EX_ANM_04` | `C:\Proyectos\Animaciones AAA\tripo_models\hero_v2_anims\tripo_convert_f4511a1c-45fe-4be6-8060-d87ceb7ffe2d.fbx` (+ 10 mapas PBR `.fbm`) | FBX · 6,239 KB | Pack de 8 animaciones Tripo | `/Game/ImportedAssets/Animations/TripoPack/` | **Importar animaciones** (idle, walk, run, jump, fall, flip, slash, cast) y retargetear a MetaHuman y enemigos. |
| `EX_ANM_05` | `C:\Proyectos\Animaciones AAA\tripo_models\body\tripo_convert_1bb51899-d3f7-49bc-8852-02548ba4a9ec.fbx` | FBX · 1,754 KB | Cuerpo quad 30k + PBR 4K | `/Game/ImportedAssets/Characters/SourceKitbash/SM_BodyQuad30k` | **NO usar como héroe** (regla anti-fragmentación). Conservar solo texturas 4K (`BaseColor`, `Normal`, `Metallic`, `Roughness`) como librería de tela/cuero. |
| `EX_ANM_06` | `C:\Proyectos\Animaciones AAA\tripo_models\upper_body\tripo_convert_97b0126a-b047-4349-b965-1f213ba98b7b.fbx` | FBX · 1,544 KB | Torso quad 25k + PBR 4K | `/Game/ImportedAssets/Characters/SourceKitbash/SM_UpperBody25k` | Idem: aprovechar mapas PBR 4K de tejido/armadura, sin ensamblar cuerpos fragmentados. |
| `EX_ANM_07` | `C:\Proyectos\Animaciones AAA\tripo_models\head\tripo_convert_85cb6701-94ca-42c6-a0ce-7ca4abea65d6.fbx` | FBX · 646 KB | Cabeza quad 11k + PBR 4K | `/Game/ImportedAssets/Characters/SourceKitbash/SM_Head11k_Ref` | Referencia de facciones para MetaHuman Mesh-to-MetaHuman (opcional). |
| `EX_ANM_08` | `C:\Proyectos\Animaciones AAA\proyectos_animaciones\*.blend` (10 archivos: `02_force_push`, `03_sprint`, `04_ataque_pesado_sable`, `05_combo_sable`, `06_parry_bloqueo`, `12_doble_salto`, `13_trote_sin_espada`, `14_corrida_a_toda_velocidad`, `15_trote_con_espada`, `16_corrida_con_sable`) | BLEND (x10) + `mocap_json/*.json` | 10 animaciones Mocap custom | `/Game/ImportedAssets/Animations/MocapCustom/` | Exportar a FBX desde Blender (solo Armature + Root Motion) e importar a UE 5.9 para Pose Search / Montages. |
| `EX_ANM_09` | `C:\Proyectos\Animaciones AAA\proyectos_animaciones_tripo\*.blend` (8 archivos: `01_cast_a_spell`, `02_fall`, `03_flip`, `04_idle`, `05_jump`, `06_run`, `07_slash`, `08_walk`) | BLEND (x8) | 8 animaciones Tripo en Blender | `/Game/ImportedAssets/Animations/TripoBlender/` | Respaldo editable de `EX_ANM_04`; exportar solo si se requieren ajustes de curva en Blender. |

---

## 2. Regla de Oro Modular (Cero Enemigos Humanos desde Cero en Tripo)

Para garantizar calidad AAA, estabilidad de skinning/ragdoll, 60+ FPS y cumplir el presupuesto estricto de `<= 2,945` créditos en Tripo AI:

1. **Prohibición Absoluta:** **NINGÚN enemigo humano nuevo** (tropas imperiales, francotiradores, antidisturbios, jetpack, cazarrecompensas, acólitos oscuros, Inquisidores) se genera de cuerpo completo en Tripo AI.
2. **Base Única UE 5.9:** Todos los enemigos humanos nuevos usan el esqueleto estándar de Unreal Engine 5.9 (`SK_Mannequin` — Manny/Quinn — o **MetaHuman Body** con *Chaos Panel Cloth* para capas/túnicas). Esto garantiza:
   - Compatibilidad inmediata con el 100% de animaciones de GASP, Motion Matching, Mixamo retargeted y finishers de sable sin deformaciones.
   - Ragdoll físico y desmembramiento controlado (droides/armaduras) sin artefactos de pesos.
3. **Variación Modular por Sockets y Leader Pose Component:**
   - `head_helmet_socket`: Cascos modulares (Scout, Sniper, Riot, Jetpack, Bounty T-Visor, Máscara Acólito, Casco Inquisidor A/B, Corona Lord Malakor).
   - `clavicle_l_pauldron` / `clavicle_r_pauldron`: Hombreras ligeras, pesadas o de comandante (asimétricas).
   - `spine_03_backpack`: Mochilas tácticas, Jetpacks con emisores Niagara, tanques incendiarios, generadores de escudo.
   - `hand_r_weapon` / `hand_l_offhand`: Blásters, rifles francotirador, escudos antidisturbios, electro-picas, sables simples/dobles/cruzados.
4. **Material Instances PBR (`MI_EnemyArmor_Master`):** Un solo Master Material parametrizado controla color base, acentos de facción/rango, desgaste metálico (`EdgeWear`), suciedad biome-aware (`Mud/Snow/Sand/Soot`), rugosidad y color emisivo de visores.
5. **Diferenciación Táctica Real:** Cada enemigo se instancia desde `AStarWarsEnemyBase` + `FEnemyArchetypeConfig` (ver `Data/Enemies_Catalog.json`), cargando su propio **Behavior Tree**, **EQS Query**, barra de postura/guardia, vulnerabilidades a la Fuerza y animaciones de ataque.

---

## 3. Catálogo Maestro de Enemigos (5 Existentes + 40 Nuevos = 45 Enemigos)

### 3.1 Enemigos Existentes Conservados (5)

| ID | Nombre | Arquetipo C++ (`EEnemyArchetype`) | Base 3D (Existente) | Armamento y Comportamiento | Niveles |
|---|---|---|---|---|---|
| `ENM_EX_01` | **Imperial Stormtrooper** | `RangedCover` | `stormtrooper.dae` | Fusil E-11; busca cobertura con EQS, fuego de supresión, vulnerable a desvío de bláster (Parry). | 1, 2, 3, 5, 7, 9 |
| `ENM_EX_02` | **Imperial Scout Trooper** | `MeleeFlanker` | `scout_trooper.glb` | Bastón aturdidor ligero; flanquea en parejas, carga rápida telegráfica parreable. | 1, 2, 4, 6 |
| `ENM_EX_03` | **Imperial Purge Trooper** | `ElectroStaff` | `purge_trooper.glb` | Electro-bastón doble; combos de 3 golpes, resistente a Force Push frontal, requiere romper postura. | 1, 5, 7, 8, 9 |
| `ENM_EX_04` | **Syndicate Corporate Guard** | `RangedCover` | `Soldier.glb` | Carabina mercenaria + granada flash; patrulla cantinas, muelles y puestos del submundo. | 1, 3, 4 |
| `ENM_EX_05` | **La Novena Hermana (Inquisidora Jefe)** | `MultiPhaseBoss` | `inquisitor_boss.glb` | Sable doble giratorio + embestida imparable roja; 3 fases (66% / 33% HP) con ondas de choque. | 1 (emboscada), 5 (duelo) |

### 3.2 Nuevos Enemigos — Tropas Imperiales Ligeras, Especializadas y Élite (9)

| ID | Nombre | Arquetipo C++ | Base + Módulos (Regla Modular) | Armamento / Mecánica Clave | Niveles |
|---|---|---|---|---|---|
| `ENM_NEW_01` | **Imperial Light Skirmisher** | `MeleeFlanker` | Manny + Casco Ligero + MI Gris Urbano | Cuchillo vibro-táctico + pistola; sprint ágil, rodea al jugador mientras otros disparan. | 1, 2, 3, 6 |
| `ENM_NEW_02` | **Imperial Recon Sniper** | `Sniper` | Manny + Casco Visor Telescópico + Capa Camuflaje | Rifle láser DLT-20A con haz trazador rojo visible (1.2s de aviso); obliga a desvío preciso o Force Pull desde altura. | 2, 3, 6, 8 |
| `ENM_NEW_03` | **Imperial Riot Shield Trooper** | `RiotShield` | Manny + Casco Sellado + **Escudo Antidisturbios** | Escudo frontal bloquea golpes ligeros y blásters; vulnerable a **Force Pull** (arranca escudo), golpe pesado o flanqueo. | 1, 3, 5, 7, 9 |
| `ENM_NEW_04` | **Purge Trooper Electro-Pike** | `ElectroStaff` | `purge_trooper.glb` / Manny + **Electro-Pica larga** | Estocadas de largo alcance (3.5m) y barridos eléctricos imparables (brillo rojo); exige dodge-step o parry en cadena. | 4, 6, 8, 9 |
| `ENM_NEW_05` | **Imperial Jumptrooper** | `Jetpack` | Manny + Casco Sellado + **Jetpack Imperial** | Desplazamiento vertical, ráfagas desde el aire y caída explosiva; vulnerable a **Force Pull** aéreo (stagger instantáneo). | 3, 5, 7, 9 |
| `ENM_NEW_06` | **Imperial Flametrooper** | `RangedCover` | Manny + Casco Térmico + Tanque Dorsal (MI Rojo/Blanco) | Cono de fuego continuo (Niagara) que niega terreno; disparar/empujar tanque dorsal con Fuerza detona explosión en área. | 2, 5, 7 |
| `ENM_NEW_07` | **Heavy Assault Gunner** | `RangedCover` | Manny (escala 1.08x) + Hombreras Pesadas + **Bláster Rotatorio Z-6** | Ráfaga sostenida con escudo de energía frontal ligero; reflejar ráfaga completa con sable doble lo elimina rápidamente. | 4, 6, 8, 9 |
| `ENM_NEW_08` | **Purge Commander Dual-Batons** | `MeleeFlanker` | Manny + Casco Purga + Hombrera Roja + **Bastones Dobles** | Ataques veloces de 5 golpes con fintas; lidera escuadrones imperiales y coordina ataques sincronizados vía EQS. | 6, 8, 9, 10 |
| `ENM_NEW_09` | **Imperial Rocket Trooper** | `Jetpack` | Manny + Jetpack Ligero + **Lanzacohetes PLX** | Dispara cohetes teledirigidos lentos; el jugador puede devolver el cohete en el aire con **Force Push** para dañar al escuadrón. | 5, 7, 9, 10 |

### 3.3 Nuevos Enemigos — Droides de Combate (5)

| ID | Nombre | Arquetipo C++ | Base 3D (Tripo Base / Kitbash) | Armamento / Mecánica Clave | Niveles |
|---|---|---|---|---|---|
| `ENM_NEW_10` | **Viper-X Recon Probe Droid** | `ProbeDroid` | **Tripo Base Droide #1** (`SK_Droid_Probe`) | Flota a 2.5m, escanea y dispara bláster ligero; al <25% HP activa autodestrucción (lanzable con Force Push contra enemigos). | 1, 2, 4, 7 |
| `ENM_NEW_11` | **BX-Viper Assassin Droid** | `AssassinDroid` | **Tripo Base Droide #2** (`SK_Droid_Assassin`) | Doble hoja vibro-plasma; volteretas evasivas, salta muros, combos acrobáticos ultrarrápidos que premian el Parry Perfecto. | 3, 5, 7, 8, 10 |
| `ENM_NEW_12` | **KX-9 Enforcer Security Droid** | `MeleeFlanker` | Kitbash sobre `SK_Droid_Heavy` (sin cañón, MI Negro Mate) | Agarres imparables (rojo) y puñetazos sísmicos; desmembrable en brazo/cabeza al rematar con finisher. | 1, 4, 6, 8 |
| `ENM_NEW_13` | **DT-Heavy Suppression Droid** | `HeavyDroid` | **Tripo Base Droide #3** (`SK_Droid_Heavy`) | Ametralladora pesada + escudo energético de brazo + pisotón de área; requiere Force Slam o ataques por la espalda. | 5, 7, 9, 10 |
| `ENM_NEW_14` | **Seeker Kamikaze Micro-Droid** | `ProbeDroid` | Variante `SK_Droid_Probe` (escala 0.55x + MI Rojo Alerta) | Aparece en grupos de 3–4; carga explosiva directa, ideal para despejar con Force Push o barrido de sable doble. | 3, 6, 8, 9 |

### 3.4 Nuevos Enemigos — Cazarrecompensas y Sindicato (3)

| ID | Nombre | Arquetipo C++ | Base + Módulos (Regla Modular) | Armamento / Mecánica Clave | Niveles |
|---|---|---|---|---|---|
| `ENM_NEW_15` | **Syndicate Jetpack Bounty Hunter** | `BountyHunter` | Manny + **Casco T-Visor** + Jetpack Mercenario + Capa corta | Combina vuelo con granadas térmicas, lanzallamas de muñeca y cable paralizador; encuentros de emboscada aleatorios/guionizados. | 3, 6, 8 |
| `ENM_NEW_16` | **Beskar-Plate Heavy Mercenary** | `BountyHunter` | Manny (1.1x) + Armadura Pesada + **Escudo de Brazo** + Misil | Muy alta barra de postura, inmune a Force Pull mientras está en guardia; recompensa con créditos/componentes de sable. | 4, 7, 9 |
| `ENM_NEW_17` | **Cyber-Marksman Bounty Hunter** | `Sniper` | Quinn/Manny + **Casco Ciber-Óptico** + Rifle Desintegrador | Disparo cargado perforante de guardia + minas de proximidad; cambia de posición con granada de humo. | 4, 6, 8 |

### 3.5 Nuevos Enemigos — Fauna Agresiva y Bestias Blindadas (5)

| ID | Nombre | Arquetipo C++ | Base 3D (Tripo Criatura / MI) | Bioma y Mecánica Clave | Niveles |
|---|---|---|---|---|---|
| `ENM_NEW_18` | **Felucian Stalker Hound** | `WildBeast` | **Tripo Criatura #1** (`SK_Creature_Stalker`) | Selva/Cañones; ataca en manada de 3, salto depredador parreable que deja aturdido para ejecución rápida. | 2, 4 |
| `ENM_NEW_19` | **Dune Sand-Ripper** | `WildBeast` | Kitbash `SK_Creature_Stalker` + placas dorsales + MI Arena | Desierto/Llanuras; se entierra y emerge bajo el jugador (aviso de polvo Niagara); Force Slam la saca a la superficie. | 3, 6 |
| `ENM_NEW_20` | **Cryo-Wampa Glacial Ravager** | `ArmoredBeast` | **Tripo Criatura #2** (`SK_Creature_GlacialBeast`) | Glaciares/Montaña; zarpazos pesados, lanzamiento de bloques de hielo (devolvibles con Force Push) y rugido aturdidor. | 7 |
| `ENM_NEW_21` | **Underworld Acid-Gorger** | `WildBeast` | **Tripo Criatura #3** (`SK_Creature_AcidGorger`) | Submundo Coruscant / Cuevas; escupe charcos de ácido corrosivo (área temporal) y carga ciega contra paredes. | 1, 4, 8 |
| `ENM_NEW_22` | **Obsidian Armored Behemoth** | `ArmoredBeast` | **Tripo Criatura #4** (`SK_Creature_ArmoredBehemoth`) | Volcánico / Ruinas Antiguas; caparazón frontal reflecta sable ligero; requiere esquiva lateral o Force Slam para exponer flancos. | 6, 8, 9 |

### 3.6 Nuevos Enemigos — Usuarios de la Fuerza Oscura, Inquisidores y Jefes Multi-Fase (6)

| ID | Nombre | Arquetipo C++ | Base + Módulos | Estilo de Combate y Fases | Niveles |
|---|---|---|---|---|---|
| `ENM_NEW_23` | **Dark Side Acolyte — Shadow Blade** | `DarkAcolyte` | MetaHuman/Manny + **Máscara Acólito** + Túnica Chaos Cloth | Sable carmesí rápido, paso sombrío (dash corto) y Force Push defensivo; duelos tácticos de postura 1v1 o 2v1. | 6, 8, 9, 10 |
| `ENM_NEW_24` | **Dark Side Acolyte — Force Weaver** | `DarkAcolyte` | MetaHuman/Quinn + **Máscara Ritual** + MI Púrpura Oscuro | Lanza Force Slow, levita rocas del entorno hacia el jugador y cura/potencia postura de aliados cercanos. | 7, 8, 9, 10 |
| `ENM_NEW_25` | **Inquisitor Vaelor — The Twin-Arc** | `Inquisitor` | Manny + **Casco Inquisidor A** + Hombreras + Sable Doble Giratorio | Jefe de Nivel (2 fases: 100%–50% sable doble + lanzamientos bumerán; <50% asaltos aéreos giratorios y combos de 4 golpes). | 4 (encuentro), 7 (jefe) |
| `ENM_NEW_26` | **Inquisitor Nyx — The Duelist** | `Inquisitor` | MetaHuman/Quinn + **Casco Inquisidor B** + Capa Chaos Cloth | Jefe de Nivel estilo Makashi/Dual-Wield; fintas veloces, contraataques tras bloqueo y granadas sónicas cegadoras (2 fases). | 6 (jefe), 9 (duelo) |
| `ENM_NEW_27` | **Lord Malakor — Warden of the Vault** | `MultiPhaseBoss` | MetaHuman/Manny + **Casco Coronado Único** + Armadura Sith + Sable Cruzado | **Jefe Final Multi-Fase (3 Fases: 100% / 66% / 33% HP):** F1 Esgrima Pesada Crossguard; F2 Telequinesis de columnas + Force Slam; F3 Tormenta Oscura con Arena fracturada y clímax de choque de sables. | 10 (Jefe Final) |
| `ENM_NEW_28` | **Dreadnought Siege Walker MK-IV** | `MultiPhaseBoss` | **Tripo Boss Único #5** (`SK_Boss_SiegeWalker`) | **Jefe Mecánico Multi-Fase (3 Fases: 100% / 66% / 33% HP):** F1 Fuego de cañones + despliegue de Probe Droids; F2 Arrancar blindaje de patas con Force Pull; F3 Núcleo térmico expuesto + ondas de choque. | 8 (Jefe de Fortaleza) |

### 3.7 Nuevas Variantes Modulares de Expansión Planetaria — 0 Créditos Tripo Extra (12)

Todas las variantes siguientes reutilizan rigs existentes (`SKM_Manny`, `SKM_Quinn`, `SK_Stormtrooper`, `SK_ScoutTrooper`, `SK_PurgeTrooper`, `SK_Droid_AssassinBX`, `SK_Droid_ProbeViper`, `SK_Droid_HeavyDT`), sockets modulares y `Material Instances` PBR propios para enriquecer los 10 planetas a coste **0 cr** en Tripo AI.

| ID | Nombre | Arquetipo C++ (`EEnemyArchetype`) | Base + Módulos (0 cr Tripo Extra) | Armamento / Mecánica Clave | Niveles |
|---|---|---|---|---|---|
| `ENM_NEW_29` | **Imperial Shadow Sniper** | `Sniper` | `SKM_Quinn` + Casco Sniper + Capa Camo + MI Negro Mate | Rifle DLT-20A con mira sigilosa; se reposiciona tras cada disparo desde alturas. | 3, 5, 7, 9, 10 |
| `ENM_NEW_30` | **Coruscant Shock Trooper** | `RangedCover` | `SK_Stormtrooper` + Hombrera Ligera + MI Carmesí Shock | Carabina E-11D de ráfaga rápida; cobertura urbana agresiva en Coruscant y fortalezas. | 1, 2, 5, 8 |
| `ENM_NEW_31` | **Purge Electro-Blade Duelist** | `ElectroStaff` | `SK_PurgeTrooper` + Hombrera Élite + MI Dorado Purga + Doble Hoja | Dual-wield vibro-plasma veloz; cadenas de parry exigentes y contraataques cortantes. | 5, 6, 8, 9, 10 |
| `ENM_NEW_32` | **Arctic Snow-Scout Flanker** | `MeleeFlanker` | `SK_ScoutTrooper` + Hombrera Ligera + MI Nieve Escarcha | Vibro-cuchillo rápido; flanqueo silencioso en biomas glaciales y cañones nevados. | 2, 4, 7 |
| `ENM_NEW_33` | **Imperial Shield-Captain** | `RiotShield` | `SKM_Manny` (1.06x) + Casco Riot + Capa Comandante + Escudo + Electro-Bastón | Escudo pesado de mando con aura de postura; exige Force Pull para desarmar o flanqueo. | 3, 5, 7, 9, 10 |
| `ENM_NEW_34` | **Heavy Mortar/Flak Trooper** | `RangedCover` | `SKM_Manny` (1.05x) + Casco Asalto + Hombreras Pesadas + PLX + MI Ámbar | Fuego parabólico de área y cohetes flak; proyectiles devolvibles con Force Push. | 4, 6, 8, 9 |
| `ENM_NEW_35` | **BX-Commando Sniper Droid** | `AssassinDroid` | Kitbash `SK_Droid_AssassinBX` + Rifle DLT-20A + MI Pizarra | Francotirador acrobático que cambia de cubierta mediante saltos de pared. | 4, 6, 8, 9, 10 |
| `ENM_NEW_36` | **Viper-S Cryo Probe Droid** | `ProbeDroid` | Kitbash `SK_Droid_ProbeViper` (1.1x) + MI Hielo Azul | Rayos criogénicos que ralentizan movimiento/postura; lanzable con Force Push al fallar. | 2, 5, 7, 8 |
| `ENM_NEW_37` | **Syndicate Stim-Berserker** | `MeleeFlanker` | `SKM_Manny` (1.09x) + Casco Pesado + Doble Hoja + MI Óxido/Verde | Aceleración por estimulantes; carga frontal implacable castigable con Parry o Force Slow. | 2, 3, 4, 6, 8 |
| `ENM_NEW_38` | **Moraband Sith Marauder** | `DarkAcolyte` | `SKM_Manny` (1.05x) + Máscara Oscura + Túnica Chaos Cloth + Doble Sable | Esgrima frenética del Lado Oscuro; saltos agresivos y choques de sable de alta postura. | 6, 8, 9, 10 |
| `ENM_NEW_39` | **Tython Ancient Sentinel Construct** | `HeavyDroid` | Kitbash `SK_Droid_HeavyDT` (1.15x) + Electro-Pica + Escudo + MI Piedra/Oro | Guardián ancestral de ruinas; golpes sísmicos lentos y gran blindaje frontal. | 3, 6, 9, 10 |
| `ENM_NEW_40` | **Grand Inquisitor Echo** | `Inquisitor` | `SKM_Manny` (1.06x) + Casco Inquisidor + Capa Malakor + Sable Twin-Arc + MI Espectral | **Jefe/Élite Eco (3 Fases: 66% / 33% HP):** proyección oscura con lanzamientos bumerán y duelos aéreos. | 8, 10 |

---

## 4. Resumen Cuantitativo y Cobertura de Arquetipos

- **Assets Existentes Inventariados y Conservados:** 9 personajes/enemigos + 4 sables + 2 naves + 3 entornos hero + 34 módulos Sci-Fi + 5 audios SFX + 18 animaciones (`Animaciones AAA`) + librerías de texturas 4K y referencias visuales.
- **Total de Enemigos en Catálogo:** **45** (**5 Existentes** + **40 Nuevos**, incluyendo **12 variantes modulares de expansión a 0 cr Tripo extra**).
- **Enemigos Humanos Nuevos Generados desde Cero en Tripo:** **0** (100% cumplimiento de la Regla de Oro Modular).
- **Sincronización con Datos y Código:** Todas las entradas están serializadas con parámetros exactos de HP, Postura, Velocidad, Behavior Tree, EQS, Sockets y rutas UE 5.9 en [`Data/Enemies_Catalog.json`](../Data/Enemies_Catalog.json).
