# 04 — Plan Maestro de Presupuesto Tripo AI (Tope Exacto 2,945 Créditos) y Colisiones UE 5.9

> **Proyecto:** Star Wars AAA — Unreal Engine 5.9 (`StarWarsUE59`)  
> **Responsable:** Subagente 2 — 3D Asset & Tripo Manager  
> **Tope Máximo Irrebasable:** **2,945 Créditos Exactos de Tripo AI** (Asignación Exacta: **2,420 cr** producción + **480 cr** reserva de contingencia + **45 cr** micro-buffer de pulido/verificación hero = **2,945 cr**).

---

## 1. Resumen Ejecutivo del Presupuesto (Cuadre Exacto = 2,945 cr)

| # | Categoría | Ítems Tripo | Créditos Asignados | % del Total | Multiplicador en Juego (Vía MI / Modular) |
|---|---|---:|---:|---:|---|
| 1 | Empuñaduras de Sable Láser | 4 | **200 cr** | 6.8% | + 4 existentes = 8 empuñaduras / 4 posturas |
| 2 | Droides Base | 3 | **240 cr** | 8.1% | 8 tipos de droides/constructos enemigos (escala + MI + sockets) |
| 3 | Monturas (Biológica + Speeder) | 2 | **280 cr** | 9.5% | 6 variantes visuales por bioma vía MI |
| 4 | Cascos, Escudos, Jetpacks y Armas Modulares | 13 | **650 cr** | 22.1% | 30+ enemigos humanos únicos sobre Manny/Quinn (incl. 12 variantes nuevas a **0 cr**) |
| 5 | Nave del Protagonista (Exterior + Interior Hub) | 4 | **280 cr** | 9.5% | Hub completo entre los 10 planetas |
| 6 | Criaturas y Jefes Únicos | 5 | **350 cr** | 11.9% | 5 tipos de fauna/bestias + 1 Jefe Mecánico |
| 7 | Reliquias, Holocrones y Props Hero | 9 | **420 cr** | 14.3% | Props narrativos en los 10 actos/niveles |
| 8 | Reserva de Contingencia (QA / Re-rolls) | — | **480 cr** | 16.3% | Margen de seguridad para reintentos HD |
| 9 | Micro-Buffer de Pulido / Verificación Hero | — | **45 cr** | 1.5% | Ajuste/re-texturado puntual final de pieza hero |
| | **TOTAL GENERAL** | **40** | **2,945 cr** | **100.0%** | **0 cr en las 12 variantes modulares, terrenos, rocas o cuerpos humanos completos** |

---

## 2. Desglose Ítem por Ítem (Exacto = 2,945 Créditos)

> **Convención de coste Tripo AI:** Borrador inicial (`Draft`: 10–15 cr) obligatorio para validar silueta y proporciones antes de promover a geometría/textura `HD + PBR 4K` (30–40 cr) y `Retopo/Auto-Rig` opcional (10–35 cr).

### 2.1 Empuñaduras de Sable Láser — Subtotal: **200 cr**
*(Las 4 empuñaduras existentes `lightsaber1.glb`, `lightsaber2.glb`, `lightsaber3.glb`, `saber_hjun.glb` se conservan a coste 0 cr).*

| Código | Asset | Destino UE 5.9 | Borrador | HD + PBR 4K | Total |
|---|---|---|---:|---:|---:|
| `TRP_SBR_01` | Empuñadura Padawan Modular (Single / Double-Bladed) | `/Game/TripoAssets/Lightsabers/SM_Saber_PadawanModular` | 15 cr | 35 cr | **50 cr** |
| `TRP_SBR_02` | Empuñadura Crossguard Antigua (Postura Pesada / Malakor) | `/Game/TripoAssets/Lightsabers/SM_Saber_CrossguardAncient` | 15 cr | 35 cr | **50 cr** |
| `TRP_SBR_03` | Empuñadura Inquisidor Doble Aro Giratorio (`Vaelor`) | `/Game/TripoAssets/Lightsabers/SM_Saber_InquisitorTwinArc` | 15 cr | 35 cr | **50 cr** |
| `TRP_SBR_04` | Empuñadura Curva Makashi (`Nyx` / Dual-Wield) | `/Game/TripoAssets/Lightsabers/SM_Saber_DuelistCurved` | 15 cr | 35 cr | **50 cr** |
| | **Subtotal Empuñaduras** | | **60 cr** | **140 cr** | **200 cr** |

