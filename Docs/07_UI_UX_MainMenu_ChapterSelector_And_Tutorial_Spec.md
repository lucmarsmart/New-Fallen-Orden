# 07 — Especificación AAA de UI/UX, Menú Principal en Tiempo Real, Selector Directo 1–10, HUD Minimalista y Onboarding Diegético (UE 5.9)

## 1. Visión Artística y Arquitectura UMG / CommonUI

La interfaz de **StarWarsUE59** está diseñada para igualar y superar la limpieza cinematográfica de *Star Wars Jedi: Survivor*, manteniendo el mundo 3D renderizado en Unreal Engine 5.9 (Lumen + Nanite + MetaHuman 4K/8K) como protagonista absoluto en cada fotograma.

### 1.1 Principios Rectores de Diseño Visual
- **Diegética y Holográfica Sutil**: Paneles translúcidos oscuros (`#0B1018` al 72 % de opacidad) con bordes finos de `1px` en cian kyber (`#5CE1FF`) y acentos ámbar imperial (`#E8A838`) para elementos de acción prioritaria. Sin cajas opacas que tapen el entorno.
- **Cero Saturación en Pantalla**: Durante la exploración libre, el HUD se atenúa automáticamente a `22%` de opacidad (`OutOfCombatOpacity = 0.22f`), devolviendo el `100%` instantáneamente al recibir daño, activar el sable, usar la Fuerza o entrar en combate.
- **Arquitectura UMG + CommonUI Ready**: Todos los widgets heredan de `UUserWidget` con vinculación estricta `BindWidget` / `BindWidgetOptional`, navegación completa por foco para Gamepad y detección automática en caliente de dispositivo de entrada mediante `FStarWarsInputDeviceDetector` (`IInputProcessor` de Slate).
- **Escalado Multi-Resolución**: Regla DPI optimizada para `1080p`, `1440p`, `4K UHD` y monitores Ultrawide `21:9` / `32:9` con *Safe Zones* automáticas.
- **Tipografía Jerárquica**:
  - **Títulos / Capítulos**: Sans-serif geométrica condensada en mayúsculas con *letter-spacing* amplio (`+120` a `+200` tracking) evocando la estética galáctica moderna.
  - **Cuerpo / Tutoriales / Sinopsis**: Sans-serif humanista de alta legibilidad con sombra suave (`ShadowOffset = (1, 1)`, opacidad `0.65`) para garantizar contraste sobre nieve (Ilum), desierto (Tatooine) o acero oscuro (Corellia / Moraband).

---

## 2. Portada Principal (Main Menu) en Tiempo Real (`L00_MainMenu_Sanctuary`)

Prohibidos los fondos estáticos o vídeos pregrabados: el Menú Principal se ejecuta en un nivel vivo de UE 5.9 (`/Game/Maps/L00_MainMenu_Sanctuary`) con iluminación global Lumen, polvo volumétrico en suspensión y el protagonista MetaHuman en primer plano.

### 2.1 Escena Viva y Cámaras `CineCameraActor`
- **Composición Base (`MenuCam_Overview`)**: Lente `50mm f/2.0` con profundidad de campo cinematográfica (*Depth of Field*). El protagonista MetaHuman medita arrodillado junto a su nave estelar en un hangar/mirador con luz cálida lateral y el sable de luz levitando suavemente a pocos centímetros del suelo (Control Rig + Niagara Kyber suave).
- **Transiciones Suaves de Cámara (`UMainMenuWidget::TransitionMenuCamera`)**: Al navegar por el menú, `APlayerController::SetViewTargetWithBlend` interpola con curva cúbica (`VTBlend_Cubic`, `1.15s`) entre 4 cámaras etiquetadas en el nivel:
  1. `MenuCam_Overview`: Plano medio del protagonista meditando frente a su nave (menú raíz).
  2. `MenuCam_Chapters`: Travelling lateral hacia la **Mesa Holográfica Galáctica** dentro de la nave al abrir el Selector de Capítulos.
  3. `MenuCam_Options`: Acercamiento hacia la consola de sistemas de la nave al abrir Opciones.
  4. `MenuCam_StartGame`: *Push-in* dramático hacia el protagonista poniéndose en pie y empuñando el sable antes de cargar el capítulo (`0.75s`).

