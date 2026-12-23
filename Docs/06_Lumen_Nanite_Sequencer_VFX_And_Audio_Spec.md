# 06 — Especificación AAA de Iluminación (Lumen), Nanite, Sequencer, Niagara VFX y Audio (MetaSounds + Quartz) en Unreal Engine 5.9

> **Proyecto:** *Star Wars: Ash of the Archive* (`StarWarsUE59`)  
> **Motor:** Unreal Engine 5.9 (DirectX 12 / Shader Model 6)  
> **Estándar Objetivo:** Igualar y superar a *Star Wars Jedi: Survivor* en coherencia lumínica narrativa, reactividad física del sable de luz, fluidez cinematográfica en tiempo real y diseño sonoro procedimental a **60 FPS constantes** (1440p/4K con TSR).  
> **Archivos Vinculados:**
> - `Config/DefaultEngine.ini`
> - `Source/StarWarsUE59/VFX/LightsaberVFXComponent.h` / `.cpp`
> - `Source/StarWarsUE59/Audio/DynamicMusicAndSaberAudioComponent.h` / `.cpp`

---

## 1. Arquitectura Gráfica en Unreal Engine 5.9 (`DefaultEngine.ini`)

Toda la configuración del pipeline gráfico está declarada y activa en `Config/DefaultEngine.ini` sobre **D3D12 + Shader Model 6 (`PCD3D_SM6`)**:

| Subsistema UE 5.9 | Configuración Activa | Propósito AAA |
| :--- | :--- | :--- |
| **Lumen Global Illumination** | `r.DynamicGlobalIlluminationMethod=1`, `r.Lumen.TraceMeshSDFs=1`, `r.Lumen.ScreenProbeGather.RadianceCache.ProbeResolution=32` | Rebote difuso en tiempo real desde la luz solar, cristales Kyber, fuego y la hoja del sable sin horneado estático (`r.AllowStaticLighting=False`). |
| **Lumen Reflections** | `r.ReflectionMethod=1`, `r.Lumen.Reflections.MaxRoughnessToTrace=0.45`, `r.Lumen.TranslucencyReflections.FrontLayer.EnableForProject=True` | Reflejos nítidos de sables y explosiones sobre armaduras imperiales, beskar, charcos de lluvia y suelos metálicos. |
| **Hardware Ray Tracing (Opcional)** | `r.RayTracing=True`, `r.Lumen.HardwareRayTracing=False` (base 60fps), conmutable en caliente a `True` + `LightingMode=2` (Hit Lighting) | Compatibilidad fluida en GPUs gama media vía Software Ray Tracing (Mesh Distance Fields) y fidelidad fotográfica en RTX 40/50 y RDNA3+. |
| **Nanite + Tessellation/Displacement** | `r.Nanite=1`, `r.Nanite.AllowTessellation=1`, `r.Nanite.Tessellation=1`, `r.Nanite.AllowMaskedMaterials=1`, `r.Nanite.MaxPixelsPerEdge=1.0` | Geometría virtualizada sin popping de LOD + desplazamiento real en acantilados, relieves de templos Jedi, nieve, arena y arquitectura imperial. |
| **Virtual Shadow Maps (VSM)** | `r.Shadow.Virtual.Enable=1`, `SMRT.RayCountDirectional=8`, `MaxPhysicalPages=4096` | Sombras con penumbra físicamente precisa desde largas distancias hasta primeros planos de rostro MetaHuman. |
| **Substrate / PBR** | `r.Substrate=True`, `r.Substrate.BytesPerPixel=80`, `r.Substrate.RoughRefraction=True` | Capas físicas reales: barniz húmedo sobre telas Jedi, oxidación sobre acero imperial, refracción interna en cristales Kyber y escudos de energía. |
| **Exponential Height Fog + Volumetric Fog** | `r.VolumetricFog=1`, `GridPixelSize=8`, `GridSizeZ=128`, `r.HeterogeneousVolumes=1`, `r.SupportSkyAtmosphereAffectsHeightFog=True` | Rayos crepusculares (God Rays) físicos, dispersión lumínica del sable en niebla/lluvia y humo volumétrico real. |
| **MetaHuman / Virtual Texturing / TSR** | `r.SkinCache.CompileShaders=True`, `r.HairStrands.Strands=1`, `r.VirtualTextures=True`, `r.AntiAliasingMethod=4` | Soporte completo para texturas 4K/8K, Groom Strands, ML Deformer y superresolución temporal TSR sin ghosting. |
| **DBuffer Decals** | `r.DBuffer=True`, `r.EarlyZPass=3` | Permite que las quemaduras del sable sobrescriban albedo, rugosidad y normal map correctamente incluso bajo iluminación indirecta Lumen. |