### 2.2 Droides Base — Subtotal: **240 cr**

| Código | Asset | Destino UE 5.9 | Borrador | HD + PBR | Retopo/Rig | Total |
|---|---|---|---:|---:|---:|---:|
| `TRP_DRD_01` | Viper-X Recon Probe Droid (+ variante Seeker 0.55x MI) | `/Game/TripoAssets/Droids/SK_Droid_ProbeViper` | 15 cr | 40 cr | 15 cr | **70 cr** |
| `TRP_DRD_02` | BX-Viper Assassin Droid (esbelto doble hoja) | `/Game/TripoAssets/Droids/SK_Droid_AssassinBX` | 15 cr | 40 cr | 25 cr | **80 cr** |
| `TRP_DRD_03` | DT-Heavy Suppression Droid (+ kitbash KX-9 Security) | `/Game/TripoAssets/Droids/SK_Droid_HeavyDT` | 15 cr | 40 cr | 35 cr | **90 cr** |
| | **Subtotal Droides Base** | | **45 cr** | **120 cr** | **75 cr** | **240 cr** |

### 2.3 Monturas — Subtotal: **280 cr**

| Código | Asset | Destino UE 5.9 | Borrador | HD + PBR | Silla/Retopo/Rig | Total |
|---|---|---|---:|---:|---:|---:|
| `TRP_MNT_01` | Montura Biológica — Corredor Krayt-Stalker (Cañones/Selvas/Glaciares) | `/Game/TripoAssets/Mounts/SK_Mount_BioRunner` | 15 cr | 40 cr | 85 cr | **140 cr** |
| `TRP_MNT_02` | Montura Speeder Repulsor 74-X Outrider (Desiertos/Llanuras) | `/Game/TripoAssets/Mounts/SK_Mount_RepulsorSpeeder` | 15 cr | 40 cr | 85 cr | **140 cr** |
| | **Subtotal Monturas** | | **30 cr** | **80 cr** | **170 cr** | **280 cr** |

### 2.4 Cascos, Escudos, Jetpacks y Armas Modulares — Subtotal: **650 cr**
*(Se acoplan por sockets a `SKM_Manny`, `SKM_Quinn` y `MetaHuman` — 0 cuerpos humanos completos en Tripo).*

| Código | Asset Modular | Socket UE 5.9 | Borrador | HD + PBR | Total |
|---|---|---|---:|---:|---:|
| `TRP_MOD_01` | Casco Recon Sniper con Visor Telescópico | `head_helmet` | 15 cr | 35 cr | **50 cr** |
| `TRP_MOD_02` | Casco Riot / Sellado Antidisturbios y Jetpack | `head_helmet` | 15 cr | 35 cr | **50 cr** |
| `TRP_MOD_03` | Casco Bounty Hunter T-Visor (Sindicato) | `head_helmet` | 15 cr | 35 cr | **50 cr** |
| `TRP_MOD_04` | Casco Inquisidor Vaelor (Angular Imperial) | `head_helmet` | 15 cr | 35 cr | **50 cr** |
| `TRP_MOD_05` | Casco Inquisidora Nyx + Máscara Ritual Acólito (2-en-1) | `head_helmet` | 15 cr | 35 cr | **50 cr** |
| `TRP_MOD_06` | Casco Coronado Sith Lord Malakor (Jefe Final) | `head_helmet` | 15 cr | 35 cr | **50 cr** |
| `TRP_MOD_07` | Escudo Antidisturbios Imperial (con ventana emisiva) | `hand_l_offhand` | 15 cr | 35 cr | **50 cr** |
| `TRP_MOD_08` | Jetpack Imperial / Cazarrecompensas Dual-Thruster | `spine_03_backpack` | 15 cr | 35 cr | **50 cr** |
| `TRP_MOD_09` | Kit Hombreras Modulares (Ligera, Pesada y Comandante) | `clavicle_l/r_pauldron` | 15 cr | 35 cr | **50 cr** |
| `TRP_MOD_10` | Rifle Francotirador DLT-20A / Desintegrador | `hand_r_weapon` | 15 cr | 35 cr | **50 cr** |
| `TRP_MOD_11` | Electro-Pica Purge Trooper + Bastón Doble | `hand_r_weapon` | 15 cr | 35 cr | **50 cr** |
| `TRP_MOD_12` | Bláster Rotatorio Pesado Z-6 (Gunner & DT-Heavy) | `hand_r_weapon` | 15 cr | 35 cr | **50 cr** |
| `TRP_MOD_13` | Lanzacohetes PLX + Lanzallamas (kitbash boquilla) | `hand_r_weapon` | 15 cr | 35 cr | **50 cr** |
| | **Subtotal Kit Modular (13 piezas)** | | **195 cr** | **455 cr** | **650 cr** |