### 2.2 Estructura de Opciones del Menú Principal (`UMainMenuWidget`)
Alineado en el tercio izquierdo para dejar libre al protagonista y la nave en los dos tercios derechos:

| Botón (`BindWidget`) | Acción C++ | Comportamiento AAA |
| :--- | :--- | :--- |
| **Continuar** (`Btn_Continue`) | `UStarWarsGameInstance::ContinueGame()` | Muestra subtítulo dinámico (`Capítulo X: Nombre (Planeta)`). Si no existe `SaveGame`, se deshabilita con opacidad `0.42` y foco automático en *Nueva Partida*. |
| **Nueva Partida** (`Btn_NewGame`) | `UStarWarsGameInstance::StartNewGame()` | Crea una ranura de guardado limpia (`StarWarsCampaign_Slot0`), reinicia tutoriales y habilidades, conserva el Selector 1–10 desbloqueado y lanza el Capítulo 1 tras la transición de cámara. |
| **Selector de Capítulos** (`Btn_ChapterSelector`) | Cambia `WidgetSwitcher_SubMenus` a `ChapterSelectorPanel` | Abre el selector directo de **Nivel 1 al Nivel 10** completamente desbloqueado desde el inicio. |
| **Opciones** (`Btn_Options`) | Cambia `WidgetSwitcher_SubMenus` a `OptionsPanel` | Gráficos (Lumen / Hardware Ray Tracing / Escalado), Audio (Maestro, Música, SFX, Voces), Controles, Dificultad (Historia a Gran Maestro) y Accesibilidad (Subtítulos, Pausa Táctica en Tutoriales). |
| **Salir** (`Btn_Quit`) | `UKismetSystemLibrary::QuitGame()` | Cierre limpio y seguro del proceso. |

- **Barra de Ayuda Dinámica (`Txt_InputHintBar`)**: Se actualiza instantáneamente al mover el ratón, pulsar una tecla o tocar un botón/stick del mando:
  - **Teclado + Ratón**: `[Clic Izq / Enter] Seleccionar | [ESC] Volver`
  - **Xbox**: `[A] Seleccionar | [B] Volver | [LS] Navegar`
  - **DualSense**: `[✕] Seleccionar | [○] Volver | [L] Navegar`

---

## 3. Selector Directo de Niveles (Nivel 1 al Nivel 10 — Desbloqueado Desde el Inicio)

### 3.1 Requisito Obligatorio de Acceso Directo
A diferencia de campañas rígidas que bloquean capítulos, **los 10 niveles están 100 % desbloqueados desde el primer arranque** (`FChapterLevelData::bAlwaysUnlocked = true`). Tanto jugadores que deseen rejugar un duelo como equipos de QA o revisión visual pueden saltar directamente al **Nivel 1**, **Nivel 5**, **Nivel 10** o cualquier acto intermedio sin haber completado los anteriores.

### 3.2 Flujo Técnico y Sincronización de Datos
1. `UStarWarsGameInstance::Init()` carga el catálogo por defecto de los 10 capítulos y ejecuta `TryLoadChapterCatalogFromJson()` para sincronizar metadatos en tiempo real con `Data/Levels_1_To_10.json` (garantizando siempre `bAlwaysUnlocked = true`).
2. `UChapterSelectorWidget::PopulateChapters()` instancia dinámicamente 10 tarjetas (`UChapterCardWidget`) dentro de `Container_ChapterList` (con fallback programático vía `WidgetTree` si no hay Blueprint hijo asignado).
3. Al pasar el cursor o enfocar una tarjeta (`OnChapterHovered`), el panel derecho de **Briefing Táctico** actualiza en vivo:
   - Título del capítulo (`CAPÍTULO 01` a `CAPÍTULO 10`).
   - Planeta y bioma (`PlanetName`, `BiomeDescription`).
   - Tipo de montura disponible (`A pie`, `Montura Biológica`, `Speeder Repulsor`, o `Ambas`).
   - Habilidades iniciales pre-cargadas para ese acto (`UnlockedAbilities`) para que saltar directo al Nivel 5 o Nivel 10 otorgue inmediatamente las posturas de sable y poderes de la Fuerza adecuados para superar el nivel.
   - Sinopsis narrativa y captura panorámica del planeta.