### Perfiles de Escalabilidad (Menú de Opciones Gráficas)

| Preset | Lumen RT | Volumetric Fog Grid | VSM SMRT Rays | TSR Screen % | Objetivo |
| :--- | :--- | :--- | :--- | :--- | :--- |
| **Medium** | Software RT (`DownsampleFactor=24`) | `GridPixelSize=16`, `GridSizeZ=64` | 4 rayos | 67% | 60 FPS @ 1080p |
| **High (Base)** | Software RT (`DownsampleFactor=16`) | `GridPixelSize=8`, `GridSizeZ=128` | 8 rayos | 75% | 60 FPS @ 1440p |
| **Epic** | Hardware RT (`LightingMode=0` Surface Cache) | `GridPixelSize=8`, `GridSizeZ=128` | 8 rayos | 85% | 60 FPS @ 1440p-4K |
| **Cinematic RT** | Hardware RT (`LightingMode=2` Hit Lighting) | `GridPixelSize=4`, `GridSizeZ=160` | 12 rayos | 100% | 30-60 FPS @ 4K |

---

## 2. Guía de Iluminación Narrativa con Lumen por Bioma/Planeta

Para eliminar la necesidad de flechas flotantes artificiales o pintura amarilla invasiva, la iluminación Lumen actúa como **brújula diegética** del jugador:

### 2.1 Gramática Lumínica Universal (Guiado vs. Peligro)

1. **Rutas de Parkour, Exploración y Santuarios Jedi (Luz Guía):**
   - **Temperatura:** Cálida natural (`3800K–5400K`) para luz solar/antorchas/braseros o **Cian-Ámbar Kyber** (`#4CE0FF` / `#FFCA6B`) para reliquias antiguas.
   - **Aplicación en nivel:**
     - **Rayos de sol volumétricos** (`DirectionalLight` con `VolumetricScatteringIntensity=1.5–2.8` y `ScatteringDistribution=0.65`) cortando grietas de techos para señalar exactamente la plataforma de salto, pared de *wall-run* o tirolesa.
     - **Cristales Kyber incrustados y balizas de piedra Jedi** colocados en cornisas escalables y salidas de cuevas, inyectando rebote suave vía Lumen GI sin quemar la exposición.
     - **Acentos especulares:** humedad o musgo claro en bordes escalables que capturan el brillo del `SkyLight`.
2. **Zonas de Peligro, Patrullas Imperiales e Inquisición (Luz de Amenaza):**
   - **Temperatura:** Fría estéril (`8000K–10500K` acero azulado) en pasillos imperiales, contrastada con **Rojo Escarlata / Carmesí** (`#FF1818`, `1800K` saturado) en alarmas, escáneres láser, barreras de seguridad y sables de Inquisidores.
   - **Aplicación en nivel:** Contraluces fuertes (rim lighting) detrás de escuadrones y jefes para siluetas legibles instantáneamente al entrar a una arena; parpadeo de emergencia en zonas de emboscada.
3. **Iluminación Dinámica del Sable de Luz (Lumen Live Bounce):**
   - `ULightsaberVFXComponent` acopla un `UPointLightComponent` tubular (`SourceRadius=3.5 cm`, `SourceLength=110 cm`, `Intensity=4500 cd`, `AttenuationRadius=320 cm`, `VolumetricScatteringIntensity=1.35`) con micro-parpadeo orgánico a `34 Hz` (o `74 Hz` en cristales inestables).
   - En cuevas oscuras y tormentas, encender el sable ilumina físicamente el entorno cercano, genera reflejos especulares en ojos y piel del protagonista MetaHuman (Subsurface Scattering facial en tiempo real) y rebota el color Kyber en las paredes vía Lumen.