### 2.5 Nave del Protagonista (*Aether Mantis*) — Subtotal: **280 cr**

| Código | Asset | Destino UE 5.9 | Borrador | HD + PBR | Retopo | Total |
|---|---|---|---:|---:|---:|---:|
| `TRP_SHP_01` | Casco Exterior Nave Hero (Nanite, ala asimétrica) | `/Game/TripoAssets/HeroShip/SM_HeroShip_Exterior` | 20 cr | 40 cr | 40 cr | **100 cr** |
| `TRP_SHP_02` | Consola de Navegación Holográfica + Asiento Piloto | `/Game/TripoAssets/HeroShip/SM_HeroShip_Holotable` | 15 cr | 35 cr | 20 cr | **70 cr** |
| `TRP_SHP_03` | Banco de Trabajo de Sable Láser | `/Game/TripoAssets/HeroShip/SM_HeroShip_Workbench` | 15 cr | 35 cr | 10 cr | **60 cr** |
| `TRP_SHP_04` | Rampa Hidráulica + Tren de Aterrizaje | `/Game/TripoAssets/HeroShip/SM_HeroShip_LandingRamp` | 15 cr | 35 cr | 0 cr | **50 cr** |
| | **Subtotal Nave del Protagonista** | | **65 cr** | **145 cr** | **70 cr** | **280 cr** |

### 2.6 Criaturas y Jefes Únicos — Subtotal: **350 cr**

| Código | Asset | Destino UE 5.9 | Borrador | HD + PBR | Auto-Rig | Total |
|---|---|---|---:|---:|---:|---:|
| `TRP_CRT_01` | Felucian Stalker Hound (+ Dune Sand-Ripper vía MI) | `/Game/TripoAssets/Creatures/SK_Creature_StalkerHound` | 15 cr | 40 cr | 15 cr | **70 cr** |
| `TRP_CRT_02` | Cryo-Wampa Glacial Ravager | `/Game/TripoAssets/Creatures/SK_Creature_GlacialRavager` | 15 cr | 40 cr | 15 cr | **70 cr** |
| `TRP_CRT_03` | Underworld Acid-Gorger | `/Game/TripoAssets/Creatures/SK_Creature_AcidGorger` | 15 cr | 40 cr | 15 cr | **70 cr** |
| `TRP_CRT_04` | Obsidian Armored Behemoth | `/Game/TripoAssets/Creatures/SK_Creature_ObsidianBehemoth` | 15 cr | 40 cr | 15 cr | **70 cr** |
| `TRP_CRT_05` | Dreadnought Siege Walker MK-IV (Jefe Mecánico) | `/Game/TripoAssets/Bosses/SK_Boss_SiegeWalkerMK4` | 15 cr | 40 cr | 15 cr | **70 cr** |
| | **Subtotal Criaturas y Jefes Únicos** | | **75 cr** | **200 cr** | **75 cr** | **350 cr** |

### 2.7 Reliquias, Holocrones y Props Hero — Subtotal: **420 cr**