4. Incluye botones de **Salto Rápido QA** (`Btn_QuickJumpCh01`, `Btn_QuickJumpCh05`, `Btn_QuickJumpCh10`) y clic directo en cualquier tarjeta invocando `UStarWarsGameInstance::LoadChapterDirectly(ChapterIndex)`, que viaja al mapa con opciones `?Chapter=X?SpawnTag=...`.

### 3.3 Catálogo Completo de Acceso Directo (1–10 — Sincronizado con `Data/Levels_1_To_10.json`)
| Nivel | Capítulo | Planeta / Bioma | Montura Principal | Mapa UE 5.9 | Acceso |
| :---: | :--- | :--- | :--- | :--- | :---: |
| **01** | Cenizas del Desguace | Bracca (Astilleros industriales / lluvia ácida nocturna) | A pie / Parkour | `/Game/Maps/L01_Bracca_Scrapyard` | Desbloqueado |
| **02** | La Aguja Sumergida | Bogano (Mesetas calizas / ruinas Jedi sumergidas) | Montura Biológica (`Korrak`) | `/Game/Maps/L02_Bogano_SunkenSpire` | Desbloqueado |
| **03** | Dosel Bioluminiscente | Felucia (Selva fúngica bioluminiscente) | Montura Biológica (`Vexar`) | `/Game/Maps/L03_Felucia_BiolumeCanopy` | Desbloqueado |
| **04** | La Fundición Imperial | Lothal (Estepa industrial / fundición de plasma) | Speeder Repulsor (`Valkyrie-7`) | `/Game/Maps/L04_Lothal_ImperialFoundry` | Desbloqueado |
| **05** | Persecución en el Mar de Dunas | Tatooine (Mar de Dunas / cañones de arenisca) | Speeder Repulsor (`Valkyrie-7`) | `/Game/Maps/L05_Tatooine_DuneSeaChase` | Desbloqueado |
| **06** | El Glaciar Fracturado | Ilum (Glaciar zafiro / cavernas Kyber) | Montura Biológica (`Boreal`) | `/Game/Maps/L06_Ilum_ShatteredGlacier` | Desbloqueado |
| **07** | El Cañón de Sangre | Dathomir (Cañones de basalto carmesí / ciénagas) | Montura Biológica (`Siltback`) | `/Game/Maps/L07_Dathomir_BloodCanyon` | Desbloqueado |
| **08** | Dique Seco Orbital | Corellia (Astillero orbital / gravedad parcial) | Speeder Repulsor (`Valkyrie-7`) | `/Game/Maps/L08_Corellia_OrbitalDrydock` | Desbloqueado |
| **09** | Catacumbas de Obsidiana | Moraband (Valle volcánico / catacumbas Sith) | A pie / Infiltración | `/Game/Maps/L09_Moraband_SithCatacombs` | Desbloqueado |
| **10** | La Ciudadela Kyber | Tython (Montañas tormentosas / Ciudadela flotante) | Biológica (`Korrak`) + Speeder (`Valkyrie-7`) | `/Game/Maps/L10_Tython_KyberCitadel` | Desbloqueado |

*(Tanto los valores por defecto en C++ de `UStarWarsGameInstance::PopulateDefaultChapterCatalog()` como el cargador dinámico `TryLoadChapterCatalogFromJson()` están 100 % alineados con `Data/Levels_1_To_10.json` de la campaña **Star Wars: Ash of the Archive**).*

---

## 4. HUD Minimalista Reactivo (`UMinimalHUDWidget`)

Diseñado para ofrecer lectura táctica en fracciones de segundo durante combates a 60–120 FPS sin ensuciar la imagen cinematográfica:

