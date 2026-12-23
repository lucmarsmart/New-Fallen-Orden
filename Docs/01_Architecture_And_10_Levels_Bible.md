# STAR WARS: ASH OF THE ARCHIVE — Arquitectura UE 5.9 y Biblia Completa de 10 Niveles

> **Proyecto:** `StarWarsUE59` (Módulo C++: `STARWARSUE59_API`)  
> **Motor:** Unreal Engine 5.9 (Nanite + Nanite Tessellation, Lumen GI/Reflections, Virtual Shadow Maps, World Partition, Motion Matching/GASP, MetaHuman 4K/8K, Niagara, MetaSounds + Quartz)  
> **Referente AAA:** *Star Wars Jedi: Survivor* — diseñado para superarlo en fluidez de combate, transiciones sin cortes, monturas biológicas + speeder repulsor de alta velocidad, iluminación narrativa con Lumen, variedad de 24+ arquetipos de enemigos y acceso directo a los 10 capítulos desde el menú principal.

---

## 1. Arquitectura Completa del Proyecto en Unreal Engine 5.9

### 1.1 Estructura de Carpetas del Proyecto (`c:\Proyectos\El juego definitivo`)

```text
c:\Proyectos\El juego definitivo\
├── StarWarsUE59.uproject                 # EngineAssociation "5.9", plugins AAA activos
├── Config\
│   ├── DefaultEngine.ini                 # Lumen GI/Refl, Nanite, VSM, Substrate, MetaSounds, EnhancedInput
│   ├── DefaultGame.ini                   # Mapas de inicio, rutas de packaging, AssetManager
│   ├── DefaultInput.ini                  # Enhanced Input Action/Mapping Contexts (OnFoot, Combat, BioMount, Speeder, UI)
│   └── DefaultScalability.ini            # Perfiles Epic/High/Cinematic (60 FPS target, TSR/DLSS)
├── Data\
│   ├── Levels_1_To_10.json               # Catálogo maestro de los 10 capítulos (desbloqueados 1-10)
│   ├── Enemies_Catalog.json              # Catálogo de enemigos existentes + 24+ variantes modulares
│   └── SkillTree_Data.json               # Nodos de las 3 ramas (Lightsaber, ForcePowers, Survival)
├── Docs\
│   ├── 01_Architecture_And_10_Levels_Bible.md
│   ├── 02_Mount_And_World_Progression.md
│   ├── 03_Existing_Assets_Inventory_And_20_Enemies_Catalog.md
│   ├── 04_Tripo_2900_Credit_Budget_Plan.md
│   ├── 05_MetaHuman_4K8K_Lookdev_And_Animation_Pipeline.md
│   ├── 06_Lumen_Nanite_Sequencer_VFX_And_Audio_Spec.md
│   ├── 07_UI_UX_MainMenu_ChapterSelector_And_Tutorial_Spec.md
│   └── 08_AAA_Audit_Vs_Jedi_Survivor.md
├── Source\
│   └── StarWarsUE59\
│       ├── StarWarsUE59.Build.cs
│       ├── StarWarsUE59.h / .cpp
│       ├── Core\                         # GameMode, GameState, PlayerController, Subsystems
│       ├── Animation\                    # JediAnimInstance, AnimNotifyState_SaberTrace
│       ├── Combat\                       # LightsaberCombatComponent, ForcePowersComponent
│       ├── Mounts\                       # StarWarsMountPawn, MountRiderComponent
│       ├── AI\                           # StarWarsEnemyBase, StarWarsAIController, EQS, BTTasks
│       ├── Progression\                  # SkillTreeComponent, StarWarsSaveGame
│       ├── VFX\                          # LightsaberVFXComponent
│       ├── Audio\                        # DynamicMusicAndSaberAudioComponent
│       └── UI\                           # StarWarsGameInstance, MainMenuWidget, ChapterSelectorWidget, DiegeticTutorialWidget, MinimalHUDWidget
├── Tools\
│   └── import_existing_assets.py         # Importación automatizada UE 5.9 desde proyectos previos
└── Content\
    ├── ImportedAssets\                   # Modelos migrados desde C:\Proyectos\Jedi y C:\Proyectos\Animaciones AAA
    ├── Characters\
    │   ├── Hero_KaelenVarr\              # MetaHuman 4K/8K, Groom, ML Deformer, Chaos Cloth, GASP Motion Matching
    │   ├── Droid_K4L\                    # Droide compañero (Mapa holográfico, hackeo, estimulantes)
    │   ├── Enemies\                      # Cuerpos base modulares + kits de cascos/armaduras/armas + BTs
    │   └── Bosses\                       # Inquisidores, Bestias Apex, Lord Malakor
    ├── Mounts\
    │   ├── Biological\                   # Korrak, Vexar, Boreal, Siltback (Control Rig + Terrain IK)
    │   └── Repulsor\                     # Valkyrie-7 Speeder (Raycast Hover Physics + Niagara Dust/Heat)
    ├── Weapons\Lightsabers\              # Empuñaduras modulares, cristales Kyber, Niagara Blade & Decals
    ├── Environments\                     # Kits modulares Megascans/Nanite por planeta (P01..P10)
    ├── Cinematics\                       # Level Sequences (LS_L01_Intro .. LS_L10_Finale) con Cine Camera
    ├── Audio\                            # MetaSounds (MS_LightsaberHum, MS_ForceDistortion), Quartz Clocks, SFX CC0, Voces
    ├── VFX\                              # Sistemas Niagara (Chispas, Decals, Fuego, Polvo, Fuerza)
    ├── UI\                               # CommonUI / UMG Blueprints, iconos dinámicos KBM/Gamepad, Mapa 3D
    └── Maps\
        ├── L00_MainMenu_Sanctuary.umap   # Menú Principal en tiempo real (Kaelen meditando frente a la nave)
        ├── L01_Bracca_Scrapyard.umap
        ├── L02_Bogano_SunkenSpire.umap
        ├── L03_Felucia_BiolumeCanopy.umap
        ├── L04_Lothal_ImperialFoundry.umap
        ├── L05_Tatooine_DuneSeaChase.umap
        ├── L06_Ilum_ShatteredGlacier.umap
        ├── L07_Dathomir_BloodCanyon.umap
        ├── L08_Corellia_OrbitalDrydock.umap
        ├── L09_Moraband_SithCatacombs.umap
        └── L10_Tython_KyberCitadel.umap
```

### 1.2 World Partition, HLODs y Data Layers en UE 5.9

Todos los mapas de campaña (`L01` a `L10`) operan bajo **World Partition** con streaming espacial determinista para eliminar pantallas de carga internas y evitar el *traversal stutter* que afectó a *Jedi: Survivor*:

| Parámetro World Partition | Niveles Lineales / Interiores (`L01, L02, L04, L08, L09`) | Niveles Amplios con Monturas (`L03, L05, L06, L07, L10`) |
|---|---|---|
| **Runtime Grid `MainGrid` Cell Size** | `12800 cm` (128 m) | `25600 cm` (256 m) |
| **MainGrid Loading Range** | `25600 cm` (256 m) | `51200 cm` (512 m) |
| **Runtime Grid `MountVistaGrid` (Speeder/Cañón)** | No activo | Cell `51200 cm`, Loading Range `120000 cm` (1.2 km) |
| **HLOD Layer 0 (Instanced / Nanite Proxy)** | Activado (`HLOD_NaniteApprox`, 300 m+) | Activado (`HLOD_NaniteApprox`, 500 m+) |
| **HLOD Layer 1 (Merged Landscape/Vista)** | 800 m+ | 1500 m+ (horizonte planetario sin pop-in) |
| **PSO Precaching** | Pre-compilación en `L00_MainMenu` + warm-up durante Sequencer intro | Pre-compilación + streaming anticipado por *Streaming Sources* en Speeder |

**Arquitectura Estándar de Data Layers (obligatoria en los 10 mapas):**
1. `DL_Geo_Base` *(Activated)*: Arquitectura Nanite principal, terreno, colisiones `Use Complex Collision As Simple`.
2. `DL_Lighting_Narrative` *(Activated)*: Luces direccionales, Volumetric Fog, cristales Kyber emisivos y balizas de guiado Lumen.
3. `DL_Encounters_PhaseA` / `DL_Encounters_PhaseB` *(Loaded/Activated dinámicamente)*: Patrullas, torretas y escuadrones por sector para mantener presupuesto de CPU IA (< 2.5 ms).
4. `DL_Mount_Zone` *(Activated en sectores de montura)*: Rampas, obstáculos destructibles Chaos, puntos de invocación y *Spline Guides* de persecución.
5. `DL_Cinematic_Intro` / `DL_Cinematic_Boss` *(Loaded bajo demanda)*: Cine Cameras, luces de relleno de rostro MetaHuman (rim/key lights) y props temporales de Sequencer.
6. `DL_Boss_Arena_State1` / `DL_Boss_Arena_State2` *(Swapped en cambio de fase de Jefe)*: Destrucción de columnas, colapso de suelo o apertura de compuertas sin congelar el framerate.