### 2.2 Matriz de Iluminación Narrativa por Bioma/Planeta (10 Niveles Canónicos)

Alineada 1:1 con `Docs/01_Architecture_And_10_Levels_Bible.md` y `Data/Levels_1_To_10.json`:

| Nivel / Planeta y Perfil Lumen | Bioma y Atmósfera | Directional Light (Lux / Kelvin) | Exponential & Volumetric Fog | Luz Guía (Parkour / Ruta) | Luz de Peligro (Imperial / Amenaza) |
| :--- | :--- | :--- | :--- | :--- | :--- |
| **01. Bracca** (`Lumen_Bracca_AcidRain_AmberGuides`) | Astillero de desguace industrial / Noche de lluvia ácida | `16,000 lux` / `7400K` (luna tormentosa) | Lluvia ácida + bruma industrial, `FogDensity=0.028`, `WeatherWetness=0.90` | Balizas ámbar de soldadura (`2900K`) y pasarelas iluminadas marcando *wall-run* y escape hacia la *Aegis-9* | Reflectores fríos (`9500K`) de cañoneras imperiales + bengalas y alarmas rojas de la Inquisición |
| **02. Bogano** (`Lumen_Bogano_GoldenSunbeams_CyanKyber`) | Mesetas calizas barridas por el viento / Ruinas Jedi sumergidas | `92,000 lux` / `4800K` | Niebla baja cálida en cañones, `FogDensity=0.014`, `Albedo=#E2CFA8` | Rayos de sol dorados cortando bóvedas + cristales Kyber cian guiando saltos del Korrak y cornisas | Sombras profundas de la Aguja Sumergida + pulsos ámbar/rojo de energía del Guardián Constructo MK-IV |
| **03. Felucia** (`Lumen_Felucia_BiolumeViolet_WarmSunshafts`) | Selva fúngica bioluminiscente / Pantanos de dosel | `34,000 lux` / `5100K` | Niebla húmeda violácea-esmeralda, `FogHeightFalloff=0.14`, `Scattering=0.68` | Rayos solares cálidos entre hongos gigantes + lianas y esporas cian/doradas marcando rutas del Vexar | Esporas tóxicas magenta oscuro + barridos láser rojos de patrullas y droides exploradores |
| **04. Lothal** (`Lumen_Lothal_OchreDusk_MoltenFurnace`) | Estepa industrial / Complejo de Fundición de Plasma | `58,000 lux` / `3900K` (atardecer ocre) | Polvo de estepa exterior + smog caliente interior, `VolumetricExtinction=0.035` | Balizas ámbar de convoy y rayos crepusculares en rampas del Speeder *Valkyrie-7* y vigas de parkour | Columnas de luz acero-fría (`9200K`) + resplandor carmesí de hornos de plasma y sensores del AT-ST Ironclad-9 |
| **05. Tatooine** (`Lumen_Tatooine_TwinSun_SandstormHeat`) | Mar de Dunas de soles gemelos / Cañones de arenisca roja | `120,000 lux` / `5400K` + sol secundario `4100K` | Calima térmica y tormenta de arena volumétrica, `SkyAtmosphere Mie=0.009` | Telas reflectantes al viento y arcos de arenisca bañados en sol dorado guiando el *Valkyrie-7* | Fogonazos de cazas TIE + contraluces oscuros y sables carmesí de La Décima Hermana en el Cañón del Mendigo |
| **06. Ilum** (`Lumen_Ilum_BlizzardBlue_KyberCaustics`) | Glaciar zafiro fracturado / Cavernas de cristales Kyber | `88,000 lux` / `7200K` | Ventisca volumétrica densa, `Albedo=#CFE6FF`, cáusticas Kyber en cavernas | Vetas de cristales Kyber turquesa/dorado bajo el hielo marcando rutas del Boreal y grietas de escalada | Focos de perforación imperiales rojo neón contrastando violentamente contra la nieve blanca |
| **07. Dathomir** (`Lumen_Dathomir_CrimsonSky_EmeraldFog`) | Cañones de basalto carmesí / Pantanos de niebla esmeralda | `40,000 lux` / `3100K` (cielo carmesí) | Niebla pantanosa esmeralda baja, `LocalFogVolumes` sobre ciénagas | Antorchas rituales cálidas y rutas de piedra elevada para el anfibio Siltback y nodos Kyber purificados | Resplandor corrupto verde-ácido / carmesí de los Acólitos Oscuros y grietas del Lado Oscuro |
| **08. Corellia** (`Lumen_Corellia_OrbitalSteel_AmberBeacons`) | Astillero orbital de alta atmósfera / Gravedad parcial | `75,000 lux` / `6500K` (sol orbital duro) | Bruma estratosférica tenue + chispas de soldadura de cascos | Balizas de acoplamiento ámbar (`3000K`) y líneas de guía en el casco del Destructor para el *Valkyrie-7* | Luces de descompresión rojo estroboscópico + miras láser de francotiradores y escuadrón de Krall-09 |
| **09. Moraband** (`Lumen_Moraband_ObsidianDark_SaberDynamicGI`) | Valle volcánico de arena negra / Catacumbas Sith antiguas | `14,000 lux` / `2800K` (exterior) / `0 lux` (catacumbas) | Ceniza volcánica + oscuridad densa interior con `HeterogeneousVolumes` | **Lumen Dynamic GI del propio sable de luz del jugador** + glifos dorados ancestrales de los nodos 8 y 9 | Reflejos especulares sobre obsidiana negra + llamas Sith carmesí y espectro eléctrico de Darth Velor |
| **10. Tython** (`Lumen_Tython_StormGoldenShafts_KyberCoreGI`) | Montañas de tormenta mística / Ciudadela Kyber flotante | `62,000 lux` / `4900K` entre nubes de tormenta | Tormenta volumétrica + polvo energético flotante alrededor del Núcleo | Haces dorados de tormenta rompiendo nubes + puente luminoso Kyber guiando asalto Korrak + *Valkyrie-7* | Bombardeo orbital imperial + choque de luz azul/dorada del Archivo contra sables carmesí de Lord Malakor |