### 4.1 Clúster Inferior Izquierdo (Estado del Protagonista)
- **Barra de Salud (`Bar_PlayerHealth` + `Bar_PlayerHealthTrail`)**: Color verde esmeralda/turquesa sobrio; al recibir un impacto, una barra fantasma blanca/rojiza (`HealthTrailInterpSpeed = 3.5f`) retrocede suavemente para comunicar el daño exacto sufrido.
- **Barra de Fuerza (`Bar_PlayerForce`)**: Azul kyber luminoso debajo de la salud; pulsa brevemente cuando se regenera al acertar golpes o parries.
- **Barra de Postura / Guardia (`Bar_PlayerPosture`)**: Barra fina blanca-plateada (`NormalPostureColor`) encima de la salud. Si el jugador sufre ruptura de guardia (`bIsGuardBroken = true`), cambia instantáneamente a rojo carmesí (`GuardBrokenColor`) como alerta de vulnerabilidad.
- **Indicador de Postura de Sable (`Txt_ActiveStance`, `Txt_SecondaryStance`)**: Muestra la postura activa (`HOJA SIMPLE`, `DOBLE HOJA`, `DOBLE SABLE`, `GUARDA CRUZADA`) y la postura secundaria lista para cambio rápido.
- **Cargas de Estimulante (`Txt_StimCount`)**: Contador compacto (`4 / 4`) con icono diegético minimalista.

### 4.2 Clúster Superior Central (Jefe Multi-Fase)
- Oculto (`ESlateVisibility::Collapsed`) fuera de arenas de Jefe.
- Al iniciar un enfrentamiento (`ShowBossBar`), muestra Nombre del Jefe, Título/Rango, Insignia de Fase (`FASE I`, `FASE II`, `FASE III` sincronizada con los umbrales del `66%` y `33%` de `StarWarsEnemyBase`), Barra de Salud con estela de daño retardada y Barra de Postura blanca debajo para medir cuán cerca está de un *Guard Break / Finisher*.

### 4.3 Arquitectura Cero Polling
`UMinimalHUDWidget` nunca consulta componentes en `Tick`; recibe eventos reactivos desde `LightsaberCombatComponent`, `ForcePowersComponent` y `StarWarsEnemyBase` mediante sus funciones `UpdatePlayerHealth`, `UpdatePlayerForce`, `UpdatePlayerPosture`, `UpdateSaberStance` y `UpdateBoss*`. El `NativeTick` se dedica exclusivamente a la interpolación visual de las estelas de daño y al desvanecimiento suave de opacidad fuera de combate.

---

## 5. Mapa Holográfico 3D Interactivo (Holomap 3D)

Superando la legibilidad del Holomapa de *Star Wars Jedi: Survivor*:
- **Proyección 3D Real**: Escena miniaturizada del nivel renderizada con un `Material Instance` holográfico (Fresnel + líneas de escaneo animadas + profundidad por altura) dentro de un `RenderTarget` o cámara diegética proyectada desde el droide/brazalete del protagonista.
- **Código de Color Inequívoco**:
  - **Cian Translúcido**: Zonas ya exploradas.
  - **Ámbar Dorado**: Zonas inexploradas o rutas activas hacia el objetivo principal.
  - **Verde Esmeralda**: Caminos, puertas o paredes de *wall-run* ya desbloqueados y accesibles.
  - **Rojo Carmesí**: Rutas bloqueadas por una habilidad de Fuerza o montura aún no desbloqueada (con etiqueta del requisito).
  - **Blanco Brillante**: Puntos de Meditación (viaje rápido), Holocrones y Reliquias detectadas.
- **Controles de Cámara 3D**: Rotación orbital `360°`, paneo libre, zoom progresivo y **corte por pisos verticales (`PageUp/PageDown` o `LB/RB`)** para evitar confusión en niveles multinivel como *Felucia (Dosel Bioluminiscente)* o *Corellia (Dique Seco Orbital)*.

---

## 6. Menú de Pausa y UI del Árbol de Habilidades (3 Ramas)