### 1.3 Arquitectura de Clases Core y Subsystems (`STARWARSUE59_API`)

- **`UStarWarsGameInstance`** (`Source/StarWarsUE59/UI/StarWarsGameInstance.h/.cpp`):
  - Fuente única de verdad del catálogo de los 10 capítulos (`TArray<FChapterLevelData>`) sincronizado con `Data/Levels_1_To_10.json`.
  - Mantiene **`bAlwaysUnlocked = true`** en los 10 niveles para que `LoadChapterDirectly(int32 ChapterNumber)` cargue instantáneamente cualquier capítulo (`1..10`) con su `InitialLoadout`, `UnlockedAbilities`, `SpawnTag` y `DefaultMountType`.
  - Gestiona `UStarWarsSaveGame`, detección automática de dispositivo de entrada (`EInputDeviceType::KeyboardMouse` vs `Gamepad`) y persistencia de progreso del Árbol de Habilidades.
- **`AStarWarsGameModeBase`** (`Source/StarWarsUE59/Core/`):
  - Lee el capítulo activo desde `UStarWarsGameInstance`, spawnea a **Kaelen Varr** en el `PlayerStart` con el `SpawnTag` del capítulo, aplica el `InitialLoadout` (si se saltó directamente desde el Selector) y dispara la secuencia de apertura en Sequencer (`LS_LXX_Intro`) sin pantalla negra.
  - Administra los **Puntos de Meditación** (checkpoints que restauran salud/estimulantes, permiten invertir Puntos de Habilidad y recargan enemigos menores).
- **Subsystems de Juego (UE 5.9):**
  1. `UChapterFlowSubsystem` (`UWorldSubsystem`): Orquesta la progresión de salas/encuentros, activa/desactiva `Data Layers`, dispara diálogos contextuales de `K4-L` y controla la transición al siguiente nivel al derrotar al Jefe.
  2. `UNarrativeStateSubsystem` (`UGameInstanceSubsystem`): Registra decisiones, holocrones recuperados, ecos de la Fuerza escaneados y estado del Archivo Kyber (0% a 100%).
  3. `UWorldMountSubsystem` (`UWorldSubsystem`): Registra balizas de invocación de monturas, gestiona la transición de cámara y streaming anticipado (`UWorldPartitionStreamingSourceComponent`) cuando el jugador monta el Speeder a alta velocidad.
  4. `UCombatDirectorSubsystem` (`UWorldSubsystem`): Sistema de **Attack Tokens** (máximo 2 atacantes cuerpo a cuerpo simultáneos y 3 tiradores en ventana activa, escalable por dificultad) para combate táctico justo y legible como *Jedi: Survivor*, evitando ataques injustos fuera de cámara.

---

## 2. Arco Narrativo Maestro: *Star Wars: Ash of the Archive*

### 2.1 Premisa y Protagonista
Cinco años después de la Orden 66, el Imperio Galáctico ha iniciado la **Operación Ceniza Silenciosa**: localizar y destruir los diez nodos encriptados del **Archivo Kyber de Tython**, una red descentralizada que contiene las coordenadas de niños sensibles a la Fuerza y tratados perdidos de esgrima Jedi.

- **Protagonista — Kaelen Varr (MetaHuman 4K/8K):** Padawan superviviente de 21 años, aprendiz del Maestro Archivista Orin Tahl. Escondido como desguazador en Bracca, conserva el sable dañado de su maestro y una **Llave-Holocrón Fragmentada**. Su arco va de la culpa del superviviente y la improvisación defensiva hasta convertirse en un Caballero Jedi capaz de dominar las 4 posturas de sable y proteger el futuro de la Orden.
- **Compañero — K4-L ("Kal"):** Droide táctico de reconocimiento modificado. Se acopla a la espalda de Kaelen, proyecta el Mapa Holográfico 3D interactivo, hackea terminales imperiales, escanea reliquias y dispensa cápsulas estimulantes (`Stim Canisters`).
- **Antagonista Principal — Lord Malakor (El Inquisidor Archivista):** Antiguo Caballero Jedi de los Bibliotecarios del Templo que se quebró bajo tortura y ahora dirige la división de caza de reliquias de la Inquisición. Usa un sable de guarda cruzada inestable (rojo agrietado) y conoce las debilidades emocionales de Kaelen.
- **Antagonista Secundaria — La Décima Hermana (Veyra Korr):** Inquisidora ágil con doble hoja giratoria que persigue a Kaelen durante la primera mitad de la campaña (Niveles 1 a 5).
- **Aliada y Piloto — Sera Vance:** Contrabandista y antigua ingeniera de astilleros de Corellia, capitana de la corbeta ligera **`Aegis-9`** (la nave hub que aparece en tiempo real en el Menú Principal y transporta a Kaelen entre los 10 planetas).

### 2.2 Tabla Maestra de los 10 Niveles (Orden Cronológico)

| # | Mapa (`MapPath`) | Planeta | Bioma | Montura | Postura / Poder Desbloqueado | Jefe de Nivel |
|---|---|---|---|---|---|---|
| **01** | `/Game/Maps/L01_Bracca_Scrapyard` | **Bracca** | Cementerio Industrial de Naves / Lluvia Ácida | Ninguna (On-Foot + Tutorial) | Postura `Single` + `Force Push` | **Sargento-Comandante Drax** (Purge Trooper Electro-Pica) |
| **02** | `/Game/Maps/L02_Bogano_SunkenSpire` | **Bogano** | Mesetas Rocosas / Ruinas Zeffo-Jedi Sumergidas | `BiologicalCreature` (**Korrak**) | `Force Pull` + Wall-Run Avanzado | **Guardián Constructo MK-IV** (Droide Antiguo de Templo) |
| **03** | `/Game/Maps/L03_Felucia_BiolumeCanopy` | **Felucia** | Selva Bioluminiscente / Hongos Gigantes | `BiologicalCreature` (**Vexar**) | Postura `Double-Bladed` | **Apex Rancor-Fúngico "Maw-Spore"** |
| **04** | `/Game/Maps/L04_Lothal_ImperialFoundry` | **Lothal** | Estepa Industrial / Fundición Imperial | `RepulsorSpeeder` (**Valkyrie-7**) | `Force Slow / Stasis` | **AT-ST Experimental "Ironclad-9"** + Escolta |
| **05** | `/Game/Maps/L05_Tatooine_DuneSeaChase` | **Tatooine** | Mar de Dunas / Cañones de Arenisca | `RepulsorSpeeder` (**Valkyrie-7**) | Postura `Dual-Wield` | **La Décima Hermana (Veyra Korr)** (Duelo Final) |
| **06** | `/Game/Maps/L06_Ilum_ShatteredGlacier` | **Ilum** | Glaciar Fracturado / Cavernas Kyber | `BiologicalCreature` (**Boreal**) | `Force Slam` + Cristal Kyber Nuevo | **Wampa Alfa Blindada "Kryo-Fang"** |
| **07** | `/Game/Maps/L07_Dathomir_BloodCanyon` | **Dathomir** | Cañones Carmesí / Pantanos de Niebla | `BiologicalCreature` (**Siltback**) | Postura `Crossguard` | **Acólito Oscuro Vaelis** (Invocador de Hermanos de la Noche) |
| **08** | `/Game/Maps/L08_Corellia_OrbitalDrydock` | **Corellia** | Dique Seco Orbital / Astilleros en Gravedad Parcial | `RepulsorSpeeder` (**Valkyrie-7** en pista exterior) | `Force Dash` aéreo + Empuje Cargado | **Cazarrecompensas Krall-09 y Escuadrón Asesino** |
| **09** | `/Game/Maps/L09_Moraband_SithCatacombs` | **Moraband** | Desierto de Obsidiana / Catacumbas Sith | Ninguna (Pruebas de la Fuerza) | Maestría de Cambio de Postura en Combo | **Espectro de Darth Velor** (Prueba Mental de la Fuerza) |
| **10** | `/Game/Maps/L10_Tython_KyberCitadel` | **Tython** | Montañas Místicas / Ciudadela Kyber en Tormenta | `Both` (**Korrak** + **Valkyrie-7** en asalto) | Todas las Posturas y Poderes al 100% | **Lord Malakor** (3 Fases Cinematográficas) |

---