| Código | Asset | Destino UE 5.9 | Borrador | HD + PBR | Total |
|---|---|---|---:|---:|---:|
| `TRP_PRP_01` | Holocrón Jedi Antiguo (cubo grabado emisivo) | `/Game/TripoAssets/PropsHero/SM_Relic_JediHolocron` | 10 cr | 35 cr | **45 cr** |
| `TRP_PRP_02` | Holocrón Sith Piramidal (cristal carmesí) | `/Game/TripoAssets/PropsHero/SM_Relic_SithHolocron` | 10 cr | 35 cr | **45 cr** |
| `TRP_PRP_03` | Altar / Pedestal de Archivo Jedi y Meditación | `/Game/TripoAssets/PropsHero/SM_Hero_MeditationAltar` | 15 cr | 35 cr | **50 cr** |
| `TRP_PRP_04` | Droide Compañero de Hombro (BD-Series) | `/Game/TripoAssets/PropsHero/SK_Companion_Droid` | 15 cr | 40 cr | **55 cr** |
| `TRP_PRP_05` | Cofre de Reliquia / Mejora de Sable | `/Game/TripoAssets/PropsHero/SM_Hero_RelicChest` | 10 cr | 35 cr | **45 cr** |
| `TRP_PRP_06` | Terminal de Hackeo Imperial / Puerta de Atajo | `/Game/TripoAssets/PropsHero/SM_Hero_ImperialTerminal` | 10 cr | 35 cr | **45 cr** |
| `TRP_PRP_07` | Cristal Kyber Hero en Pedestal | `/Game/TripoAssets/PropsHero/SM_Relic_KyberCluster` | 10 cr | 35 cr | **45 cr** |
| `TRP_PRP_08` | Estatua Monumental de Maestro Jedi Antiguo | `/Game/TripoAssets/PropsHero/SM_Hero_AncientJediStatue` | 15 cr | 35 cr | **50 cr** |
| `TRP_PRP_09` | Baliza de Aterrizaje / Anclaje de Cable de Ascensión | `/Game/TripoAssets/PropsHero/SM_Hero_GrappleAnchor` | 10 cr | 30 cr | **40 cr** |
| | **Subtotal Reliquias y Props Hero** | | **105 cr** | **315 cr** | **420 cr** |

### 2.8 Reserva de Contingencia y Micro-Buffer Hero — Subtotal: **525 cr**

| Partida | Propósito | Presupuesto |
|---|---|---:|
| Re-generación HD de seguridad | Hasta 8 reintentos de piezas críticas si falla topología/UV en inspección Blender/UE | **280 cr** |
| Buffer de Playtest QA | Hasta 4 piezas hero/modulares adicionales solicitadas tras pruebas de niveles 1–10 | **200 cr** |
| Micro-buffer de pulido / verificación hero | Re-exportación o pase de detalle puntual para pieza hero final (0 cr en las 12 variantes modulares `ENM_NEW_29..40`, terrenos, rocas o cuerpos humanos completos) | **45 cr** |
| **Subtotal Reserva + Micro-Buffer** | | **525 cr** |

> **Verificación Aritmética Exacta:** `200 + 240 + 280 + 650 + 280 + 350 + 420 = 2,420 cr` (producción) + `480 cr` (reserva) + `45 cr` (micro-buffer hero) = **2,945 cr exactos**. Las **12 variantes modulares nuevas (`ENM_NEW_29..40`)**, los terrenos, las rocas y los cuerpos humanos completos tienen coste **0 cr**.

---

## 3. Prompts Exactos de Concept Art Ortogonal (Pre-Tripo: Nano Banana / Poly / Generador de Imágenes)

**Regla de Pipeline:** Nunca alimentar a Tripo AI con texto puro ni con fotos con perspectiva extrema, fondos complejos o iluminación dramática. Generar primero un **concept art ortogonal/frontal limpio sobre fondo gris neutro `#808080` sin sombras proyectadas** y pasarlo a Image-to-3D en Tripo.