### 6.1 Menú de Pausa
Accesible mediante `ESC` / `Start` (`SetGamePaused(true)`):
- **Reanudar Partida**
- **Mapa Holográfico 3D**
- **Árbol de Habilidades** (consulta rápida en cualquier momento; desbloqueo en Puntos de Meditación o modo libre)
- **Selector Directo de Capítulos (1–10)** (permite cambiar de nivel directamente sin pasar por el Menú Principal)
- **Opciones** (Gráficos, Audio, Controles, Accesibilidad, Dificultad)
- **Volver al Menú Principal** (`ReturnToMainMenu()`)

### 6.2 Interfaz del Árbol de Habilidades (3 Ramas Constelación)
Sincronizada directamente con `SkillTreeComponent`:
1. **Rama 1 — Sable de Luz (`Lightsaber`)**: Nodos para combos avanzados, ventanas ampliadas de Parry Perfecto, desvío de ráfagas láser y técnicas exclusivas de *Single*, *Double-Bladed*, *Dual-Wield* y *Crossguard*.
2. **Rama 2 — Poderes de la Fuerza (`ForcePowers`)**: Mejoras de radio/impulso de *Force Push*, *Force Pull* múltiple, duración de *Force Slow/Stasis* y ondas de choque de *Force Slam*.
3. **Rama 3 — Supervivencia (`Survival`)**: Aumento de salud máxima, barra de postura, recuperación de Fuerza al hacer Parry y mayor eficiencia de estimulantes.
- **Previsualización Viva**: Al enfocar un nodo, una ventana lateral reproduce en tiempo real un clip de 4 segundos de la animación/técnica junto con su coste en Puntos de Habilidad, requisitos previos y comparación numérica de estadísticas.

---

## 7. Sistema de Tutoriales Diegéticos (`UDiegeticTutorialWidget` — Estilo *Jedi: Survivor*)

### 7.1 Comportamiento y Principios de Onboarding
- **Contextual y No Intrusivo**: Nunca interrumpe con pantallas negras de texto largo. Presenta una tarjeta holográfica limpia en el tercio superior derecho/centro-bajo con icono de tecla/botón resaltado, título breve y una sola frase accionable.
- **Cambio Automático de Iconos en Caliente**: Suscrito a `UStarWarsGameInstance::OnInputDeviceChanged`. Si el jugador suelta el mando Xbox y mueve el ratón (o viceversa), el aviso visible en pantalla cambia sus glifos y texto en el mismo fotograma sin reiniciar el temporizador.
- **Pausa Táctica Opcional (`bUseTacticalSlowMo`)**: En hitos críticos por primera vez (como los poderes de la Fuerza), reduce temporalmente `GlobalTimeDilation` a `0.12f` para que el jugador lea el gesto exacto y ejecute la acción con precisión. El fade in/out de UI usa `RealDeltaTime` para mantenerse fluido a 60+ FPS incluso en cámara lenta.
- **Pausa Dura ante Ataque Enemigo (`bUseHardPauseOnAttack` + `TriggerAttackPauseTutorial`)**: Cuando un enemigo inicia su primer ataque o se requiere una respuesta de combate inmediata (`LightAttack`, `BlockAndParry`), el sistema invoca `TriggerAttackPauseTutorial(ETutorialEvent AttackCounterEvent, bool bForceRepeat = false)`. Esto interrumpe inmediatamente cualquier aviso previo (devolviéndolo al frente de la cola), congela por completo la acción mediante `UGameplayStatics::SetGamePaused(World, true)` y `GlobalTimeDilation = 0.0001f`, y muestra el botón exacto que debe pulsar el jugador usando los metadatos verificables `RequiredKBMKey` y `RequiredGamepadKey` (`GetRequiredKeys`). Al usar `FApp::GetDeltaTime()` en `NativeTick`, la tarjeta se anima con total fluidez mientras la partida permanece congelada sin expirar por tiempo. En cuanto el jugador pulsa el botón o ejecuta la acción, `NotifyActionCompleted()` (o `DismissCurrentPrompt()`) restaura al instante `SetGamePaused(false)` y `GlobalTimeDilation = 1.0f`. Además, `NativeDestruct()` garantiza siempre despausar y restaurar el tiempo a `1.0f` para impedir que el juego pueda quedar congelado.
- **Cola Inteligente y Detección de Completado**: `ShowTutorialPrompt(ETutorialEvent)` encola avisos sin solaparlos ni repetirlos. Cuando el jugador ejecuta la mecánica, el sistema de combate/Fuerza/montura llama a `NotifyActionCompleted(ETutorialEvent)`, mostrando brevemente la confirmación `DOMINADO`, restaurando `TimeDilation = 1.0f` y `SetGamePaused(false)`, guardando el evento en `UStarWarsSaveGame::CompletedTutorialEvents` y desvaneciendo el aviso suavemente.