## 3. Biblia Detallada de los 10 Actos / Niveles (Niveles 1 a 5)

---

### NIVEL 01 — BRACCA: CENIZAS DEL DESGUACE
- **MapPath:** `/Game/Maps/L01_Bracca_Scrapyard`
- **Planeta / Bioma:** Bracca — Cementerio orbital de Destructores Venator bajo lluvia ácida nocturna y chispas de sopletes industriales.
- **Justificación Narrativa y Avance de Trama:** Kaelen vive oculto cortando cascos de viejas naves de la República. Cuando un escuadrón de la Inquisición detecta una fluctuación de energía proveniente de la Llave-Holocrón oculta en su taller, Kaelen se ve obligado a encender su sable por primera vez en cinco años para salvar a su droide `K4-L` y escapar en la corbeta `Aegis-9` de Sera Vance, obteniendo las coordenadas del primer nodo en Bogano.

#### Cinemática Inicial en Sequencer (`LS_L01_Intro` — Tiempo Real, 95 seg)
- **Plano 1 (Lente 50mm, f/2.0, DoF superficial):** Primer plano del rostro MetaHuman de Kaelen bajo la lluvia; gotas reales corren por la piel húmeda (`Wetness=0.85`), chispas anaranjadas de soldadura iluminan su ojo izquierdo y cicatriz en la ceja.
- **Plano 2 (Lente 35mm, grúa descendente):** Plano general de la quilla de un Venator partido en dos; `K4-L` pita con alarma roja proyectando un pulso holográfico que delata la llegada de una lanzadera Lambda imperial atravesando las nubes volumétricas.
- **Plano 3 (Lente 85mm -> transición continua a 35mm al hombro):** La Décima Hermana desciende de la rampa ordenando *«Registren el sector 4. El Jedi está aquí»*. Kaelen sujeta la empuñadura envuelta en tela mojada. Sin corte negro, la Cine Camera se desliza detrás de su hombro derecho y cede el control exacto al jugador (`PlayBlend = 0.6s`).
- **Diálogo clave:**
  - *K4-L:* (Trino de alerta)
  - *Kaelen:* «Lo sé, Kal. Cinco años escondidos y se acabó el tiempo. Quédate detrás de mí.»

#### Distribución de Enemigos por Sala / Encuentro
1. **Sala 1 — Pasarela de Sopletes (Tutorial Combate/Parry):** `2x ScoutTrooper_MeleeFlanker`, `1x Stormtrooper_RangedCover`. Tutorial diegético de ataque ligero, bloqueo y **Parry Perfecto** (con pausa táctica suave en el primer golpe).
2. **Sala 2 — Hangar de Chatarrería (Tutorial Fuerza):** `3x Stormtrooper_RangedCover` en pasarela elevada + `1x ImperialSniper_Elevated` + `1x ProbeDroid_Recon`. Kaelen desbloquea **`Force Push`** para derribar un puente de contención y lanzar enemigos al vacío.
3. **Sala 3 — Cubierta del Reactor Venator:** `2x RiotShield_Trooper` (bloquean ataques frontales; requieren `Force Push` o ataque pesado), `2x Stormtrooper_RangedCover`, `1x Jetpack_Trooper` que flanquea desde arriba.
4. **Sala 4 — Plataforma de Aterrizaje `Aegis-9` (Arena de Jefe):** Escuadra previa de `2x ScoutTrooper_MeleeFlanker` + **Jefe de Nivel**.

#### Rutas de Parkour, Iluminación Narrativa Lumen y Monturas
- **Parkour:** Escalada sobre placas amarillas desgastadas del casco Venator -> primer **Wall-Run** en pared metálica inclinada con rejillas iluminadas -> salto a tirolesa de cable de grúa (deslizamiento con chispas) -> caída controlada sobre tren de carga en movimiento.
- **Iluminación Narrativa Lumen:** Cielo frío azul-grisáceo y reflectores rojos imperiales marcan patrullas y peligro. Las rutas seguras de parkour se guían mediante **balizas industriales ámbar cálido**, vapor iluminado desde abajo y destellos turquesa del visor de `K4-L`.
- **Monturas:** Ninguna en Nivel 1 (enfoque 100% en dominar movimiento base, parkour, sable `Single` y `Force Push`).

#### Jefe de Nivel: Sargento-Comandante Drax (Purge Trooper Electro-Pica — `MultiPhaseBoss`)
- **Fase 1 (100%–66% HP):** Estocadas largas con electro-pica bloqueables + barrido giratorio (Parry en el 2º giro rompe su guardia).
- **Fase 2 (66%–33% HP):** Sobrecarga eléctrica en la pica; ataques rojos imbloqueables (requieren esquiva corta con i-frames) y salto con onda de choque.
- **Fase 3 (33%–0% HP):** Llama a `2x ProbeDroid_Recon` de apoyo y encadena combo de 4 golpes rápidos; al romper su barra de postura, Kaelen ejecuta finisher con Root Motion que corta la pica y lo lanza contra las cajas mientras Sera Vance abre la rampa de la `Aegis-9`.

#### Secretos, Reliquias y Holocrones
- **1 Holocrón de Datos:** *Diario del Desguazador* (en tubería oculta tras pared destructible con `Force Push`).
- **2 Reliquias Cosméticas:** Empuñadura *Scrapper's Steel* + Poncho *Bracca Rain-Weave*.
- **1 Eco de la Fuerza:** Memoria de un soldado clon caído durante la caída del Venator (+1 Punto de Habilidad).

---

### NIVEL 02 — BOGANO: LA AGUJA SUMERGIDA
- **MapPath:** `/Game/Maps/L02_Bogano_SunkenSpire`
- **Planeta / Bioma:** Bogano — Mesetas de piedra caliza verde-dorada, viento constante, abismos profundos y un santuario Jedi-Zeffo parcialmente inundado.
- **Justificación Narrativa y Avance de Trama:** La Llave-Holocrón apunta a la Aguja Sumergida, donde el Maestro Orin Tahl escondió el **Primer Fragmento del Archivo Kyber** y dejó un mensaje holográfico que revela que el Archivo está dividido en 10 nodos y que Lord Malakor ya ha localizado el sector de Felucia.

#### Cinemática Inicial en Sequencer (`LS_L02_Intro` — 75 seg)
- **Plano 1 (Lente 35mm, panorámica aérea):** La `Aegis-9` aterriza suavemente levantando hierba con simulación de viento; rayos de sol volumétricos (Lumen) atraviesan las nubes sobre la Aguja Sumergida.
- **Plano 2 (Lente 50mm):** Sera Vance entrega a Kaelen un transmisor de corto alcance: *«No tengo sensores limpios con esta tormenta iónica. Si la Inquisición cae aquí, despegamos en tres minutos.»*
- **Plano 3 (Transición continua al hombro):** Un **Korrak** (montura biológica local parecida a un lagarto-corredor ágil) observa a Kaelen desde una roca cercana; Kaelen calma a la criatura extendiendo la mano con la Fuerza.

#### Distribución de Enemigos por Sala / Encuentro
1. **Sector 1 — Meseta de los Vientos (Zona de Montura Korrak):** `4x Bogano_WildBeast` (Boglings agresivos en manada) + `1x ArmoredBeast_Ram` (embiste; requiere esquiva lateral montado o `Force Push`).
2. **Sector 2 — Desembarco Imperial en el Puente Roto:** `3x Stormtrooper_RangedCover`, `2x ScoutTrooper_MeleeFlanker`, `1x ImperialSniper_Elevated` en torre de piedra.
3. **Sector 3 — Cripta Inundada (Desbloqueo de `Force Pull`):** `2x ProbeDroid_Recon`, `2x ElectroStaff_Trooper`, `1x HeavyDroid_Minigun` custodiando el puente levadizo (Kaelen aprende **`Force Pull`** para bajar compuertas, arrancar escudos y atraer enemigos).
4. **Sector 4 — Cámara del Núcleo Sumergido (Arena de Jefe):** **Guardián Constructo MK-IV**.

#### Rutas de Parkour, Iluminación Narrativa Lumen y Monturas
- **Monturas (`BiologicalCreature` — Korrak):** Primer tutorial diegético de montura (`[E / Y]` montar). Recorrido por cañón de 900 m con saltos sobre grietas de 12 m, galope en pendientes de 30° y salto desde el lomo del Korrak hacia una cornisa elevada (desmontaje aéreo).
- **Parkour:** Encadenamiento de doble Wall-Run sobre pilares antiguos con musgo brillante + uso de `Force Pull` en lianas/cables colgantes para balanceo sobre abismos + escalada en fisuras de piedra.
- **Iluminación Narrativa Lumen:** Luz solar dorada cálida guiando entradas de templos y grietas de escalada; bioluminiscencia cian tenue en cristales Kyber incrustados en las paredes sumergidas; bengalas rojas imperiales en las zonas invadidas.