```text
[1. EMPUÑADURAS DE SABLE — Ej. TRP_SBR_02 Crossguard Antigua]
Orthographic front elevation view of a weathered ancient sci-fi crossguard lightsaber hilt, brushed gunmetal titanium, exposed bronze vents, dark leather grip wrap, symmetrical emitter shroud, centered vertical alignment, flat even studio lighting, solid neutral #808080 grey background, no blade, no glow, no floor shadow, 4K PBR game asset concept sheet, photorealistic hard-surface design.

[2. DROIDES BASE — Ej. TRP_DRD_02 BX-Viper Assassin Droid]
Strict orthographic front T-pose / A-pose view of a sleek bipedal sci-fi assassin droid, matte dark carbon armor plates, exposed hydraulic joints, sharp angular head with single amber optic sensor, symmetric silhouette, clean gaps between arms and torso for auto-rigging, even soft studio lighting, solid neutral #808080 grey background, no ground shadow, AAA game character turnaround sheet.

[3. MONTURA BIOLÓGICA — Ej. TRP_MNT_01 Corredor Krayt-Stalker]
Orthographic side-profile and front view reference of a rideable alien reptilian-avian mount creature, muscular legs, leathery desert-chitin plates, subtle weathered leather saddle straps on back, neutral standing pose with legs slightly apart, flat diffused studio lighting, solid neutral #808080 grey background, no environment, no shadows, AAA creature sculpt reference.

[4. MONTURA SPEEDER REPULSOR — Ej. TRP_MNT_02 Speeder 74-X]
Orthographic 3/4 front and strict side elevation of a rugged sci-fi repulsor speeder bike, twin front steering vanes, brushed durasteel chassis with weathered ochre paint stripes, exposed engine cowling, leather pilot seat, floating 30cm clear with no stand, flat studio lighting, solid neutral #808080 grey background, zero shadows, photorealistic AAA vehicle asset.

[5. CASCOS / ESCUDOS / JETPACKS MODULARES — Ej. TRP_MOD_04 Casco Inquisidor Vaelor]
Strict orthographic front view of an intimidating dark imperial inquisitor helmet, matte obsidian composite shell with angular crimson trim and narrow dark reflective visor, hollow neck opening at bottom for modular attachment, centered, flat even studio lighting, solid neutral #808080 grey background, no body, no neck, no shadow, 4K PBR prop reference.

[6. NAVE DEL PROTAGONISTA — Ej. TRP_SHP_01 Aether Mantis]
Orthographic top-down and strict front elevation of an original sci-fi light corvette starship, asymmetrical stabilizer wing, weathered white-grey hull plating with teal accent stripes, twin rear ion thrusters, retracted landing gear, sharp panel lines, flat even studio lighting, solid neutral #808080 grey background, no space background, no glow, AAA hard-surface spaceship model sheet.

[7. CRIATURAS Y JEFES ÚNICOS — Ej. TRP_CRT_04 Obsidian Armored Behemoth]
Strict orthographic front and 3/4 view of a massive quadruped armored alien beast, thick fractured obsidian carapace plates over dark sinewy hide, glowing magma-amber fissures only in tiny vents, neutral standing pose with clear leg separation, flat studio lighting, solid neutral #808080 grey background, no floor shadow, ZBrush AAA creature concept.

[8. RELIQUIAS / HOLOCRONES — Ej. TRP_PRP_01 Holocrón Jedi Antiguo]
Orthographic 3/4 front view of an intricate ancient Jedi cubic holocron artifact, brushed brass filigree lattice frame enclosing a translucent cyan crystal core, bevelled geometric corners, centered, flat studio lighting, solid neutral #808080 grey background, no bloom, no cast shadow, 4K hero prop concept art.
```

---

## 4. Reglas Estrictas de Ahorro de Créditos (Cero Desperdicio)