### 7.2 Catálogo Completo de Avisos Diegéticos Implementados en C++
| `ETutorialEvent` | Teclado + Ratón (KBM) | Xbox Controller | DualSense (PS5) | Pausa Táctica / Ataque |
| :--- | :--- | :--- | :--- | :---: |
| `LightAttack` | Haz clic izquierdo `[LMB]` para atacar con el sable de luz | Presiona `[X]` para atacar con el sable de luz | Presiona `[□]` para atacar con el sable de luz | **Pausa Dura (Ataque)** |
| `HeavyAttack` | Presiona `[F]` para ataque pesado rompedor de guardia | Presiona `[Y]` para ataque pesado rompedor de guardia | Presiona `[△]` para ataque pesado rompedor de guardia | No |
| `BlockAndParry` | Presiona `[Clic derecho]` justo antes del impacto para hacer Parry | Presiona `[LB]` justo antes del impacto para hacer Parry | Presiona `[L1]` justo antes del impacto para hacer Parry | **Pausa Dura (Ataque)** + Slow-Mo (0.12x) |
| `StepDodgeAndRoll` | Pulsa `[Z]` (o doble `[Z]`) para esquivar ataques rojos | Pulsa `[B]` (o doble `[B]`) para esquivar ataques rojos | Pulsa `[○]` (o doble `[○]`) para esquivar ataques rojos | No |
| `ForcePush` | Presiona `[2]` para lanzar un Empujón de la Fuerza | Presiona `[RT]` para lanzar un Empujón de la Fuerza | Presiona `[R2]` para lanzar un Empujón de la Fuerza | Slow-Mo (0.12x) |
| `ForcePull` | Mantén `[3]` para atraer enemigos, cuerdas o mecanismos | Mantén `[LT]` para atraer enemigos, cuerdas o mecanismos | Mantén `[L2]` para atraer enemigos, cuerdas o mecanismos | Slow-Mo (0.12x) |
| `ForceSlow` | Presiona `[4]` para ralentizar enemigos y proyectiles | Presiona `[RB]` para ralentizar enemigos y proyectiles | Presiona `[R1]` para ralentizar enemigos y proyectiles | Slow-Mo (0.12x) |
| `ForceSlam` | Presiona `[5]` para estrellar enemigos contra el suelo | Presiona `[RB + A]` para estrellar enemigos contra el suelo | Presiona `[R1 + ✕]` para estrellar enemigos contra el suelo | No |
| `MountSummonAndRide` | Presiona `[E]` para subir a la montura | Presiona `[Y]` para subir a la montura | Presiona `[△]` para subir a la montura | No |
| `MountBoost` | Mantén `[Shift]` para galope rápido o turbo del speeder | Mantén `[RT]` para galope rápido o turbo del speeder | Mantén `[R2]` para galope rápido o turbo del speeder | No |
| `WallRun` | Salta con `[Espacio]` en ángulo hacia muros marcados | Salta con `[A]` en ángulo hacia muros marcados | Salta con `[✕]` en ángulo hacia muros marcados | No |
| `GrappleAndClimb` | Presiona `[E]` en el aire hacia anclajes iluminados | Presiona `[LT]` en el aire hacia anclajes iluminados | Presiona `[L2]` en el aire hacia anclajes iluminados | No |
| `StanceSwitch` | Presiona `[C]` o `[V]` para alternar posturas de sable | Presiona `[D-Pad Izq / Der]` para alternar posturas | Presiona `[Cruceta Izq / Der]` para alternar posturas | No |
| `SkillTreeUnlock` | Medita o presiona `[Tab]` para el Árbol de Habilidades | Medita o presiona `[View]` para el Árbol de Habilidades | Medita o presiona `[Touchpad]` para el Árbol de Habilidades | No |
| `HolomapOpen` | Presiona `[M]` para proyectar el Mapa Holográfico 3D | Presiona `[View]` para proyectar el Mapa Holográfico 3D | Presiona `[Touchpad]` para proyectar el Mapa Holográfico 3D | No |
| `MeditationPoint` | Presiona `[E]` para meditar, guardar o mejorar habilidades | Presiona `[Y]` para meditar, guardar o mejorar habilidades | Presiona `[△]` para meditar, guardar o mejorar habilidades | No |