#### Jefe de Nivel: Guardián Constructo MK-IV (`MultiPhaseBoss` — Droide Antiguo de Templo)
- **Fase 1 (100%–66% HP):** Golpes pesados de maza de piedra-cortosis (ventanas claras de Parry que exponen su núcleo pectoral).
- **Fase 2 (66%–33% HP):** Activa escudo de energía frontal (requiere `Force Pull` sobre el núcleo expuesto tras su ataque de carga) y dispara haz láser barrido (saltar por encima).
- **Fase 3 (33%–0% HP):** El suelo exterior se inunda con descargas; el jefe colapsa dos pilares (`DL_Boss_Arena_State2`). Kaelen usa `Force Pull` para derribar un contrapeso antiguo sobre el Guardián y rematarlo.

#### Secretos, Reliquias y Holocrones
- **1 Nodo del Archivo Kyber (Historia):** Registro holográfico del Maestro Orin Tahl.
- **2 Holocrones de Sabiduría:** +1 Punto de Habilidad y mejora de Barra de Fuerza máxima.
- **2 Reliquias:** Cristal Kyber *Verde Esmeralda* + Skin de K4-L *Bogano Moss*.

---

### NIVEL 03 — FELUCIA: DOSSEL BIOLUMINISCENTE
- **MapPath:** `/Game/Maps/L03_Felucia_BiolumeCanopy`
- **Planeta / Bioma:** Felucia — Selva alienígena vertical de hongos gigantes translúcidos, esporas flotantes, pantanos fosforescentes y plataformas imperiales de extracción.
- **Justificación Narrativa y Avance de Trama:** Siguiendo las coordenadas de Bogano, Kaelen busca el segundo nodo en un puesto de observación Jedi oculto en la copa de los hongos gigantes. Al llegar descubre que la Décima Hermana ya ha desplegado batallones imperiales y cazadores de bestias. Kaelen repara el emisor secundario de su sable, desbloqueando la postura **`Double-Bladed`** (control de masas y desvío múltiple de blásteres).

#### Cinemática Inicial en Sequencer (`LS_L03_Intro` — 80 seg)
- **Plano 1 (Lente 50mm):** Esporas bioluminiscentes violeta y turquesa flotan alrededor de la cabina de la `Aegis-9` oculta bajo un hongo colosal; Subsurface Scattering (SSS) en las membranas vegetales.
- **Plano 2 (Lente 35mm):** Kaelen ensambla un segundo emisor rescatado en el banco de trabajo de la nave; chispas azules iluminan sus manos detalladas (venas, nudillos, callos 4K).
- **Plano 3 (Transición continua):** Una manada de **Vexar** (montura selvática cuadrúpeda con garras trepadoras) huye de explosiones imperiales a lo lejos; Kaelen sale a la pasarela de raíces y toma el control.

#### Distribución de Enemigos por Sala / Encuentro
1. **Sector 1 — Sendero de Esporas (Zona de Montura Vexar):** `5x Felucia_WildBeast` (Acechadores venenosos) + `2x Jetpack_Trooper` patrullando entre hongos.
2. **Sector 2 — Estación de Bombeo Imperial (Tutorial `Double-Bladed`):** `4x Stormtrooper_RangedCover` (fuego rápido ideal para desvío en cadena con doble hoja), `2x RiotShield_Trooper`, `1x HeavyDroid_Minigun`, `1x ImperialSniper_Elevated`.
3. **Sector 3 — Puente de Raíces Colgantes:** Emboscada de `2x AssassinDroid_DualBlade` (ágiles, esquivan ataques lentos; requieren postura rápida) + `2x ElectroStaff_Trooper` + `2x ProbeDroid_Recon`.
4. **Sector 4 — Pozo del Sacrificio Fúngico (Arena de Jefe):** **Apex Rancor-Fúngico "Maw-Spore"**.

#### Rutas de Parkour, Iluminación Narrativa Lumen y Monturas
- **Monturas (`BiologicalCreature` — Vexar):** Travesía selvática de 1.2 km sobre raíces curvas, saltos entre hongos elásticos, derribo de barricadas de madera imperial con embestida y rutas alternativas elevadas para evitar pozos de esporas tóxicas.
- **Parkour:** Saltos encadenados entre tapas de hongos con rebote suave, tirolesas entre plataformas imperiales, Wall-Run en troncos cristalinos y escalada por enredaderas iluminadas.
- **Iluminación Narrativa Lumen:** Contraste AAA entre la selva bioluminiscente fría/violeta y **rayos de sol cálidos dorado-verdosos** que filtran por el dosel indicando la dirección del santuario; focos halógenos rojos y humo industrial en los campamentos imperiales.

#### Jefe de Nivel: Apex Rancor-Fúngico "Maw-Spore" (`MultiPhaseBoss` — Bestia Apex)
- **Fase 1 (100%–66% HP):** Zarpazos amplios (Parry en el golpe de revés aturde su brazo) y embestida que destruye pilares fúngicos.
- **Fase 2 (66%–33% HP):** Libera nubes de esporas explosivas y agarre imbloqueable (rojo); Kaelen usa `Force Pull` para lanzar bulbos explosivos dentro de su boca abierta y provocar daño masivo a la postura.
- **Fase 3 (33%–0% HP):** Furia frenética con golpes sísmicos triples; al quebrar su postura, Kaelen salta sobre su lomo con la doble hoja y ejecuta un finisher cinematográfico con Root Motion.

#### Secretos, Reliquias y Holocrones
- **1 Nodo del Archivo Kyber:** Mapa estelar hacia la Fundición de Lothal.
- **2 Holocrones:** Mejora de regeneración de Fuerza + 1 Estimulante extra (`StimCount +1`).
- **2 Reliquias:** Empuñadura *Felucian Bloom* + Cristal Kyber *Cian*.

---

### NIVEL 04 — LOTHAL: LA FUNDICIÓN IMPERIAL
- **MapPath:** `/Game/Maps/L04_Lothal_ImperialFoundry`
- **Planeta / Bioma:** Lothal — Praderas doradas arrasadas por la industrialización, cielo ocre contaminado y una megafundición imperial con hornos de plasma y autopistas logísticas.
- **Justificación Narrativa y Avance de Trama:** El Imperio extrajo el tercer nodo de un templo local de Lothal y lo trasladó al núcleo de seguridad de la Fundición 7 para descifrarlo. Kaelen debe infiltrarse cruzando la llanura en un **Speeder Repulsor `Valkyrie-7`** robado, sabotear los reactores y recuperar el nodo antes de que la Décima Hermana lo envíe a la Fortaleza Inquisitorial. Aquí Kaelen despierta **`Force Slow / Stasis`** al congelar una turbina de plasma mortal.

#### Cinemática Inicial en Sequencer (`LS_L04_Intro` — 85 seg)
- **Plano 1 (Lente 35mm, tracking bajo):** La hierba alta de Lothal se inclina al paso de un convoy de speeders imperiales; humo negro de la megafundición corta el horizonte al atardecer.
- **Plano 2 (Lente 50mm):** Kaelen observa con electrobinoculares desde una colina. Sera por radio: *«Tienen escudo antiaéreo sobre toda la planta. Tendrás que entrar por tierra, chico.»*
- **Plano 3 (Transición continua):** Kaelen desciende, neutraliza sigilosamente a un explorador junto a un Speeder `Valkyrie-7` encendido y se sube (`Camera Blend 0.5s` hacia cámara dinámica de Speeder).

#### Distribución de Enemigos por Sala / Encuentro
1. **Sector 1 — Carretera Logística de la Estepa (Zona de Speeder):** Persecución de alta velocidad contra `4x ImperialSpeeder_Scout`, `2x Roadside_Barricade` con `4x Stormtrooper_RangedCover` y `2x ImperialSniper_Elevated` en torres de vigilancia.
2. **Sector 2 — Naves de Fundición (Tutorial `Force Slow / Stasis`):** `3x Stormtrooper_RangedCover`, `2x RiotShield_Trooper`, `2x ElectroStaff_Trooper`, `1x HeavyDroid_Minigun` detrás de pistones gigantes que Kaelen congela con `Force Slow`.
3. **Sector 3 — Pasarelas de Control del Reactor:** `2x Jetpack_Trooper`, `2x AssassinDroid_DualBlade`, `2x ProbeDroid_Recon` y `1x BountyHunter_Tech` (usa granadas aturdidoras y gancho).
4. **Sector 4 — Patio de Carga Exterior (Arena de Jefe):** **AT-ST Experimental "Ironclad-9"** + refuerzos periódicos.