---

## 3. Especificación de Cinemáticas en Tiempo Real (UE 5.9 Sequencer + Cine Camera Actor)

### 3.1 Política Estricta: Cero Videos Pregrabados / Cero IA de Video
- **PROHIBICIÓN ABSOLUTA** de archivos `.mp4`, `.bik` o secuencias generadas externamente por IA de video para cinemáticas narrativas.
- El 100% de las cinemáticas corren **en tiempo real dentro de Unreal Engine 5.9 mediante Level Sequencer**.
- **Ventajas AAA directas sobre pre-renders:**
  1. Se conserva exactamente el color de cristal Kyber, empuñadura, vestimenta, cicatrices, barro/lluvia (`WeatherWetness`) y postura del protagonista MetaHuman 4K/8K.
  2. Iluminación Lumen, reflejos, Chaos Cloth y Groom Strands reaccionan en vivo sin cortes de compresión ni saltos de calidad.
  3. Transiciones instantáneas de cámara al hombro a plano cinematográfico sin pantallas negras.

### 3.2 Biblioteca de Lentes y Encuadre (`ACineCameraActor`)

Configuración base del sensor: **Super 35mm / Full Frame Anamorphic (`36mm x 15.06mm`, relación 2.39:1 con barras sutiles durante clímax o 16:9 limpio en transiciones)**.