1. **Flujo Obligatorio Borrador → Validación → HD:** Ningún ítem se genera directamente en HD. Primero se genera en **Draft (10–15 cr)**; si la silueta, simetría o proporciones fallan, se ajusta el concept art antes de gastar los 30–40 cr de HD + PBR 4K.
2. **Prohibición Total de Terrenos, Rocas, Vegetación y Arquitectura Genérica en Tripo:**
   - **0 créditos** para montañas, rocas, acantilados, árboles, hierba, nieve, arena, ruinas genéricas o paredes base.
   - Todo el entorno fotorrealista proviene gratis de **Fab / Quixel Megascans** (Nanite + Nanite Tessellation/Displacement) y kits **CC0/CC-BY de Sketchfab** (junto con los 34 módulos Sci-Fi ya existentes en `C:\Proyectos\Jedi\public\models\environment\`).
3. **Prohibición Total de Cuerpos Humanos Completos o Fragmentados en Tripo:**
   - Nunca generar cabeza + torso + piernas por separado en Tripo para coserlos (evita costuras visibles y roturas de skinning).
   - El protagonista es **MetaHuman 4K/8K**; los enemigos humanos usan **Manny/Quinn/MetaHuman** con piezas modulares de la Sección 2.4.
4. **Multiplicación por Material Instances (MI) y Kitbashing en Modeling Mode UE 5.9:**
   - Cada droide, criatura, casco y armadura genera **3 a 5 variantes visuales** alterando color, desgaste, suciedad de bioma y emisivos vía `Material Instance` sin gastar un solo crédito adicional.
5. **Conservación Absoluta de Assets Existentes:**
   - `star_destroyer_aaa.glb`, `tie_fighter_aaa.glb`, `inquisitor_boss.glb`, `purge_trooper.glb`, `scout_trooper.glb`, `stormtrooper.dae`, `lightsaber1..3.glb`, `coruscant_hangar_facade.glb` y las 18 animaciones de `Animaciones AAA` se importan directamente (ahorro estimado: **> 1,200 créditos**).

---

## 5. Estándar de Colisiones Precisas en Unreal Engine 5.9

Para eliminar cualquier bug de atravesamiento (*clipping*) en combates, parkour y monturas, todos los assets importados (existentes y Tripo) cumplen estas reglas obligatorias configuradas automáticamente en `Tools/import_existing_assets.py`:

| Categoría de Asset | Tipo de Colisión UE 5.9 | Collision Preset | Regla de Comportamiento |
|---|---|---|---|
| **Arquitectura, Suelos, Muros, Fachadas, Puentes, Plataformas de Parkour** | `CTF_UseComplexAsSimple` (**Use Complex Collision As Simple**) | `BlockAll` | Precisión poligonal exacta para Foot IK, Wall-Run, ledges y trazados de sable. **Jamás** usar una caja envolvente gigante que tape puertas o huecos. |
| **Props Sólidos (Contenedores, Consolas, Columnas, Reliquias, Rocas Megascans)** | Convex Decomposition (`AutoConvexCollision` / cajas o cápsulas ajustadas al contorno real) | `BlockAll` | Bloquea jugador, enemigos, monturas y proyectiles sin paredes invisibles sobresalientes. |
| **Personajes, Enemigos y Monturas** | `UCapsuleComponent` ajustada + `PhysicsAsset` (cápsulas por hueso para hitboxes de sable y ragdoll) | `Pawn` / `EnemyPawn` | Bloquea sólidos/paredes; **atraviesa aliados** (`ECC_GameTraceChannel_Ally = Overlap`) para no atascar pasillos. |
| **Agua, Follaje Ligero, Arbustos, Vapor, Cortinas/Telas Chaos** | Sin bloqueo físico (`NoCollision` o `OverlapAllDynamic` para disparar VFX de salpicadura/movimiento) | `OverlapAllDynamic` | El jugador, enemigos y monturas **atraviesan limpiamente** agua poco profunda, hierba alta y follaje ligero activando ripples/partículas Niagara. |
| **Hoja de Sable Láser (Combat Trace)** | Sub-step `SphereTrace` / `BoxTrace` por fotograma (`AnimNotifyState_SaberTrace`) | Canal dedicado `ECC_GameTraceChannel_Saber` | Detecta enemigos (`PhysicsAsset`) y arquitectura (`BlockAll`) para chispas Niagara y Decals incandescentes sin *tunneling*. |