#### Rutas de Parkour, Iluminación Narrativa Lumen y Monturas
- **Monturas (`RepulsorSpeeder` — Valkyrie-7):** Tramo de 2.4 km de alta velocidad (hasta 3200 cm/s con turbo) con rampas metálicas de salto sobre convoyes, derrapes laterales (*drift*) en curvas cerradas, esquiva de disparos láser y ruptura de barreras de energía con turbo.
- **Parkour:** Saltos temporizados usando `Force Slow` sobre ventiladores de plasma y prensas hidráulicas, Wall-Run en muros de acero pulido reflejando el fuego de los hornos (Lumen Reflections), tirolesas entre grúas puente.
- **Iluminación Narrativa Lumen:** Luz naranja incandescente de metal fundido en la zona baja (peligro mortal); iluminación cálida de lámparas de mantenimiento amarillas en conductos de ventilación seguros; luz blanca-fría estéril en oficinas de control imperiales.

#### Jefe de Nivel: AT-ST Experimental "Ironclad-9" (`MultiPhaseBoss` — Vehículo Blindado)
- **Fase 1 (100%–66% HP):** Disparo de cañones gemelos (desviables de vuelta a su cabina blindada) y minas de proximidad (devolvibles con `Force Push`).
- **Fase 2 (66%–33% HP):** Despliega escudo frontal y lanza salva de misiles; Kaelen usa `Force Slow` en los misiles para devolvérselos con `Force Push`, rompiendo las articulaciones de las piernas.
- **Fase 3 (33%–0% HP):** Al caer de rodillas, sale el piloto comandante junto a `2x RiotShield_Trooper`; Kaelen abre la escotilla con el sable y sobrecarga el reactor del AT-ST antes de saltar fuera.

#### Secretos, Reliquias y Holocrones
- **1 Nodo del Archivo Kyber:** Datos interceptados que revelan la base móvil de la Décima Hermana en Tatooine.
- **2 Holocrones:** Mejora de duración de `Force Slow` + +1 Punto de Habilidad.
- **2 Reliquias:** Empuñadura *Lothal Foundry* + Atuendo táctico *Rebel Mechanic*.

---

### NIVEL 05 — TATOOINE: PERSECUCIÓN EN EL MAR DE DUNAS
- **MapPath:** `/Game/Maps/L05_Tatooine_DuneSeaChase`
- **Planeta / Bioma:** Tatooine — Soles gemelos abrasadores, dunas dinámicas con estelas de arena Niagara, cañones de arenisca roja y un puesto de escucha imperial oculto en un antiguo esqueletaje de Krayt.
- **Justificación Narrativa y Avance de Trama:** La Décima Hermana (Veyra Korr) tiende una trampa a Kaelen usando la señal del cuarto nodo como cebo. Tras una persecución frenética en Speeder por el Cañón del Mendigo y el asalto al puesto de escucha, Kaelen se enfrenta cara a cara a Veyra en un duelo definitivo donde divide su sable para dominar la postura **`Dual-Wield`** (dos hojas simultáneas de ultra-velocidad y cancelación de animación).

#### Cinemática Inicial en Sequencer (`LS_L05_Intro` — 90 seg)
- **Plano 1 (Lente 85mm, teleobjetivo con distorsión térmica):** Los soles gemelos arden sobre el horizonte; polvo fino cubre la túnica de Kaelen (`DustAmount=0.9` en Material Instance).
- **Plano 2 (Lente 35mm):** Kaelen acelera su `Valkyrie-7` por la cresta de una duna mientras tres cazas TIE rasantes pasan por encima levantando muros de arena.
- **Plano 3 (Transición continua):** Transmisión abierta de Veyra Korr: *«Corre todo lo que quieras, Padawan. Tus maestros murieron mirando atrás.»* Control inmediato al jugador a toda velocidad en el Speeder.

#### Distribución de Enemigos por Sala / Encuentro
1. **Sector 1 — Cañón del Mendigo (Persecución Speeder):** `5x ImperialSpeeder_Scout`, `2x BountyHunter_Sniper` en puentes de roca, `2x ArmoredTurret_Canyon`.
2. **Sector 2 — Campamento de Mercenarios / Desguace:** `3x BountyHunter_Ranged`, `2x BountyHunter_Melee` (con vibrohojas), `2x Tatooine_WildBeast` (Massiffs de presa), `1x HeavyDroid_Minigun`.
3. **Sector 3 — Fortaleza del Esqueleto Krayt (Tutorial `Dual-Wield`):** `3x Stormtrooper_RangedCover`, `2x ElectroStaff_Trooper`, `2x Jetpack_Trooper`, `2x AssassinDroid_DualBlade`.
4. **Sector 4 — Coliseo de Arena bajo los Soles Gemelos (Arena de Jefe):** **La Décima Hermana (Veyra Korr)**.

#### Rutas de Parkour, Iluminación Narrativa Lumen y Monturas
- **Monturas (`RepulsorSpeeder` — Valkyrie-7):** El tramo más rápido del juego (3.1 km) mezclando dunas abiertas, saltos de 45 m sobre barrancos de arenisca, túneles naturales con estalactitas y combate montado esquivando fuego de TIEs.
- **Parkour:** Escalada sobre costillas gigantes fosilizadas del dragón Krayt, Wall-Run en cañones estrechos de arenisca naranja y tirolesas de suministro sobre el abismo.
- **Iluminación Narrativa Lumen:** Luz solar intensa dorada con rebote cálido GI en la arenisca guiando salidas exteriores; interiores en penumbra refrescante con lámparas de plasma ámbar y el brillo rojo carmesí del sable de la Décima Hermana recortando el polvo volumétrico.

#### Jefe de Nivel: La Décima Hermana — Veyra Korr (`Inquisitor` / `MultiPhaseBoss`)
- **Fase 1 (100%–66% HP):** Estilo de doble hoja giratoria; combos de 3 golpes parreables seguidos de lanzamiento de sable giratorio (bumerán, esquivable o bloqueable).
- **Fase 2 (66%–33% HP):** Usa `Force Pull` + estocada aérea roja y genera ráfagas de arena que reducen visibilidad; Kaelen desbloquea/usa el contraataque instantáneo de **`Dual-Wield`** para castigar sus aperturas.
- **Fase 3 (33%–0% HP):** Modo frenético de asalto continuo en el centro del coliseo con tormenta de arena creciente (`DL_Boss_Arena_State2`). Tras tres roturas de postura, Kaelen desarma a Veyra; antes de caer derrotada, ella revela que **Lord Malakor** ya está perforando el glaciar de **Ilum** para destruir los cristales Kyber del quinto nodo.

#### Secretos, Reliquias y Holocrones
- **1 Nodo del Archivo Kyber:** Coordenadas del santuario de cristales de Ilum.
- **2 Holocrones:** Mejora de velocidad de ataque `Dual-Wield` + +1 Punto de Habilidad.
- **2 Reliquias:** Cristal Kyber *Amarillo Centinela* + Capa *Dune Nomad* (Chaos Cloth con física de viento intenso).


---

## 4. Biblia Detallada de los 10 Actos / Niveles (Niveles 6 a 10)

---

### NIVEL 06 — ILUM: EL GLACIAR FRACTURADO
- **MapPath:** `/Game/Maps/L06_Ilum_ShatteredGlacier`
- **Planeta / Bioma:** Ilum — Tormenta de nieve perpetua, glaciares azul zafiro con refracción de hielo Nanite, excavaciones mineras imperiales y las Cavernas de Cristales Kyber.
- **Justificación Narrativa y Avance de Trama:** Con su cristal Kyber original agrietado tras el duelo contra la Décima Hermana, Kaelen viaja al mundo sagrado de Ilum para forjar un nuevo cristal resonante y rescatar el quinto nodo antes de que las perforadoras imperiales destruyan la caverna. Aquí aprende **`Force Slam`** (golpe telequinético descendente que rompe hielo, escudos y lanza enemigos al suelo) y tiene su primer encuentro holográfico directo con **Lord Malakor**.

#### Cinemática Inicial en Sequencer (`LS_L06_Intro` — 85 seg)
- **Plano 1 (Lente 50mm, iluminación fría con aura azul Kyber):** Kaelen sostiene su sable dañado; el cristal parpadea y se apaga. Escarcha fina aparece en su rostro MetaHuman (`FrostAmount=0.75`) y vaho visible sale al respirar.
- **Plano 2 (Lente 35mm):** La `Aegis-9` sobrevuela una gigantesca trinchera excavada por el Imperio en el glaciar. Un **Boreal** (montura alpina cuadrúpeda de pelaje blanco grueso y cuernos rompehielo) aguarda al borde del campamento abandonado.
- **Plano 3 (Transición continua):** Kaelen se abriga la capa con física Chaos Cloth golpeada por la ventisca y camina hacia el Boreal mientras el juego cede el control sin cortes.