| Lente | Apertura (f-stop) | Uso Narrativo | Profundidad de Campo (DoF) |
| :--- | :--- | :--- | :--- |
| **24mm Prime** | `f/2.8` | Planos de establecimiento planetario, llegada de la nave, escala monumental de templos y secuencias de montura. | Enfoque amplio (`FocusMethod=Manual`, hiperfocal). |
| **35mm Prime** | `f/2.0` | Diálogos en movimiento (*walk-and-talk*), planos medios de combate narrativo y entrada a arenas de jefes. | DoF suave; añade micro-ruido de cámara en mano (`CameraShake_CineSubtle`). |
| **50mm Prime** | `f/1.4 – f/1.8` | Primeros planos heroicos del protagonista MetaHuman (poros 4K/8K, wrinkle maps, humedad ocular, SSS con luz del sable). | `FocusMethod=Tracking` fijado al socket `FACIAL_C_Nose` del MetaHuman. |
| **85mm Tele** | `f/2.0` | Revelación de Inquisidores, encendido dramático de sables enemigos y tensión psicológica. | Bokeh pronunciado que aísla la silueta contra luces rojas imperiales. |

### 3.3 Transición Fluida Cámara al Hombro → Cinemática → Gameplay (Zero Hard Cuts)

1. **Entrada a Cinemática (`TriggerBox` / Evento Narrativo):**
   - Se cambia el `EnhancedInput` al contexto `IMC_Cinematic` (bloquea ataque/salto, permite omitir tras 1.5s si se mantiene botón).
   - Se alinea el primer fotograma de la `CineCameraActor` del Sequencer a la posición/FOV (`~28-32mm`) de la cámara `SpringArm` del jugador mediante `APlayerController::SetViewTargetWithBlend(CineCamera, 0.75f, VTBlend_Cubic)`.
   - `DynamicMusicAndSaberAudioComponent::SetMusicState(EMusicGameplayState::Cinematic)` sincroniza el paso musical en el siguiente compás de Quartz.
2. **Pre-Roll Físico:**
   - Todas las secuencias incluyen **15 frames de warm-up oculto** (`WarmUpFrames=15`) para estabilizar simulación de Chaos Cloth (túnicas/capas), Groom Strands y partículas Niagara antes del plano principal.
3. **Retorno a Gameplay (Salida Fluida):**
   - En los últimos `0.85s` del `Camera Cut Track`, la cámara de Sequencer describe una curva hacia la posición exacta detrás del hombro derecho del protagonista.
   - Al terminar, `SetViewTargetWithBlend(PlayerCharacter, 0.65f, VTBlend_Cubic)` entrega el control mientras **Motion Matching** retoma la pose exacta del último frame sin salto (*blend-out* de 0.25s sobre el esqueleto).

---

## 4. Diseño Detallado de Sistemas Niagara (UE 5.9)

Todos los sistemas operan bajo Large World Coordinates (`bSystemsSupportLargeWorldCoordinates=True`) con simulación en GPU para partículas masivas y colisión por Distance Fields / GBuffer.

### 4.1 Hoja de Sable de Luz (`NS_Lightsaber_Blade` + `NS_Lightsaber_Ribbon`)
Controlado por `ULightsaberVFXComponent` en cada tick:
1. **Emisor 1 — Núcleo de Plasma (`CoreBeam`):**
   - Malla/Ribbon cilíndrica con punta suavizada cónica, color `User.CoreColor` (`RGB > 15.0` en HDR para disparar Bloom limpio y núcleo blanco puro).
   - Longitud controlada en tiempo real por `User.BladeLength = DefaultBladeLength * SmoothExtension` (`0.22s` encendido / `0.18s` apagado con curva Ease-Out).
2. **Emisor 2 — Aura Kyber y Halo Cromático (`KyberAura`):**
   - Shader aditivo con decaimiento Fresnel (`Exponent=2.4`) teñido por `User.KyberColor` + micro-oscilación de energía (`28–45 Hz`).
   - Modo `User.UnstableIntensity > 0.5`: activa arcos eléctricos y chispas laterales para sables de cristal agrietado o Crossguard.
3. **Emisor 3 — Estela de Movimiento (`NS_Lightsaber_Ribbon`):**
   - Ribbon Renderer anclado entre `Saber_Base` y `Saber_Tip` con sub-stepping espacial para arcos curvos sin faceteado a 30/60/120 FPS.
   - Anchura dinámica controlada por `User.RibbonWidth` (interpolada entre `2.5 cm` en reposo y `18.0 cm` a `1200 cm/s`) y opacidad modulada por `User.BladeTipVelocity`.

