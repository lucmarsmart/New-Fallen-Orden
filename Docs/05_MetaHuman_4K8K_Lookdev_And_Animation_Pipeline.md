# 05 — MetaHuman 4K/8K Lookdev, Character Pipeline & Native Animation Architecture (Unreal Engine 5.9)

**Proyecto:** Star Wars AAA Action-Adventure (UE 5.9)  
**Referencia Benchmark:** *Star Wars Jedi: Survivor* (objetivo: igualar y superar fidelidad facial, micro-texturas, deformación muscular y fluidez de combate/parkour)  
**Módulo C++ asociado:** `StarWarsUE59` (`Source/StarWarsUE59/Animation/`)

---

## 1. Reemplazo Total del Protagonista por MetaHuman AAA (UE 5.9)

### 1.1 Política de Retiro del Modelo Anterior
Se ejecuta un **REEMPLAZO TOTAL** del protagonista prototipo previo. Ninguna malla ni material del modelo antiguo entra en el build final de UE 5.9:

| Asset Anterior (Deprecado para render final) | Ruta Origen | Acción en UE 5.9 |
|---|---|---|
| `hero_v2_aaa_master.blend` / `hero_v2_for_rig.glb` | `C:\Proyectos\Animaciones AAA\` | **Reemplazado totalmente** por MetaHuman AAA. Se conserva solo como referencia de proporciones/escala. |
| `hero_rigged.fbx` / `hero_rigged.blend` | `C:\Proyectos\Animaciones AAA\` | **Reemplazado totalmente**; su esqueleto se utiliza únicamente como fuente de retargeting para aprovechar clips previos. |
| `tripo_models/head/*`, `body/*`, `upper_body/*` | `C:\Proyectos\Animaciones AAA\tripo_models\` | **Descartados** para el protagonista. Prohibido usar mallas Tripo fragmentadas en personajes humanos jugables. |

### 1.2 Arquitectura del Protagonista MetaHuman (`BP_JediProtagonist_MetaHuman`)
El protagonista se construye íntegramente sobre el pipeline nativo **MetaHuman for Unreal Engine 5.9**, tomando como referencia visual exacta la imagen subida por el usuario (`media_1797884410843_7d24da13.jpg`) más las **3 modificaciones explícitas de diseño** (sin barba, ojos celestes oscuro, expresión valiente y decidida de un Padawan solitario):

1. **MetaHuman Creator & DNA RigLogic (Face Rig):**
   - **Identidad Visual (Referencia `media_1797884410843_7d24da13.jpg`):** Joven adulto humano, **Padawan superviviente de la Orden 66, valiente, decidido y solitario** (complexión humana, tono de piel caucásico natural, constitución atlética media-esbelta).
   - **Modificación Explícita 1 — SIN BARBA (Totalmente afeitado):** Se elimina por completo la barba y la barba incipiente (*stubble*) mostradas en la fotografía de referencia. Mandíbula juvenil, limpia y firme, con textura dérmica de poros finos (cero vello facial ni `Groom` de barba).
   - **Modificación Explícita 2 — OJOS CELESTES OSCURO:** Iris **azul cielo profundo / celeste oscuro**, con córnea húmeda fotorrealista (`IOR 1.376`), estroma radial fibroso con `Parallax Occlusion Mapping`, menisco lagrimal (`Tear Line`) y capilares esclerales sutiles.
   - **Modificación Explícita 3 — COMPORTAMIENTO Y EXPRESIÓN ESTILO CAL KESTIS (*Jedi: Fallen Order*):** Como Padawan superviviente solitario que carga con el peso de la Orden 66 pero avanza con coraje y determinación, el protagonista se comporta y expresa exactamente con la actitud de **Cal Kestis en *Star Wars Jedi: Fallen Order*** sobre `Face_ControlBoard_CtrlRig` y el *Animation Blueprint*:
     - **Determinación serena y coraje:** Cejas firmes y levemente enfocadas (`CTRL_expressions_browDownL/R ≈ 0.14–0.22`), mirada directa y decidida (sin timidez ni nerviosismo), mandíbula firme (`mouthPressD ≈ 0.08`, `jawClench ≈ 0.10`).
     - **Soledad contenida y empatía:** Micro-expresiones sutiles de introspección/peso emocional al explorar ruinas Jedi en solitario, que cambian a calidez genuina al interactuar con su droide compañero `K4-L` o al descubrir ecos de la Fuerza.
     - **Lenguaje corporal ágil estilo *Fallen Order*:** Postura erguida, atlética y lista para la acción (peso equilibrado, mano cerca de la empuñadura en la funda del muslo izquierdo, transiciones ágiles al encender/girar el sable, tensión facial intensa y natural al hacer *parry*, *Force Push/Pull* o aterrizar de saltos).
   - **Cabello:** Pelo corto ondulado y despeinado en tono **castaño arenoso / cobrizo (`sandy/auburn-brown`)** con flequillo ligeramente revuelto cayendo sobre la frente, construido con **Groom Strands reales** en UE 5.9.
   - **Face Rig (RigLogic):** >800 articulaciones faciales + >200 controles FACS (Facial Action Coding System) con soporte nativo para micro-expresiones de determinación silenciosa en exploración, coraje/esfuerzo en combate, melancolía contenida en momentos de soledad y diálogos cinematográficos.
   - **Presupuesto LOD:**
     - `LOD0` (~95k tris cabeza + cuerpo base sin ropa): **Sequencer / Cinemáticas en tiempo real / Close-ups**.
     - `LOD1` (~52k tris): **Gameplay estándar a 60 FPS** (cámara al hombro).
     - `LOD2` (~26k tris): **Vista alejada / Monturas a alta velocidad**.
2. **MetaHuman Animator (MHA) para Lip-Sync y Cinemáticas en Sequencer:**
   - Captura de interpretación facial (vídeo RGB/iPhone TrueDepth o Audio-to-Face de UE 5.9 alimentado con diálogos de voz de ElevenLabs) resuelta directamente a curvas FACS sobre el `Face_ControlBoard_CtrlRig`.
   - Cero vídeos pregrabados: toda cinemática corre en tiempo real dentro de **Level Sequencer** con el mismo `BP_JediProtagonist_MetaHuman` de gameplay, preservando suciedad, lluvia, expresión base cautelosa y empuñadura equipada.
3. **MetaHuman Bodies + Modeling Mode (UE 5.9):**
   - Cuerpo paramétrico **MetaHuman Body** (morfotipo atlético medio-esbelto: `Height 181 cm`, hombros definidos pero juveniles, antebrazos fibrosos visibles bajo las mangas remangadas).
   - Refinamiento en **Modeling Mode** (`Displace`, `Sculpt`, `PolyGroup Edit`, `TransferSkinWeights`) para ajustar el encaje exacto entre el cuerpo MetaHuman, el chaleco asimétrico, la camiseta interior remangada, el brazal de cuero del antebrazo derecho, el cinturón utilitario con funda de muslo izquierda, rodilleras y botas de combate sin penetración ni huecos en cuello o muñecas.
4. **ML Deformer (Deformación Muscular en Tiempo Real):**
   - Plugin `MLDeformerFramework` + `NeuralMorphModel` (UE 5.9) entrenado offline sobre 2,500 poses de combate con sable, escalada y parkour (simuladas con Chaos Flesh / músculo anatómico).
   - **Zonas entrenadas:** Deltoides anterior/lateral, pectorales mayores (tensión en guardia alta/cruzada), trapecios, bíceps/tríceps, braquiorradial/flexores del antebrazo y torsión realista de clavícula y muñeca (eliminando el efecto "caramelo retorcido" en giros de muñeca de 180°).
   - **Presupuesto GPU:** `< 0.35 ms` en LOD0/LOD1; desactivado automáticamente en LOD2+.
5. **Chaos Panel Cloth (Simulación Física de Prendas Secundarias y Correas):**
   - Asset `CA_Jedi_VestAndStraps` (y variante modular opcional para poncho/capa desbloqueable) creado con el grafo **Dataflow** de **Chaos Panel Cloth** en UE 5.9.
   - **Prendas simuladas:** Faldones inferiores de la camiseta/túnica verde-gris, extremos sueltos de la correa diagonal de cuero, cintas/bolsillos secundarios del cinturón y cualquier poncho/capa opcional equipado por el jugador.
   - **Estabilidad en combate rápido:**
     - `PhysicsAsset` dedicado con cápsulas suavizadas en muslos, pelvis, torso y antebrazos.
     - `MaxDistance` pintado por vértice (0 cm en hombros/cintura/costuras del chaleco, 12–45 cm en bordes inferiores de tela y correas sueltas) + `BackstopDistance` y `VelocityScale = 0.65` para evitar interpenetraciones durante volteretas (`Roll`), `Wall-Run` o turbo en Speeder.
     - Respuesta dinámica a campos de viento de `Force Push/Pull` y velocidad del vehículo mediante `ChaosClothComponent->SetWindVelocity()`.

---

## 2. Lookdev Hiperrealista 4K/8K: Rostro, Cuerpo y Vestimenta Jedi

### 2.1 Presupuesto de Texturas y Virtual Texturing (UDIMs)
Todas las texturas usan **Streaming Virtual Texturing (SVT)** en UE 5.9 con compresión `BC7` (Color/ORM) y `BC5` (Normals) para mantener el pool de VRAM controlado sin sacrificar nitidez en primer plano:

| Mapa / Asset | Resolución | Formato | Uso |
|---|---|---|---|
| Rostro Albedo / Cavity / Melanin (`T_Jedi_Face_BaseColor`) | **8192 × 8192 (8K)** | BC7 sRGB | Piel facial caucásica limpia (**sin barba**), pecas tenues, micro-pigmentación |
| Rostro Normal + Micro-Poros (`T_Jedi_Face_Normal`) | **8192 × 8192 (8K)** | BC5 Linear | Relieve primario + poros finos por zona anatómica |
| Animated Wrinkle Maps A/B/C (`T_Jedi_Face_Wrinkle_N/C`) | **4096 × 4096 (4K)** × 3 | BC5 / BC7 | Arrugas dinámicas FACS + flujo sanguíneo |
| Manos y Antebrazos (`T_Jedi_HandsForearms_*`) | **4096 × 4096 (4K)** | BC7 / BC5 | Venas, tendones, nudillos, callos, vello fino en antebrazos remangados |
| Chaleco / Camiseta / Cargo / Cuero / Botas (`T_Jedi_Outfit_*`) | **4096 × 4096 (4K)** UDIM | BC7 / BC5 | Micro-tejido PBR, acolchado acanalado, correas, rodilleras, hebillas, barro y desgaste |
| Detail Normal Maps (`T_Detail_Pore_*`, `T_Detail_Linen_*`, `T_Detail_Leather_*`) | **2048 × 2048 (2K)** Tile | BC5 Linear | Micro-detalle sub-milimétrico a 10 cm de cámara |

### 2.2 Rostro Hiperrealista (Shader `M_MetaHuman_JediFace_Master`)
1. **Poros Multicapa por Zonas Anatómicas (Mask RGBA `T_Jedi_Face_ZoneMask`):**
   - **Canal R (Frente):** Poros finos alargados horizontalmente + líneas de expresión tenues; Roughness base `0.44`.
   - **Canal G (Nariz y Zona T):** Poros más dilatados, mayor producción de sebo (dual-lobe specular con segundo lóbulo `Roughness 0.22`, `Specular 0.58`).
   - **Canal B (Mejillas y Mandíbula — Afeitado Limpio):** Micro-textura porosa fina y piel juvenil **completamente libre de barba y *stubble***; Roughness base `0.47` con transición suave hacia cuello.
   - **Canal A (Labios y Contorno Ocular):** Surcos verticales finos en labios (`Roughness 0.28–0.36`, alta saturación SSS) y piel translúcida fina en párpados.
2. **Animated Wrinkle Maps (Conducidos por FACS y Expresión Decidida):**
   - 3 sets de mapas de arrugas (`Wrinkle_A`: compresión de entrecejo/nariz por concentración o determinación, `Wrinkle_B`: tensión ocular en combate, `Wrinkle_C`: frente elevada/mandíbula abierta en esfuerzo o diálogos).
   - Mezclados en el material mediante curvas `AnimCurve` del Face Rig (`CTRL_expressions_browDownL/R`, `eyeSquintL/R`, `mouthStretchL/R`) afectando simultáneamente **Normal**, **Ambient Occlusion (Cavity)** y **Bloodflow Tint** (enrojecimiento sutil al hacer esfuerzo físico o canalizar la Fuerza).
3. **Piel Juvenil Limpia e Imperfecciones Naturales (Sin Barba):**
   - **Cero barba / cero *stubble***: se descarta cualquier máscara de folículos faciales o Groom de barba presente en versiones previas o en la foto de referencia.
   - Asimetrías naturales sutiles (micro-lunares, ligera variación tonal bajo ojos por fatiga de fuga tras la Orden 66, poros irregulares) para evitar aspecto sintético sin envejecer el rostro.
4. **Subsurface Scattering (SSS) Calibrado a Sable Láser y Luz Solar:**
   - Perfil `SP_JediProtagonist_Skin` (Substrate / Burley Subsurface):
     - `MeanFreePathColor = (0.88, 0.24, 0.14)`, `MeanFreePathDistance = 1.15 cm`, `SurfaceAlbedo = 0.92`.
   - **Protocolo de Calibración Dual en Lookdev Level (`L_Lookdev_Calibration`):**
     - *Prueba A (Sol Directo 100,000 lux — Bioma Desierto):* Verificación de translucidez cálida en cartílago de orejas y aletas nasales sin aspecto ceroso.
     - *Prueba B (Hoja de Sable a 25 cm — Luz Cian/Azul/Verde/Roja intensa en cueva oscura):* Ajuste de `DualLobeRoughness` y `Specularity` para que el brillo del plasma ilumine el micro-relieve de poros y gotas de sudor sin quemar el SSS ni volver la piel plástica.
5. **Ojos Fotorrealistas — Celestes Oscuro (`M_Jedi_Eye_Refractive`):**
   - **Color del iris (Modificación explícita):** **Azul cielo profundo / celeste oscuro (`celestes oscuro`)**, con gradiente límbico oscuro que refuerza la mirada intensa, resuelta y solitaria del Padawan.
   - **Córnea húmeda:** Capa externa transparente con `IOR = 1.376`, `Roughness = 0.02`, reflejando nítidamente la hoja del sable láser y el entorno con Lumen Reflections.
   - **Iris fibroso con paralaje:** Textura 2K de fibras estromales radiales con `Parallax Occlusion Mapping` de cámara anterior y cáusticas internas reactivas a la luz direccional.
   - **Tear Line & Eye Occlusion:** Malla de menisco lagrimal (`M_Eye_TearLine`) en borde palpebral inferior + malla de sombra ambiental suave (`M_Eye_Occlusion`) bajo el párpado superior.
   - **Esclerótica:** Micro-vasos capilares sutiles hacia el canto interno/externo, tono marfil natural (nunca blanco puro `#FFFFFF`).
6. **Groom Strands (`Groom_Jedi_Hair`, `Eyebrows`, `Eyelashes` — Sin Barba):**
   - **Cabello:** Estilo corto ondulado y despeinado en tono **castaño arenoso / cobrizo (`sandy/auburn-brown`)** con flequillo ligeramente revuelto cayendo sobre la frente, fiel a `media_1797884410843_7d24da13.jpg`.
   - Exportado en **Strands reales** en Alembic (`.abc`, ~48,000 guías/hebras en LOD0, reducción progresiva a 18,000 en LOD1 y Hair Cards en LOD2).
   - **Cejas y pestañas:** Groom dedicado en tono castaño arenoso/oscuro acorde al cabello, con expresividad completa en el sesgo FACS valiente y decidido. **Sin `Groom_BeardStubble`.**
   - Shader **Marschner Hair** con doble lóbulo especular (R + TRT), brillo anisotrópico tangencial a la hebra, variación de melanina por hebra (`RandomMelanin 0.08`) y simulación física Chaos Hair (rigidez de raíz `0.85`, flequillo y puntas sueltas reactivas a saltos, viento y Force Push).

### 2.3 Anatomía Hiperrealista de Manos y Antebrazos
Al ser visibles permanentemente cerca de la cámara al empuñar el sable láser y en cinemáticas de interacción con Holocrones:
- **Venas y Tendones Dinámicos:** Mapa de desplazamiento/normal de venas dorsales y tendones extensores modulado por el parámetro escalar `GripTension` (0.0 relajado → 1.0 empuñando sable o escalando) conducido desde `UJediAnimInstance`.
- **Nudillos y Articulaciones:** Pliegues concéntricos en falanges con cavity darkening y menor SSS en nudillos tensados.
- **Micro-vello y Callosidades:** Vello fino en dorso de mano/antebrazo (Groom ligero LOD0 + mapa de micro-sombra), callos endurecidos (`Roughness +0.18`, tono ligeramente amarillento/desgastado) en la almohadilla de la palma y base del pulgar/índice por fricción con la empuñadura metálica.
- **Uñas:** Máscara de material diferenciada con lúnula pálida, `Roughness 0.22` y especularidad sutil.

### 2.4 Vestimenta Exacta de Referencia (`media_1797884410843_7d24da13.jpg`) — PBR 4K (`M_Jedi_Outfit_Master`)
Desglose por capas exactas del atuendo de superviviente de la imagen subida por el usuario, todas con texturas UDIM **4K** (`BC7`/`BC5`) y `Detail Normal Maps` 2K:

1. **Chaleco Asimétrico de Cuero Envejecido (Verde Oliva Oscuro / Carbón):**
   - Cierre de **cremallera asimétrica** envejecida con micro-dientes metálicos y desgaste en la tapeta frontal.
   - **Paneles acanalados / acolchados** en hombros y caderas inferiores con mapa de altura/normal profundo y costura perimetral.
   - Rayaduras de borde (*edge wear*), grano de cuero/piel sintética curtida (`Roughness 0.38` en bordes pulidos por roce, `0.72` en pliegues con polvo).
2. **Correa Diagonal de Pecho (Cuero Marrón Oscuro):**
   - Cruza desde el **hombro derecho hacia el torso**, con hebillas metálicas envejecidas, costuras visibles y tensión física sobre el chaleco.
3. **Camiseta / Túnica Interior de Manga Larga Remangada (Verde Oliva-Gris):**
   - Tejido de algodón/lino rústico con `DetailTile = 28.0`, `FuzzAmount = 0.35`, `Roughness 0.78–0.92`.
   - **Mangas remangadas** hasta medio antebrazo, dejando expuestos antebrazos con venas, tendones y micro-vello fino (`T_Jedi_HandsForearms_*`).
4. **Brazal / Muñequera de Cuero Oscuro (Antebrazo Derecho):**
   - Guardamuñecas de cuero grueso oscuro ajustado sobre el antebrazo derecho, con marcas de roce, correas y remaches desgastados.
5. **Cinturón Utilitario con Tachuelas (Cuero Marrón Oscuro):**
   - Hebilla central **rectangular metálica grande y desgastada** (`Metalness 0.90` en aristas expuestas, `0.0` en óxido/suciedad; `Roughness 0.32–0.68`).
   - Tachuelas metálicas distribuidas en la banda y **bolsillos/cartucheras (*pouches*)** de cuero moldeado con tapas y remaches.
6. **Funda / Correa de Muslo Izquierdo (Holster del Sable de Luz):**
   - Correa de cuero ajustada alrededor del muslo izquierdo que sostiene la empuñadura metálica del sable láser contra la pierna cuando está apagado (`Saber_HolsterLeftThigh`).
7. **Pantalones Cargo (Azul Marino-Carbón Descolorido):**
   - Tela gruesa (*twill*) con costuras reforzadas en relieve, bolsillos laterales con solapa y desgaste cromático en muslos y pliegues.
   - **Rodilleras pesadas redondas y desgastadas:** Capa protectora rígida/semi-rígida con arañazos de impacto, rozaduras y polvo acumulado.
8. **Botas Altas de Combate Oscuras y Desgastadas:**
   - Múltiples **correas horizontales con hebillas metálicas**, grietas de flexión en empeine, suela gruesa con barro seco incrustado y desgaste contextual desde `BootHeightMask`.
- **Desgaste Contextual Integrado:** Máscaras de barro seco en bajos de pantalones/botas, polvo en hombros/rodilleras y manchas de hollín de combate.

### 2.5 Parámetros Dinámicos de Material Instance por Clima y Planeta (`MPC_EnvironmentWeather`)
Todos los materiales de piel, cabello y ropa heredan los parámetros globales de `MPC_EnvironmentWeather` + overrides por instancia en `MI_Jedi_Protagonist_*`:

| Parámetro | Tipo | Rango | Efecto Visual en Piel, Cabello y Ropa |
|---|---|---|---|
| `WetnessAmount` | Scalar | `0.0 – 1.0` | Oscurece albedo de tela hasta `-45%` (`WetAlbedoDarken`), reduce `Roughness` de piel a `0.15` y cuero a `0.18`, incrementa especularidad y agrupa hebras de Groom. |
| `RainDropRippleIntensity` | Scalar | `0.0 – 1.0` | Activa normal animada de impactos de gotas en hombros/capa y gotas deslizándose (`WaterDripFlowSpeed`) en rostro y antebrazos. |
| `DustCoverage` | Scalar | `0.0 – 1.0` | Acumula polvo/arena/ceniza/escarcha mediante proyección triplanar superior (`WorldUpMask`) y máscara de altura desde las botas (`BootHeightMask`). |
| `DustColorTint` | Vector4 | RGB | Tinte por planeta: Arena ocre (Planeta desértico), Ceniza gris volcánica (Planeta forja), Escarcha blanca (Glaciar), Esporas verdosas (Selva). |
| `EmberSootIntensity` | Scalar | `0.0 – 1.0` | Hollín temporal tras parries/explosiones que se limpia gradualmente o al entrar en agua/lluvia. |
| `SaberProximityGlow` | Vector4 | RGB + Int | Refuerzo opcional de rebote especular/subsuperficial cuando la hoja está encendida cerca del rostro/manos. |

---

## 3. Pipeline Nativo de Animación en Unreal Engine 5.9

### 3.1 Control Rig (`CR_Jedi_FullBody` y `CR_Jedi_ProceduralIK`)
- **Backwards Solve:** Configurado para hornear cualquier `AnimSequence` (de Mixamo, Cascadeur o `C:\Proyectos\Animaciones AAA`) directamente a controles manipulables en UE 5.9 sin regresar a Blender/Maya.
- **Capas Aditivas (Additive Animation Layers):** Permiten ajustar inclinación de torso, rotación de muñeca para alinear la hoja del sable, seguimiento visual (`Head/Eye LookAt` hacia el enemigo fijado o punto de interés narrativo) y respiración acelerada según estamina/salud.
- **Sequencer Animation Mode:** Utilizado para pulir transiciones de entrada/salida de cinemáticas y coreografías de Finishers directamente sobre el nivel real con iluminación Lumen activa.

### 3.2 Motion Matching + Pose Search Databases + Chooser Tables (Basado en GASP UE 5.9)
Se adopta y extiende la arquitectura del **Game Animation Sample Project (GASP)** de UE 5.9:
- **Motion Trajectory Component (`UCharacterTrajectoryComponent`):** Genera trayectoria pasada (0.5 s) y predicha futura (0.8 s) alimentando el nodo **Motion Matching** en `ABP_JediProtagonist`.
- **Chooser Table Maestra (`CHT_Jedi_Locomotion`):** Evalúa en tiempo real las variables expuestas por `UJediAnimInstance` (`CurrentStance`, `CurrentGait`, `bIsInCombat`, `bIsBlocking`, `bIsWallRunning`, `bIsMounted`, `bIsCrouching`) y selecciona automáticamente la **Pose Search Database** activa:
  - `PSD_Jedi_Unarmed_Exploration`: Caminar, trotar, sprint, pivotes 90°/180°, frenadas, arranques, saltos y aterrizajes suaves/duros.
  - `PSD_Jedi_Combat_SingleBlade` / `DoubleBladed` / `DualWield` / `Crossguard`: Desplazamiento en guardia (strafe 8 direcciones con target lock), trote táctico con sable encendido, giros 180° manteniendo la hoja segura fuera del cuerpo.
  - `PSD_Jedi_Traversal`: Wall-Run izquierdo/derecho, salto entre paredes, escalada de salientes (`Ledge Climb / Shimmy`), descenso en tirolesa (`Zipline`) y deslizamiento en pendientes.
  - `PSD_Jedi_Mounted`: Postura adaptativa en montura biológica (absorción de galope y salto) y en Speeder repulsor (inclinación aerodinámica y drift).
- **Schema (`PSS_Jedi_Standard`):** Canales de trayectoria (Posición + Facing a 0.15s, 0.35s, 0.60s) + canales de pose (`foot_l`, `foot_r`, `pelvis`, `hand_r` con peso extra en combate para evitar snaps bruscos del sable).

### 3.3 Aprovechamiento de Animaciones Reales Verificadas (`C:\Proyectos\Animaciones AAA`) y Herramientas Externas
Inventario verificado en disco dentro de `C:\Proyectos\Animaciones AAA\` — no se descarta el trabajo previo de animación; se integra mediante exportación FBX 60 FPS + limpieza en Cascadeur + retargeting a MetaHuman:

#### A. Clips Divididos de Acción (`acciones/`), Mocap (`mocap_json/`) y Proyectos Blender (`proyectos_animaciones/`)
Cada una de las **10 acciones** posee su trío exacto verificado (`.mp4` en `acciones/`, `.json` en `mocap_json/` y `.blend` en `proyectos_animaciones/`):

| Clip Verificado en `C:\Proyectos\Animaciones AAA` | Destino en UE 5.9 (`/Game/Characters/Jedi/Animations/`) | Uso en Pipeline |
|---|---|---|
| `02_force_push` (`acciones/*.mp4`, `mocap_json/*.json`, `proyectos_animaciones/*.blend`) | `AM_Jedi_ForcePush` | Anim Montage con Layered Blend desde `spine_01` (permite caminar mientras empuja). |
| `03_sprint` & `14_corrida_a_toda_velocidad` (trío `.mp4`/`.json`/`.blend`) | `PSD_Jedi_Unarmed_Exploration` | Ciclos de sprint alimentando Motion Matching. |
| `04_ataque_pesado_sable` (trío `.mp4`/`.json`/`.blend`) | `AM_Jedi_HeavyAttack_01` | Montage con `EnableRootMotion = true` + `AnimNotifyState_SaberTrace`. |
| `05_combo_sable` (trío `.mp4`/`.json`/`.blend`) | `AM_Jedi_LightCombo_01..04` | Seccionado en 4 montages encadenables con `EnableRootMotion = true`. |
| `06_parry_bloqueo` (trío `.mp4`/`.json`/`.blend`) | `AM_Jedi_BlockLoop` / `AM_Jedi_ParryDeflect` | Bloqueo aditivo en `spine_01` + Parry con Hitstop y chispas. |
| `12_doble_salto` (trío `.mp4`/`.json`/`.blend`) | `AS_Jedi_DoubleJump` | Estado aéreo de salto doble acrobático (Force Jump). |
| `13_trote_sin_espada` & `15_trote_con_espada` (trío `.mp4`/`.json`/`.blend`) | `PSD_Jedi_Unarmed` / `PSD_Jedi_Combat_SingleBlade` | Ciclos de trote (Jog) con y sin sable. |
| `16_corrida_con_sable` (trío `.mp4`/`.json`/`.blend`) | `PSD_Jedi_Combat_SingleBlade` | Sprint con sable activo (hoja hacia atrás para legibilidad). |

#### B. Vídeos Largos de Gameplay (`clips/` — 6 archivos verificados)
Fuente para extracción mocap de escalada, parkour, wall-run y esquives mediante **DeepMotion / Plask**:
- `clips/01_force_push_y_combate_inicial.mp4`
- `clips/02_bloqueo_parry_esquive.mp4`
- `clips/03_escalada_y_tirolesa.mp4`
- `clips/04_escalada_salientes_y_deslizamiento.mp4`
- `clips/05_caminar_correr_y_combate.mp4`
- `clips/06_escalada_sprint_y_wall_run.mp4`

#### C. Librería Secundaria Blender/Tripo (`proyectos_animaciones_tripo/` — 8 archivos verificados)
Usada únicamente como referencia base de locomoción y librería secundaria para enemigos humanos modulares (sin usar mallas Tripo en el protagonista):
- `01_cast_a_spell.blend`, `02_fall.blend`, `03_flip.blend`, `04_idle.blend`, `05_jump.blend`, `06_run.blend`, `07_slash.blend`, `08_walk.blend`.

- **Complementos Externos:**
  - **Mixamo:** Base gratuita de locomoción secundaria, caídas, rodadas y ataques para los 20+ enemigos humanos modulares.
  - **DeepMotion / Plask:** Conversión de los 6 vídeos de `clips/` (especialmente `03_escalada_y_tirolesa.mp4`, `04_escalada_salientes_y_deslizamiento.mp4`, `06_escalada_sprint_y_wall_run.mp4`) a FBX esquelético.
  - **Cascadeur:** Pulido obligatorio de física balística, centro de masa, peso de impacto y arcos de espada en combos, saltos, esquivas y finishers antes de importar a UE 5.9.

### 3.4 IK Rig e IK Retargeter (MetaHuman ↔ Manny/Quinn)
- **IK Rigs configurados:**
  - `IK_MetaHuman_Jedi`: Root en `root`, Retarget Root en `pelvis`, cadenas `Spine` (`spine_01..05`), `Head` (`neck_01..head`), `LeftArm`/`RightArm` (clavícula a mano + dedos), `LeftLeg`/`RightLeg` (muslo a bola del pie), y huesos IK (`ik_foot_root`, `ik_hand_root`, `ik_hand_gun` mapeado al socket del sable).
  - `IK_UE5_Manny` / `IK_Mixamo` / `IK_BlenderHero`.
- **IK Retargeters (`RTG_Manny_To_MetaHuman`, `RTG_Mixamo_To_MetaHuman`, `RTG_BlenderHero_To_MetaHuman`):**
  - `Translation Mode = Globally Scaled` en `pelvis` para respetar la estatura real del MetaHuman.
  - `IK Goal` activado en pies y manos con `Blend to Source = 1.0` en manos cuando empuña sable a dos manos para evitar separación de muñecas.
  - `Root Motion` transferido explícitamente en el canal `root` (sin hornear desplazamiento en `pelvis`).

---

## 4. Reglas Obligatorias de Animación de Combate e Integración C++

### 4.1 Reglas Estrictas del AnimGraph (`ABP_JediProtagonist` ← `UJediAnimInstance`)
1. **EnableRootMotion Obligatorio en Acciones Comprometidas:**
   - Todos los ataques ligeros/pesados, esquivas cortas (`Step-Dodge`), volteretas (`Roll`), contraataques de Parry y Finishers DEBEN tener `bEnableRootMotion = true` y `RootMotionRootLock = RefPose` en sus `AnimSequence`.
   - `UJediAnimInstance::SyncRootMotionState()` detecta automáticamente si el Montage activo posee Root Motion y expone `bIsRootMotionActive` y `RootMotionWeight` para desactivar el Foot IK y evitar conflictos de desplazamiento.
2. **Layered Blend Per Bone desde `spine_01`:**
   - El nodo `Layered blend per bone` tiene configurado `BranchFilter[0].BoneName = "spine_01"`, `BlendDepth = 0`, `bMeshSpaceRotationBlend = true`.
   - Permite correr, esquivar o caminar en dirección arbitraria con las piernas (Motion Matching) mientras el tren superior ejecuta bloqueo continuo, postura de sable, lanzamiento de Force Push/Pull o desvío de disparos bláster.
   - Durante ataques con Root Motion o Finishers, `UpperBodyBlendAlpha` interpola suavemente a `0.0` para devolver control total al cuerpo completo.
3. **Foot IK en Escaleras, Pendientes y Terreno Irregular:**
   - Ejecutado en C++ en `UJediAnimInstance::UpdateFootIK()`: lanza `LineTraceSingleByChannel` desde `foot_l` y `foot_r` hacia abajo (`FootIKTraceDownDistance = 55 cm`), calcula `PelvisOffsetZ` usando el pie más bajo (evitando piernas flotando o rodillas hiperextendidas) y alinea Pitch/Roll de cada pie al `ImpactNormal` (clampeado a `±35°`).
   - Se desactiva limpiamente (`Alpha → 0`) en el aire, durante `Wall-Run`, montado o en Finishers con Root Motion.
4. **Hand IK Contextual (Sable 1/2 Manos, Riendas de Montura y Salientes):**
   - `EJediHandIKMode::TwoHandedSaber`: Coloca `ik_hand_l` en el socket `Saber_OffHandGrip` de la empuñadura activa para posturas `SingleBlade`, `DoubleBladed` y `Crossguard`; se desactiva automáticamente en `DualWield` y `Unarmed`.
   - `EJediHandIKMode::MountReins`: Ancla ambas manos a `Mount_LeftRein` / `Mount_RightRein` en monturas biológicas o manillares del Speeder.
   - `EJediHandIKMode::LedgeClimb`: Posiciona manos sobre los puntos de agarre calculados por el detector de salientes.
5. **Anim Notify States & Hitstop (`UAnimNotifyState_SaberTrace`):**
   - Trazado de colisión del sable con **sub-stepping dinámico adaptativo** (`MinSubSteps = 2`, `MaxSubSteps = 12`, `MaxTipStepDistanceCm = 12.0f`) interpolando base y punta de la hoja entre el frame anterior y el actual.
   - Garantiza **cero tunneling** incluso en giros rápidos a 30 FPS, 60 FPS o 120 FPS, usando estado por instancia (`TMap<TWeakObjectPtr<USkeletalMeshComponent>, FSaberTraceRuntimeState>`) para ser 100% seguro cuando múltiples enemigos Jedi/Inquisidores comparten el mismo Montage.
   - Notifica tanto impactos de combate (enemigos/parry/Hitstop `0.05x` durante `0.06s`) como contacto físico con el entorno (paredes, suelos metálicos) para disparar chispas Niagara y Decals incandescentes.

### 4.2 Checklist de Validación AAA frente a *Star Wars Jedi: Survivor*
- [x] Protagonista 100% MetaHuman UE 5.9 (Face Rig + MHA + ML Deformer `< 0.35 ms` + Chaos Panel Cloth).
- [x] Fidelidad exacta a la referencia (`media_1797884410843_7d24da13.jpg`) con las **3 modificaciones explícitas**: **sin barba** (afeitado limpio), **ojos celestes oscuro** (`IOR 1.376` + POM + tear line) y **expresión nerviosa/tímida** (sesgo FACS + postura resguardada).
- [x] Cabello castaño arenoso/cobrizo ondulado y despeinado con flequillo sobre la frente en **Groom Strands reales** (sin `Groom_BeardStubble`).
- [x] Atuendo PBR 4K exacto: chaleco asimétrico verde oliva-carbón acolchado, correa diagonal marrón de pecho, camiseta oliva-gris remangada, brazal derecho de cuero, cinturón utilitario con hebilla metálica/tachuelas/*pouches*, funda en muslo izquierdo, pantalones cargo azul marino-carbón con rodilleras redondas desgastadas y botas altas de combate con correas y hebillas.
- [x] Texturas 8K rostro / 4K manos y ropa con poros por zona, Wrinkle Maps animados y SSS calibrado a sable/sol.
- [x] Parámetros dinámicos de lluvia, humedad, barro, polvo y ceniza por planeta vía `MPC_EnvironmentWeather`.
- [x] Motion Matching + Pose Search + Chooser Tables (GASP) + inventario verificado real de `C:\Proyectos\Animaciones AAA\` (6 `clips/`, 10 `acciones/` + 10 `mocap_json/` + 10 `proyectos_animaciones/`, 8 `proyectos_animaciones_tripo/`).
- [x] `UJediAnimInstance` y `UAnimNotifyState_SaberTrace` implementados en C++ limpio (`STARWARSUE59_API`) listos para compilación en UE 5.9.