#### Distribución de Enemigos por Sala / Encuentro
1. **Sector 1 — Llanura Glacial (Zona de Montura Boreal):** `4x Snowtrooper_RangedCover`, `2x ProbeDroid_Recon` (con escáner térmico), `3x Ilum_WildBeast` (Lobos de Hielo rápidos).
2. **Sector 2 — Trinchera de Perforación Imperial:** `3x Snowtrooper_RangedCover`, `2x ImperialSniper_Elevated` en grúas de hielo, `2x RiotShield_Trooper`, `1x HeavyDroid_Minigun`.
3. **Sector 3 — Caverna de Resonancia Kyber (Desbloqueo `Force Slam`):** `2x ElectroStaff_Trooper`, `2x DarkAcolyte_Initiate` (enviados de Malakor con bastones de cortosis y empuje oscuro), `2x AssassinDroid_DualBlade`.
4. **Sector 4 — Santuario del Cristal Madre (Arena de Jefe):** **Wampa Alfa Blindada "Kryo-Fang"** (alterada con implantes imperiales).

#### Rutas de Parkour, Iluminación Narrativa Lumen y Monturas
- **Monturas (`BiologicalCreature` — Boreal):** Travesía de 1.5 km por glaciares con ventisca; el Boreal rompe muros de hielo quebradizo con embestida frontal, escala pendientes nevadas resbaladizas (donde Kaelen a pie deslizaría) y cruza grietas heladas con salto largo.
- **Parkour:** Escalada en muros de hielo azul con agarres tallados por la Fuerza, Wall-Run en puentes de cristal translúcido, deslizamiento en toboganes de hielo con saltos cronometrados y tirolesas mineras sobre el abismo.
- **Iluminación Narrativa Lumen:** Exterior en azul glacial frío con reflectores rojos imperiales; al entrar en las cavernas, **cristales Kyber resonantes en tonos blanco-dorado y cian** proyectan caústicas y rebotes GI Lumen marcando con total claridad el camino hacia el altar del cristal.

#### Jefe de Nivel: Wampa Alfa Blindada "Kryo-Fang" (`ArmoredBeast` / `MultiPhaseBoss`)
- **Fase 1 (100%–66% HP):** Zarpazos brutales y lanzamiento de bloques de hielo (devolvibles con `Force Push` para romper su hombrera blindada).
- **Fase 2 (66%–33% HP):** Ruge provocando caída de estalactitas (`DL_Boss_Arena_State2`) y carga ciega imbloqueable; Kaelen usa **`Force Slam`** cuando la bestia salta para estrellarla contra el hielo y abrir una ventana crítica de daño.
- **Fase 3 (33%–0% HP):** Sobrecarga de sus implantes criogénicos creando suelo helado deslizante; tras romper su postura final, Kaelen la derrota y recupera el nuevo cristal Kyber y el quinto nodo.

#### Secretos, Reliquias y Holocrones
- **1 Nodo del Archivo Kyber:** Revela que Lord Malakor busca un artefacto de rastreo oscuro en Dathomir.
- **2 Holocrones:** Mejora de radio de onda de `Force Slam` + +1 Estimulante (`StimCount +1`).
- **2 Reliquias:** Cristales Kyber *Púrpura* y *Blanco Puro* + Túnica *Ilum Fur-Lined*.

---

### NIVEL 07 — DATHOMIR: EL CAÑÓN DE SANGRE
- **MapPath:** `/Game/Maps/L07_Dathomir_BloodCanyon`
- **Planeta / Bioma:** Dathomir — Cielo rojo carmesí perpetuo, cañones de roca basáltica, pantanos de niebla verde esmeralda de la Magia de las Hermanas de la Noche y ruinas tribales en acantilados.
- **Justificación Narrativa y Avance de Trama:** Lord Malakor ha sellado una alianza con un enclave disidente de Acólitos Oscuros en Dathomir para corromper el sexto nodo del Archivo y usarlo como baliza inversa que revele los cuatro nodos restantes. Kaelen debe infiltrarse en los pantanos y cañones, superar pruebas de resistencia brutal y forjar el módulo de potencia pesada de su sable, desbloqueando la postura **`Crossguard`** (guarda cruzada pesada, máximo daño a postura y ruptura de guardias blindadas).

#### Cinemática Inicial en Sequencer (`LS_L07_Intro` — 80 seg)
- **Plano 1 (Lente 35mm, contraluz rojo):** La estrella roja de Dathomir tiñe de sangre las nubes volumétricas. Niebla verde esmeralda se arrastra sobre el agua negra del pantano.
- **Plano 2 (Lente 50mm):** Sera Vance avisa desde la cabina: *«Este planeta me pone los pelos de punta, Kaelen. Los sensores captan ecos de energía que no son tecnología imperial.»*
- **Plano 3 (Transición continua):** Un **Siltback** (montura anfibia acorazada de pantano y cañón) emerge del barro; Kaelen establece vínculo mental y el plano se desliza detrás del personaje en control activo.

#### Distribución de Enemigos por Sala / Encuentro
1. **Sector 1 — Pantano de los Susurros (Zona de Montura Siltback):** `4x Dathomir_WildBeast` (Bane Back Spiders venenosas) + `3x Nightbrother_MeleeFlanker` con hachas de energía.
2. **Sector 2 — Aldea del Acantilado:** `3x Nightbrother_Archer` (flechas de plasma lentas pero de alto daño a postura), `2x ArmoredBeast_Nydak` (depredador ágil que requiere Parry triple), `2x DarkAcolyte_Initiate`.
3. **Sector 3 — Altar del Sacrificio (Tutorial `Crossguard`):** `2x RiotShield_Trooper` (inquisitoriales pesados), `2x DarkAcolyte_Dual` (uso de Force Push oscuro), `1x HeavyDroid_Minigun` desplegado por lanzadera imperial.
4. **Sector 4 — Puente del Abismo Carmesí (Arena de Jefe):** **Acólito Oscuro Vaelis**.

#### Rutas de Parkour, Iluminación Narrativa Lumen y Monturas
- **Monturas (`BiologicalCreature` — Siltback):** Travesía anfibia de 1.3 km cruzando aguas ácidas/fangosas donde caminar ralentizaría a Kaelen; el Siltback atraviesa corrientes profundas, trepa rampas de lodo y embiste barricadas óseas.
- **Parkour:** Saltos con `Force Pull` en ramas muertas sobre barrancos carmesí, Wall-Run en muros de basalto tallados con runas, escalada vertical con trampas de flechas y tirolesas de cuerda tensa.
- **Iluminación Narrativa Lumen:** Cielo carmesí opresivo + humo verde tóxico en zonas de emboscada; **antorchas cálidas doradas y reflejos del cielo abierto** marcan las cornisas seguras de escalada y los Puntos de Meditación.

#### Jefe de Nivel: Acólito Oscuro Vaelis (`DarkAcolyte` / `MultiPhaseBoss`)
- **Fase 1 (100%–66% HP):** Combate con pica oscura imbuida en magia verde (ataques amplios que se contrarrestan perfectamente con la postura **`Crossguard`** para romper su guardia en 2 golpes).
- **Fase 2 (66%–33% HP):** Invoca `2x Nightbrother_MeleeFlanker` espectrales y se teletransporta en nubes de niebla verde (requiere `Force Slow` al reaparecer para castigarlo).
- **Fase 3 (33%–0% HP):** Destruye los extremos del puente (`DL_Boss_Arena_State2`) reduciendo el espacio y desata rayos oscuros en arco (desviables con el sable `Crossguard` cargado). Al caer, Kaelen purifica el sexto nodo con la Fuerza.

#### Secretos, Reliquias y Holocrones
- **1 Nodo del Archivo Kyber:** Transmisión cifrada que apunta al Dique Seco Orbital de Corellia, donde la Inquisición guarda el séptimo nodo en un crucero en reparación.
- **2 Holocrones:** Mejora de daño de ruptura de postura `Crossguard` + +1 Punto de Habilidad.
- **2 Reliquias:** Empuñadura *Dathomir Bone & Brass* + Cristal Kyber *Naranja Ámbar*.

---