### 4.2 Chispas Metálicas, Colisiones de Superficie y Choque de Sables
- **`NS_Saber_Sparks_Metal`:** 80–220 sprites GPU por impacto escalados por `User.ImpactIntensity`. Velocidad inicial en cono reflejado sobre la normal de impacto, gravedad `-980 cm/s²`, colisión GPU con rebote (`Restitution=0.45`, `Friction=0.2`), curva de color de blanco-amarillo (`5500K`) a naranja-rojo (`1800K`) y estela estirada por velocidad (*Velocity Aligned*).
- **`NS_Saber_Sparks_Stone`:** Fragmentos rocosos micro-mesh + nube de polvo mineral cálido + chispas cortas al rozar piedra/arena (`SurfaceType2` / `SurfaceType7`).
- **`NS_Saber_ClashFlare`:** Destello anamórfico instantáneo en el punto de bloqueo/Parry Perfecto + anillo de plasma + cascada de chispas bicolores (mezcla del color Kyber del jugador y del enemigo).

### 4.3 Decals Incandescentes con Enfriamiento Dinámico (`M_SaberScorch_Decal`)
- **Dominio del Material:** `Deferred Decal`, `Decal Blend Mode = DBuffer Translucent Color, Normal, Roughness` + pase `Emissive` para incandescencia física en Lumen.
- **Parámetro Dinámico Principal:** `HeatIntensity` (`1.0` al impactar → `0.0` al enfriarse durante `5.5s` usando curva de cuerpo negro `Pow(1 - t, 1.6)` gestionada en `ULightsaberVFXComponent::UpdateScorchDecals`).
  - `HeatIntensity 1.0 → 0.7`: núcleo blanco-amarillo fundido (`Emissive x 25`), bordes naranja vivo.
  - `HeatIntensity 0.7 → 0.25`: rojo cereza brillante con grietas oscuras (máscara Voronoi de escoria).
  - `HeatIntensity 0.25 → 0.0`: surco carbonizado negro mate (`Roughness=0.88`) con profundidad simulada por Normal Map que persiste `35s` en la escena.
- **Control de Rendimiento:** Pool circular estricto de `MaxActiveScorchDecals = 32` y distancia mínima `MinScorchSpacing = 8.0 cm` para evitar sobreposición excesiva al arrastrar el sable por una pared.

### 4.4 Fuego, Humo Volumétrico y Salpicaduras de Agua / Lluvia
- **`NS_Fire_Volumetric` & `NS_Smoke_HeterogeneousVolume`:** Combinación de **Niagara Fluids (Grid2D/3D)** para llamas reactivas al viento/Force Push y **Heterogeneous Volumes (Sparse Volume Textures VDB)** para columnas de humo de naves estrelladas y antorchas, recibiendo sombras de VSM y luz de Lumen.
- **`NS_Saber_RainSteam`:** Cuando `WeatherWetness > 0.15` y la hoja está activa, emite micro-gotas evaporándose instantáneamente a lo largo de `User.BladeLength` con volutas de vapor iluminadas por `User.KyberColor`.
- **`NS_Water_Splash`:** Anillos de ondas por decal/normal + spray de gotas GPU con refracción activados al correr, luchar o galopar en agua poco profunda (`SurfaceType5`).

### 4.5 Estelas de Polvo de Monturas y Ondas de Distorsión de la Fuerza
- **`NS_Mount_DustTrail` (Monturas Biológicas):** Disparado por AnimNotifies de pisada según `PhysicalMaterial` (polvo ocre en cañones, nieve pulverizada en glaciares, barro/agua en pantanos).
- **`NS_Speeder_RepulsorWake` (Speeder Repulsor):** Anillo de vórtice descendente continuo proyectado al suelo bajo los repulsores que levanta arena, hojas o spray de agua proporcional a la velocidad + distorsión térmica (*Heat Haze*) en las toberas traseras.
- **`NS_Force_PushWave` / `NS_Force_PullVortex` / `NS_Force_StasisField`:**
  - Esfera/cono expansivo con material translúcido de **Refracción en Espacio de Pantalla** (`Refraction` guiada por Normal Map radial + aberración cromática sutil en el borde), escalado por `User.DistortionRadius` y `User.DistortionStrength`.
  - En *Force Stasis*, partículas de polvo ambiental cercanas se congelan en el aire mediante un campo de fuerza Niagara (`Drag = 50.0`) hasta liberar el efecto.