---

## 8. Matriz de Integración C++ (UE 5.9 — Módulo `STARWARSUE59_API`)

| Archivo C++ | Responsabilidad Principal | Integración con Otros Módulos |
| :--- | :--- | :--- |
| `UI/StarWarsGameInstance.h/.cpp` | Catálogo 1–10 (`FChapterLevelData`), `LoadChapterDirectly`, `StartNewGame`, `ContinueGame`, `UStarWarsSaveGame`, `FStarWarsInputDeviceDetector` (Slate `IInputProcessor`), lector JSON runtime. | Lee `Data/Levels_1_To_10.json`; provee estado persistente a `SkillTreeComponent` y `GameMode`. |
| `UI/MainMenuWidget.h/.cpp` | Portada principal viva, enlace de los 5 botones obligatorios, transiciones cúbicas de `CineCameraActor`, estado de `Continuar` y barra de glifos dinámica. | Usa `UStarWarsGameInstance` y `UChapterSelectorWidget`. |
| `UI/ChapterSelectorWidget.h/.cpp` | Generación dinámica de 10 tarjetas (`UChapterCardWidget`), panel de briefing completo, accesos rápidos Nivel 1 / 5 / 10, lanzamiento directo. | Llama a `UStarWarsGameInstance::LoadChapterDirectly()`. |
| `UI/DiegeticTutorialWidget.h/.cpp` | Cola de 16 eventos `ETutorialEvent`, hot-swap de glifos KBM/Xbox/DualSense, cámara lenta táctica opcional, **pausa dura en ataque enemigo (`TriggerAttackPauseTutorial`)**, metadatos `RequiredKBMKey`/`RequiredGamepadKey`, detección de completado y fade en tiempo real. | Invocado por triggers de nivel, `LightsaberCombatComponent`, `ForcePowersComponent` y `MountRiderComponent`. |
| `UI/MinimalHUDWidget.h/.cpp` | HUD minimalista reactivo: Salud + estela de daño, Fuerza, Postura/Guard-Break, Stance de sable, Estimulantes, Barra de Jefe Multi-Fase y auto-fade fuera de combate. | Recibe eventos de `LightsaberCombatComponent`, `ForcePowersComponent` y `StarWarsEnemyBase`. |

---

## 9. Ventajas Competitivas Frente a *Star Wars Jedi: Survivor*
1. **Selector Directo de Capítulos 1–10 Desbloqueado Desde el Inicio**: Permite saltar al instante a cualquier planeta, bioma, montura o jefe con equipamiento escalado automáticamente, eliminando la fricción de rejugar horas para revivir un duelo o auditar un nivel.
2. **Detección Instantánea de Dispositivo sin Latencia (`IInputProcessor`)**: Cambio de iconos KBM / Xbox / DualSense en el mismo fotograma sin requerir pulsaciones repetidas ni menús manuales.
3. **Pausa Táctica Configurable con Animaciones en Tiempo Real**: El onboarding diegético mantiene transiciones fluidas a 60+ FPS incluso con `TimeDilation = 0.12f` y permite desactivar la cámara lenta táctica desde Accesibilidad para jugadores veteranos.
4. **Holomapa 3D con Corte Vertical por Pisos**: Resuelve el principal punto de fricción de navegación tridimensional en templos y estructuras verticales.