### NIVEL 08 — CORELLIA: DIQUE SECO ORBITAL
- **MapPath:** `/Game/Maps/L08_Corellia_OrbitalDrydock`
- **Planeta / Bioma:** Corellia — Astillero orbital de acero titánico suspendido en la atmósfera superior, pasarelas abiertas al vacío con campos de contención, gravedad parcial en esclusas y pistas exteriores de mantenimiento de alta velocidad.
- **Justificación Narrativa y Avance de Trama:** El séptimo nodo fue robado por un sindicato de cazarrecompensas contratado por Malakor y trasladado a bordo de un crucero ligero en el Dique Seco Orbital 12 de Corellia. Sera Vance conoce el trazado del astillero por su pasado allí y logra acoplar la `Aegis-9` en secreto. Kaelen domina el **`Force Dash` aéreo** (impulso en el aire para cruzar brechas imposibles entre naves en construcción) y desmantela el escuadrón de cazarrecompensas.

#### Cinemática Inicial en Sequencer (`LS_L08_Intro` — 85 seg)
- **Plano 1 (Lente 35mm, escala masiva):** La `Aegis-9` se desliza silenciosamente bajo la quilla de un Destructor Estelar en ensamblaje; soldadores automáticos lanzan cascadas de chispas en gravedad baja.
- **Plano 2 (Lente 50mm):** Sera Vance golpea el tablero: *«Trabajé cinco años en este dique antes de que el Imperio lo nacionalizara. Te marco los conductos de mantenimiento en el mapa de Kal.»*
- **Plano 3 (Transición continua):** Se abre la escotilla de aire; viento de descompresión parcial agita la túnica de Kaelen mientras salta hacia la pista de mantenimiento con el `Valkyrie-7` descargado desde la bodega.

#### Distribución de Enemigos por Sala / Encuentro
1. **Sector 1 — Pista Exterior de Casco (Zona de Speeder `Valkyrie-7`):** Carrera sobre la cubierta exterior del astillero esquivando brazos robóticos, torretas de defensa y `4x Jetpack_Trooper` + `3x ImperialSpeeder_Scout`.
2. **Sector 2 — Esclusas de Gravedad Parcial (Tutorial `Force Dash` aéreo):** `4x Stormtrooper_RangedCover`, `2x ImperialSniper_Elevated`, `2x ProbeDroid_Recon`, `2x AssassinDroid_DualBlade`.
3. **Sector 3 — Puente de Ensamblaje del Crucero:** `2x RiotShield_Trooper`, `2x ElectroStaff_Trooper`, `2x HeavyDroid_Minigun`, `2x BountyHunter_Tech` (escudos personales y minas).
4. **Sector 4 — Hangar de Carga Principal (Arena de Jefe):** **Cazarrecompensas Krall-09 y su Escuadrón Asesino**.

#### Rutas de Parkour, Iluminación Narrativa Lumen y Monturas
- **Monturas (`RepulsorSpeeder` — Valkyrie-7):** Tramo espectacular de 1.8 km sobre la columna vertebral metálica del astillero orbital: rampas magnéticas que lanzan el Speeder entre dos módulos flotantes separados por 50 m, derrapes sobre pistas de aterrizaje iluminadas y ruptura de escudos de carga.
- **Parkour:** Saltos largos con **`Force Dash` aéreo** combinados con Wall-Run en paneles solares reflectantes, enganches con `Force Pull` en grúas móviles y tirolesas de cables de alta tensión.
- **Iluminación Narrativa Lumen:** Luz azul espacial y reflejos metálicos nítidos (Lumen Reflections sobre acero pulido); **luces cálidas de señalización aeronáutica ámbar** guían los corredores de salto y pistas del Speeder; alarmas rojas giratorias marcan cierres de seguridad y emboscadas.

#### Jefe de Nivel: Krall-09 (Cazarrecompensas Veterano con Jetpack) y Escuadrón (`BountyHunter` / `MultiPhaseBoss`)
- **Fase 1 (100%–66% HP):** Krall-09 combate en el aire con jetpack, lanzallamas (esquivable) y carabina pesada (desviable); `Force Pull` en pleno vuelo lo derriba al suelo exponiéndolo a combos.
- **Fase 2 (66%–33% HP):** Despliega `2x AssassinDroid_DualBlade` de escolta y activa escudo deflector de muñeca (requiere `Crossguard` o `Force Slam` para romperlo).
- **Fase 3 (33%–0% HP):** Sobrecarga su jetpack para ataques en picada supersónicos; al derrotarlo, Kaelen recupera el séptimo nodo y un transpondedor que indica que Malakor ha llevado los nodos octavo y noveno a las Catacumbas de **Moraband** para ejecutar un ritual de borrado definitivo.

#### Secretos, Reliquias y Holocrones
- **1 Nodo del Archivo Kyber:** Coordenadas del templo oculto en Moraband y código de acceso a la Ciudadela de Tython.
- **2 Holocrones:** Mejora de enfriamiento de `Force Dash` + +1 Punto de Habilidad.
- **2 Reliquias:** Empuñadura *Corellian Ace* + Atuendo *Orbital Vanguard*.

---

### NIVEL 09 — MORABAND: CATACUMBAS DE OBSIDIANA
- **MapPath:** `/Game/Maps/L09_Moraband_SithCatacombs`
- **Planeta / Bioma:** Moraband (antiguo Korriban) — Valle de desierto de arena negra volcánica, tormentas eléctricas secas y catacumbas monumentales de obsidiana y oro antiguo con estatuas colosales.
- **Justificación Narrativa y Avance de Trama:** Penúltimo acto. Kaelen desciende solo a las Catacumbas de Moraband (sin monturas, foco absoluto en dominio Jedi puro: combate técnico, puzles de la Fuerza y superación emocional) para recuperar el octavo y noveno nodos antes de que sean destruidos. Aquí enfrenta la tentación del Lado Oscuro al escuchar la voz de Lord Malakor revelando que fue alumno del mismo linaje que el Maestro Orin Tahl, y supera una prueba mental contra el **Espectro de Darth Velor**, logrando el dominio total del **Cambio de Postura Fluido en Medio de Combo**.

#### Cinemática Inicial en Sequencer (`LS_L09_Intro` — 95 seg)
- **Plano 1 (Lente 85mm -> zoom lento atrás):** Estatuas de antiguos Señores Sith de 60 metros emergen de la tormenta de ceniza negra. Relámpagos púrpura-rojizos iluminan momentáneamente el valle con Virtual Shadow Maps nítidos.
- **Plano 2 (Lente 50mm):** `K4-L` tiembla con interferencias estáticas en su proyector; Kaelen apoya su mano sobre el droide: *«No es una falla, Kal. Es este lugar. Quédate cerca.»*
- **Plano 3 (Transición continua):** Kaelen enciende su sable; la luz real de la hoja (Lumen Emissive + Point Light dinámica) se convierte en la principal fuente de iluminación dentro del umbral oscuro de la tumba.

#### Distribución de Enemigos por Sala / Encuentro
1. **Sala 1 — Atrio de las Estatuas:** `3x DarkAcolyte_Initiate`, `2x ElectroStaff_Trooper` (Guardia Inquisitorial Negra), `1x ImperialSniper_Elevated`.
2. **Sala 2 — Corredor de los Espejos de Obsidiana:** `2x AssassinDroid_DualBlade`, `2x DarkAcolyte_Dual`, `2x ProbeDroid_Recon` (con pulso disruptor de Fuerza).
3. **Sala 3 — Cámara del Juicio (Prueba de Oleadas Tácticas):** Combinación de élite: `2x RiotShield_Trooper`, `2x Jetpack_Trooper`, `1x HeavyDroid_Minigun`, `2x DarkAcolyte_Dual` (diseñada para alternar entre las 4 posturas y los 4 poderes de Fuerza).
4. **Sala 4 — Santuario del Sarcófago (Arena de Jefe):** **Espectro de Darth Velor** (manifestación del Lado Oscuro).

#### Rutas de Parkour, Iluminación Narrativa Lumen y Monturas
- **Monturas:** Ninguna (arquitectura monumental vertical e interior de catacumbas).
- **Parkour:** El circuito de parkour más exigente del juego: cadenas de 3 Wall-Runs alternos sobre fosos de lava seca + `Force Dash` aéreo + `Force Slow` sobre plataformas de obsidiana que colapsan + `Force Pull` en bloques colgantes.
- **Iluminación Narrativa Lumen:** Oscuridad densa con humo volumétrico; **el propio sable de Kaelen** ilumina dinámicamente los relieves de obsidiana. Fisuras en el techo dejan pasar **rayos estrechos de luz pálida dorada** que señalan salidas y santuarios de meditación; braseros rojos carmesí indican trampas y combates.