---

## 5. Estrategia de Audio de Cero Desperdicio de Créditos

### 5.1 Política Estricta de Presupuesto de Audio

| Categoría de Audio | Fuente / Tecnología | Coste en Créditos | Regla de Producción |
| :--- | :--- | :--- | :--- |
| **SFX Generales y Foley** (pasos, telas, viento, rocas, explosiones, motores, impactos, bestias, agua) | **Bibliotecas CC0 / Royalty-Free:** Freesound.org (filtro estrictamente CC0), Sonniss GDC Game Audio Bundles, OpenGameArt / GitHub Open Audio | **0 créditos** | Se importan como muestras WAV 48kHz limpias, se procesan por capas y modulación aleatoria en MetaSounds. |
| **Sable de Luz (Zumbido, Swing, Encendido, Choque, Arrastre)** | **UE 5.9 MetaSounds (`MS_Lightsaber_Core`)** sintetizado/modulado en tiempo real | **0 créditos** | Síntesis híbrida (osciladores + muestras CC0 procesadas) conducida frame a frame por velocidad real de la punta del sable. |
| **Droides (Beeps / Pitidos) y UI Holográfica** | **UE 5.9 MetaSounds** (síntesis FM / filtros formantes) | **0 créditos** | Generación procedimental infinita sin gastar créditos externos. |
| **Voces y Diálogos Principales de Cinemáticas** | **ElevenLabs (RESERVADO EXCLUSIVAMENTE PARA VOCES PRINCIPALES)** | **100% del presupuesto vocal** | Prohibido usar ElevenLabs para SFX, gruñidos genéricos o relleno ambiental. Solo líneas clave de historia (Protagonista, Mentor/Holocrón, Inquisidor Principal, Aliados clave). Exportación en **WAV 48kHz / 24-bit mono** para lip-sync automático en **MetaHuman Animator**. |
| **Música Dinámica Adaptativa** | **UE 5.9 MetaSounds + Quartz (`MS_DynamicMusic_Master`)** | **0 créditos** | Stems verticales sincronizados al compás/pulso sin cortes bruscos entre estados de juego. |

### 5.2 Arquitectura MetaSound del Sable de Luz (`MS_Lightsaber_Core`)

`UDynamicMusicAndSaberAudioComponent` calcula en cada `TickComponent` la **velocidad lineal (`cm/s`)** y la **velocidad angular (`deg/s`)** real de la hoja usando los sockets `Saber_Base` y `Saber_Tip`, e inyecta los siguientes parámetros al grafo MetaSound:

| Parámetro MetaSound | Tipo | Rango / Comportamiento | Efecto en el Grafo DSP |
| :--- | :--- | :--- | :--- |
| `BladeVelocity` | `Float` | `0.0 – 1350.0+ cm/s` | Modula ganancia de la capa de *whoosh/swing* y frecuencia de corte de un filtro paso-banda resonante (efecto Doppler clásico). |
| `SwingPitch` | `Float` | `0.85 – 1.48` | Modula el pitch del oscilador de plasma y del *flanger/phaser* para recrear la variación armónica al girar la muñeca. |
| `HumIntensity` | `Float` | `0.0 – 1.0` | Controla la amplitud del zumbido base (`60Hz + 120Hz` + armónicos saturados) sincronizado con `BladeExtensionAlpha`. |
| `IsIgnited` | `Bool` | `false / true` | Abre/cierra la compuerta de envolvente del drone continuo. |
| `ImpactForce` | `Float` | `0.0 – 1.0` (decae a `4.5/s`) | Escala saturación, crujido eléctrico y sub-bass de impactos y choques. |
| `WallScrapeIntensity` | `Float` | `0.0 – 1.0` | Mezcla capa continua de chisporroteo de plasma fundiendo metal/piedra. |
| `OnIgnite` / `OnRetract` / `OnImpact` / `OnClash` | `Trigger` | Eventos discretos | Disparan transientes de alta energía (snap-hiss de encendido, silbido de apagado, descarga de choque de sables). |