#### Jefe de Nivel: Espectro de Darth Velor (`MultiPhaseBoss` — Maestro Sith Espectral)
- **Fase 1 (100%–66% HP):** Esgrima clásica Makashi precisa (duelo 1v1 puro de Parries encadenados; exige lectura de fintas y contraataques).
- **Fase 2 (66%–33% HP):** Invoca dos ilusiones espectrales que atacan en sincronía (`Dual-Wield` o `Double-Bladed` disipa las ilusiones con un solo Parry perfecto) y lanza ondas de Fuerza oscura (`Force Push` las anula en el aire).
- **Fase 3 (33%–0% HP):** El suelo de la sala se fragmenta en islas flotantes suspendidas por la Fuerza (`DL_Boss_Arena_State2`); Kaelen debe usar `Force Dash` y `Force Pull` para cerrar distancia y ejecutar el golpe final que purifica la cámara y asegura los nodos 8 y 9.

#### Secretos, Reliquias y Holocrones
- **2 Nodos del Archivo Kyber (8 y 9):** Completan la clave maestra para abrir la **Ciudadela Kyber de Tython**.
- **2 Holocrones:** Maestría de Cambio de Postura en Combo + +1 Estimulante (`StimCount` al máximo).
- **2 Reliquias:** Empuñadura *Obsidian Archivist* + Cristal Kyber *Índigo Profundo*.

---

### NIVEL 10 — TYTHON: LA CIUDADELA KYBER (ACTO FINAL)
- **MapPath:** `/Game/Maps/L10_Tython_KyberCitadel`
- **Planeta / Bioma:** Tython — Mundo natal de la Orden Jedi; montañas escarpadas sobre mares de nubes, cascadas iluminadas por tormentas de la Fuerza y la monumental Ciudadela Kyber flotando parcialmente sobre un precipicio.
- **Justificación Narrativa y Avance de Trama:** El clímax de la campaña. Lord Malakor ha desplegado una flota de asalto sobre Tython para arrasar el décimo y último nodo —el Núcleo Central del Archivo— antes de que Kaelen pueda ensamblarlo. En un asalto épico que combina **montura biológica (`Korrak`)** en los senderos de montaña, **Speeder (`Valkyrie-7`)** en la calzada del puente colosal bajo fuego orbital, parkour final de maestría y el duelo definitivo de 3 fases contra **Lord Malakor**, Kaelen decide el destino del futuro de la Orden Jedi.

#### Cinemática Inicial en Sequencer (`LS_L10_Intro` — 100 seg)
- **Plano 1 (Lente 35mm, épico):** La `Aegis-9` atraviesa nubes cargadas de relámpagos dorados y azules sobre las montañas de Tython mientras dos cruceros imperiales disparan sobre la Ciudadela Kyber.
- **Plano 2 (Lente 50mm):** Sera Vance esquiva fuego antiaéreo: *«Te dejaré en la cresta baja, Kaelen. Mantendré a sus cazas ocupados todo lo que pueda. ¡Termina esto!»*
- **Plano 3 (Lente 85mm -> transición continua al hombro):** Kaelen mira la Ciudadela lejana, ajusta su sable (ya completo con sus 4 posturas) y salta de la rampa junto a `K4-L` hacia la cresta montañosa donde espera una montura `Korrak` salvaje de Tython.

#### Distribución de Enemigos por Sala / Encuentro
1. **Sector 1 — Sendero de las Cascadas (Montura Biológica `Korrak`):** `4x Stormtrooper_RangedCover`, `2x Jetpack_Trooper`, `2x Tython_WildBeast` (Bestias guardianas alteradas por la tormenta), `1x ArmoredBeast_Guardian`.
2. **Sector 2 — Calzada del Puente Colosal (Speeder `Valkyrie-7` bajo Bombardeo):** Asalto de 1.6 km a máxima velocidad atravesando fuego de torretas, `4x ImperialSpeeder_Scout`, `2x Roadside_Barricade` y un tramo colapsando en tiempo real con Chaos Destruction.
3. **Sector 3 — Gran Escalera de la Ciudadela (Prueba Final de Combate):** Escuadra de élite imperial: `2x RiotShield_Trooper`, `2x ElectroStaff_Trooper`, `2x AssassinDroid_DualBlade`, `1x HeavyDroid_Minigun`, `2x DarkAcolyte_Dual`, `2x ImperialSniper_Elevated`.
4. **Sector 4 — Cúpula del Archivo Kyber (Arena Final de Jefe):** **Lord Malakor, El Inquisidor Archivista**.

#### Rutas de Parkour, Iluminación Narrativa Lumen y Monturas
- **Monturas (`Both` — `Korrak` + `Valkyrie-7`):** Única misión que integra ambos pilares de montura en dos actos consecutivos antes de la subida final a pie: escalada/salto de cañón con `Korrak` -> captura de `Valkyrie-7` en el puesto imperial del puente para cruzar la calzada colosal antes de su colapso.
- **Parkour:** Ascenso vertical épico a la Cúpula del Archivo combinando todas las habilidades: Wall-Run sobre columnas rotas flotando por la tormenta de la Fuerza, `Force Dash`, `Force Pull` en escombros en caída congelados con `Force Slow`, y tirolesa final atravesando un vitral hacia la cámara central.
- **Iluminación Narrativa Lumen:** Máxima expresión visual de UE 5.9: haces de luz solar dorada rompiendo nubes de tormenta + el **Núcleo Kyber gigante** irradiando luz azul-blanca global bounce (Lumen GI) que choca directamente contra la iluminación roja inestable del sable de guarda cruzada de Lord Malakor.

#### Jefe Final: Lord Malakor, El Inquisidor Archivista (`Inquisitor` / `MultiPhaseBoss` — 3 Fases)
- **Fase 1 (100%–66% HP — "El Bibliotecario Caído"):** Combate metódico con sable de guarda cruzada rojo agrietado. Golpes pesados que deforman el suelo con decals incandescentes, empujes de Fuerza y contra-parries si el jugador spamea ataques ligeros.
- **Fase 2 (66%–33% HP — "Tormenta del Archivo"):** Malakor fractura la cúpula (`DL_Boss_Arena_State2`), haciendo levitar pilares y fragmentos del archivo que lanza como proyectiles (requiere `Force Push` para devolverlos o `Force Slow` para usarlos como plataformas). Cambia entre estocadas rápidas y ondas de choque rojas imbloqueables.
- **Fase 3 (33%–0% HP — "Ceniza o Renacimiento"):** Combate cuerpo a cuerpo feroz en el anillo central alrededor del Núcleo Kyber expuesto. Choque de sables (*Saber Clash* interactivo) seguido de combos de 5 golpes de altísima exigencia de Parry y esquiva corta. Al quebrar su postura definitiva, Kaelen ejecuta el finisher final, desarma a Malakor y restaura el **Archivo Kyber Completo**, desencadenando la cinemática de cierre en Sequencer (`LS_L10_Outro`) en tiempo real con la `Aegis-9` despegando hacia el hiperespacio con el futuro de la Orden a salvo.

#### Secretos, Reliquias y Holocrones
- **10º Nodo (Núcleo del Archivo Kyber):** Cierra el arco narrativo al 100%.
- **2 Holocrones Finales:** Maestría Suprema Jedi (recompensa de New Game+ / Selector de Capítulos).
- **2 Reliquias:** Empuñadura *Grand Archivist* + Túnica *Jedi Knight of Tython*.

---

## 5. Integración con el Selector Directo de Niveles (Nivel 1 al 10 Desbloqueados)

Para cumplir el requisito comercial y de inspección directa sin fricción, **los 10 niveles están desbloqueados desde el primer arranque** (`bAlwaysUnlocked = true` en `Data/Levels_1_To_10.json` y `UStarWarsGameInstance`).

- **Calibración Automática de Loadout (`InitialLoadout`):** Si el usuario salta directamente al **Nivel 5 (Tatooine)** o al **Nivel 10 (Tython)** desde el Menú Principal sin haber jugado los niveles previos, `AStarWarsGameModeBase` lee el bloque `InitialLoadout` y `UnlockedAbilities` de `Data/Levels_1_To_10.json` y configura automáticamente:
  - Las posturas de sable disponibles en ese punto de la historia (`Single`, `Double-Bladed`, `Dual-Wield`, `Crossguard`).
  - Los poderes de la Fuerza desbloqueados (`ForcePush`, `ForcePull`, `ForceSlow`, `ForceSlam`, `ForceDash`).
  - Salud máxima, Fuerza máxima, número de estimulantes (`StimCount`) y Puntos de Habilidad pre-asignados (`SkillPointsGranted`) para que el balance de combate sea 100% justo e inmediato.
- **Compatibilidad de Guardado:** Jugar un capítulo mediante el Selector Directo utiliza un perfil de sesión temporal opcional o actualiza los coleccionables en `UStarWarsSaveGame` sin sobrescribir la partida de campaña principal del jugador.