### 5.3 Música Dinámica con Quartz (`MS_DynamicMusic_Master` + `UQuartzClockHandle`)

El componente `UDynamicMusicAndSaberAudioComponent` crea un reloj de precisión de muestra (`StarWarsMusicClock`, compás `4/4`) vía `UQuartzSubsystem` y gestiona 5 estados musicales (`EMusicGameplayState`):

1. **`Exploration` (88 BPM):** Cuerdas suaves, corno francés lejano y pads atmosféricos por bioma (`Stem_Exploration = 1.0`).
2. **`Stealth` (76 BPM):** Pulsos graves contenidos, ostinato sutil de cuerdas en pizzicato y tensión armónica (`Stem_Stealth = 1.0`, `Stem_Exploration = 0.15`).
3. **`Combat` (124 BPM):** Percusión tribal/orquestal intensa, metales marcando el pulso y ostinatos rápidos (`Stem_Combat = 1.0`).
4. **`BossFight` (138 BPM):** Combate + coro épico + tema del Inquisidor; `BossPhaseIntensity` (`0.33 / 0.66 / 1.0`) activa capas adicionales en las transiciones al 66% y 33% de vida del jefe.
5. **`Cinematic` (84 BPM):** Mezcla despejada (`Stem_Cinematic = 1.0`) con ducking automático (`-6 dB` en banda `1kHz–4kHz`) para priorizar las voces de ElevenLabs en diálogos.

- **Cuantización Musical Sin Costuras:** Cuando se llama a `SetMusicState(NewState)`, la transición espera automáticamente al siguiente límite de compás (`EQuartzCommandQuantization::Bar`) recibido en `HandleQuartzMetronomeTick`, ajustando BPM y haciendo crossfade suave de los stems.
- **Stingers Cuantizados:** `PlayQuantizedStinger()` dispara golpes de metal en Parry Perfecto, revelaciones de Holocrón o cambios de fase de Jefe exactamente sobre el siguiente pulso (`Beat`), evitando disonancias rítmicas.

---

## 6. Presupuesto de Rendimiento (Objetivo 60 FPS = 16.6 ms/frame)

| Pilar | Presupuesto GPU/CPU | Mecanismos de Control |
| :--- | :--- | :--- |
| **Lumen GI + Reflections** | `≤ 3.8 ms` GPU | Software RT por defecto, `RadianceCache` 32x32, `MaxRoughnessToTrace=0.45`. |
| **Nanite + VSM** | `≤ 3.5 ms` GPU | `MaxPixelsPerEdge=1.0`, caché VSM de 4096 páginas físicas. |
| **Volumetric Fog + Heterogeneous Volumes** | `≤ 1.4 ms` GPU | `GridPixelSize=8`, `TemporalReprojection=1`, culling de volúmenes locales por distancia. |
| **Niagara VFX + Scorch Decals** | `≤ 1.5 ms` GPU / `≤ 0.4 ms` CPU | `ENCPoolMethod::AutoRelease`, pool duro de 32 decals incandescentes, `MinScorchSpacing=8 cm`. |
| **Audio (MetaSounds + Quartz)** | `≤ 1.2 ms` Audio Thread | Máximo 64 canales activos, compresión BinkAudio en memoria, submixes con limitador maestro. |
| **Integración C++ Verificada** | Zero GC spikes | `ULightsaberVFXComponent` y `UDynamicMusicAndSaberAudioComponent` se enlazan automáticamente vía delegado `OnBladeStateChanged` sin acoplamiento circular y sin asignaciones por frame en `TickComponent`. |
