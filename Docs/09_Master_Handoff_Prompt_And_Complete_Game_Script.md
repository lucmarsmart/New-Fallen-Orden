# STAR WARS: ASH OF THE ARCHIVE — Prompt Maestro de Handoff, Guión Completo (Actos 1–10) y Biblia de Producción UE 5.9

> **Documento Maestro de Relevo Técnico y Narrativo (`09_Master_Handoff_Prompt_And_Complete_Game_Script.md`)**  
> **Proyecto:** `StarWarsUE59` (`c:\Proyectos\El juego definitivo\StarWarsUE59.uproject`)  
> **Módulo C++ (YA COMPILADO — 0 ERRORES):** `STARWARSUE59_API` (`Binaries/Win64/UnrealEditor-StarWarsUE59.dll`)  
> **Motor:** Unreal Engine 5.9 (`C:\Program Files\Epic Games\UE_5.9`) + Visual Studio Community 2026 (`MSVC 14.52`)  
> **Referente Comercial a Superar:** *Star Wars Jedi: Survivor* (y expresividad/coraje del protagonista fiel a **Cal Kestis en *Star Wars Jedi: Fallen Order***)  
> **Idioma de Producción y Voces:** Español neutro cinematográfico (ElevenLabs reservado **exclusivamente** a voces principales).

---

# SECCIÓN 1 — MISIÓN Y REGLAS PARA EL SIGUIENTE AGENTE (PROMPT MAESTRO)

> **DIRECTIVA DIRECTA AL SIGUIENTE AGENTE DE PRODUCCIÓN:**  
> Has tomado el relevo como **Director Técnico, Director Creativo y Arquitecto Principal de Unreal Engine 5.9** para construir, ensamblar, iluminar, animar, sonorizar y verificar en vivo el videojuego AAA ***Star Wars: Ash of the Archive***. Toda la base arquitectónica, los 36 archivos C++, la compilación del binario del editor, los catálogos JSON de 10 niveles y 45 enemigos, los planes de presupuesto y los packs de Fab/Epic **ya están preparados en esta PC**. Tu misión NO es volver a planificar desde cero: tu misión es **ejecutar la producción en Unreal Engine 5.9 con rigor AAA hasta entregar un juego jugable de principio a fin (Capítulos 1 al 10 desbloqueados)** que supere a *Star Wars Jedi: Survivor* en fluidez, dirección artística, combate táctico, monturas y espectáculo cinematográfico en tiempo real.

## 1.1 Reglas Inquebrantables de Producción (Zero-Compromise Rules)

1. **Pipeline 100% Nativo de Unreal Engine 5.9:**
   - **Renderizado e Iluminación:** `Lumen` (Hardware/Software Ray Tracing GI y Reflections), `Nanite` + `Nanite Tessellation` para toda la geometría de entornos/arquitectura/rocas, `Virtual Shadow Maps (VSM)` para sombras nítidas de sables y arquitectura, `Volumetric Fog` y `Sky Atmosphere`. Prohibido usar *Baked Lightmaps* estáticos que rompan la iluminación dinámica del sable de luz.
   - **Personaje Protagonista:** Construido **100% sobre MetaHuman nativo de UE 5.9** (`RigLogic` Face Rig + `Groom Strands` reales + `MetaHuman Bodies` + `ML Deformer` `< 0.35 ms` + `Chaos Panel Cloth` vía Dataflow). **Prohibido** reutilizar mallas viejas de Blender o cuerpos humanos de Tripo para el protagonista.
   - **Locomoción y Combate:** `Motion Matching` + `Pose Search Databases` + `Chooser Tables` basado en `GameAnimationSample (GASP)` conectado a `UJediAnimInstance` y `UAnimNotifyState_SaberTrace` (ya escritos y compilados en C++). Todo ataque, esquiva, parry y finisher usa `EnableRootMotion = true` y `Layered blend per bone` desde `spine_01`.
   - **VFX y Audio:** Todos los efectos (hoja de sable, chispas de colisión, decals incandescentes, polvo de Speeder, distorsión de la Fuerza, lluvia ácida, ventiscas, fuego) corren en **Niagara GPU**. Toda la música adaptativa y el zumbido reactivo del sable corren en **MetaSounds + Quartz** (sincronizados al pulso musical y velocidad de giro del sable).
   - **Cero Vídeos Pregrabados:** Las 10 cinemáticas de apertura (`LS_L01_Intro`..`LS_L10_Intro`) y las de cierre (`LS_L01_Outro`..`LS_L10_Outro`) se ejecutan en **Level Sequencer en tiempo real** con `Cine Camera Actor` (lentes 35mm / 50mm / 85mm), transición continua al hombro (`PlayBlend = 0.5–0.6s`) sin pantalla negra, preservando siempre el atuendo, empuñadura, cristal Kyber y suciedad climática del jugador.

2. **Estado del C++ (YA COMPILADO — NO ROMPER):**
   - El proyecto ya cuenta con **36 archivos C++** en `c:\Proyectos\El juego definitivo\Source\StarWarsUE59\` compilados limpiamente con **Visual Studio Community 2026 (`MSVC 14.52`)** generando `Binaries\Win64\UnrealEditor-StarWarsUE59.dll` con **0 errores**.
   - Antes de añadir lógica en Blueprints, verifica si ya existe en C++ (`ULightsaberCombatComponent`, `UForcePowersComponent`, `UJediAnimInstance`, `UAnimNotifyState_SaberTrace`, `AStarWarsMountPawn`, `UMountRiderComponent`, `AStarWarsEnemyBase`, `AStarWarsAIController`, `USkillTreeComponent`, `ULightsaberVFXComponent`, `UDynamicMusicAndSaberAudioComponent`, `UStarWarsGameInstance`, `UMainMenuWidget`, `UChapterSelectorWidget`, `UDiegeticTutorialWidget`, `UMinimalHUDWidget`). Extiende esas clases en Blueprints (`BP_*`), no las dupliques.

3. **Tope Estricto de Presupuesto Tripo AI: ≤ 2,945 Créditos (IRREBASABLE):**
   - El límite absoluto es **2,945 créditos** (desglosados en `Docs/04_Tripo_2900_Credit_Budget_Plan.md`: **2,420 cr** producción + **480 cr** reserva de contingencia + **45 cr** micro-buffer de pulido hero).
   - **0 CRÉDITOS** en terrenos, rocas, montañas, nieve, vegetación o árboles (usar packs de Fab + Megascans + `MW Landscape Auto Material`).
   - **0 CRÉDITOS** en cuerpos humanos completos (protagonista = MetaHuman UE 5.9; 40 enemigos humanos modulares = `SKM_Manny` / `SKM_Quinn` / `SK_PurgeTrooper` con cascos/armaduras/armas acoplados por sockets y `Material Instances`).
   - **0 CRÉDITOS** en los 56 assets ya existentes en `C:\Proyectos\Jedi\public\models\` (5 enemigos, 4 sables, 2 naves, 34 módulos sci-fi): impórtalos primero con `Tools/import_existing_assets.py`.
   - Toda generación en `tripo-studio` sigue el protocolo: **Draft (10–15 cr) → Validación visual → HD + PBR 4K (30–40 cr)**.

4. **Política Estricta de Audio y ElevenLabs:**
   - **ElevenLabs MCP** se reserva **EXCLUSIVAMENTE** para las voces principales en español (Kaelen Varr, Sera Vance, Lord Malakor, La Décima Hermana / Veyra Korr, Inquisidores Vaelor y Nyx, Maestro Orin Tahl, Krall-09 y Darth Velor).
   - **0 créditos de ElevenLabs** en pasos, impactos, explosiones, ambiente, viento, lluvia o zumbidos: usar el banco local **Sonniss GDC 2026** (`C:\Proyectos\Audio_SFX\Sonniss_GDC2026\`), **`Essential_Foosteps_SK`** (`Content\Essential_Foosteps_SK\`) mapeado a `Physical Surfaces` y síntesis procedural en **MetaSounds**.

5. **AAA Quality Gate (Estándar para Superar a *Star Wars Jedi: Survivor*):**
   - **60 FPS estables** en resolución 1440p/4K con TSR/DLSS, **cero traversal stutter** (World Partition + HLODs + PSO Precaching + `Streaming Sources` anticipados en Speeder).
   - **Selector Directo de los 10 Capítulos desbloqueado desde el primer segundo** (`bAlwaysUnlocked = true` en `Data/Levels_1_To_10.json`), con calibración automática de `InitialLoadout` (posturas, poderes, HP, Fuerza, estimulantes y puntos de habilidad) al saltar a cualquier planeta.
   - **Combate táctico legible:** Sistema de *Attack Tokens* (máx. 2 cuerpo a cuerpo + 3 tiradores activos), telegrafía visual clara (ataque normal vs. destello rojo imbloqueable), *Hitstop* (`0.05x` por `0.06s`), chispas Niagara y desmembramiento/desarme en droides y finishers.
   - **Tutorial diegético no intrusivo:** Nunca pantallas de texto largas; prompts dinámicos adaptados automáticamente a Teclado/Ratón o Gamepad con **pausa táctica suave (`TimeDilation = 0.08`)** en el primer Parry, Force Push, Force Pull, Force Slow, Montura y cambio de postura.

---

# SECCIÓN 2 — GUIÓN COMPLETO Y EXTENSO DEL JUEGO (*STAR WARS: ASH OF THE ARCHIVE*, ACTOS 1 AL 10)

## 2.1 Sinopsis General y Arco de Personajes

Cinco años después de la **Orden 66**, la galaxia vive bajo la sombra de acero del Imperio Galáctico. Mientras la Inquisición caza a los últimos supervivientes Jedi, el Emperador aprueba en secreto la **Operación Ceniza Silenciosa**: localizar y borrar de la existencia los **diez nodos encriptados del Archivo Kyber de Tython**, una red descentralizada diseñada por el Maestro Archivista **Orin Tahl** antes de caer en el Templo. Quien reúna los diez nodos poseerá no solo los tratados perdidos de la esgrima Jedi, sino el registro vivo de los niños sensibles a la Fuerza ocultos en el Borde Exterior.

### Elenco Principal

- **Kaelen Varr (Protagonista — 21 años, MetaHuman 4K/8K):** Padawan superviviente de la Orden 66 y antiguo aprendiz del Maestro Orin Tahl. Escondido como desguazador en los astilleros de chatarra de Bracca, guarda envuelta en tela la empuñadura dañada de su maestro y una **Llave-Holocrón Fragmentada**.
  - **Personalidad y Arco (Exacto a Cal Kestis en *Star Wars Jedi: Fallen Order*):** Valiente, decidido y profundamente leal, pero marcado por una soledad serena y el peso silencioso de haber sobrevivido cuando su maestro cayó. No es arrogante ni temerario: observa antes de saltar, siente empatía genuina por los caídos (a través de Ecos de la Fuerza), muestra una calidez sincera y cómplice con su droide `K4-L`, y cuando la situación exige coraje, da un paso al frente sin dudar. A lo largo de los 10 actos pasa de la culpa del superviviente a convertirse en un verdadero Caballero Jedi capaz de dominar las 4 posturas (`Single`, `Double-Bladed`, `Dual-Wield`, `Crossguard`) y rechazar la tentación del Lado Oscuro.
- **K4-L ("Kal" — Droide Compañero):** Droide táctico de reconocimiento modificado que se acopla a la espalda de Kaelen. Expresivo mediante pitidos melódicos, inclinaciones de cabeza y luces de visor turquesa. Proyecta el Mapa Holográfico 3D interactivo, hackea terminales imperiales, escanea fauna/reliquias y lanza cápsulas estimulantes (`Stim Canisters`) en mitad del combate.
- **Sera Vance (Aliada y Piloto):** Ex-ingeniera de los astilleros orbitales de Corellia convertida en contrabandista pragmática. Capitana de la corbeta ligera **`Aegis-9`** (la nave hub que sirve de menú principal en tiempo real y base de viaje entre planetas). Su humor seco y realismo sirven de ancla humana para Kaelen.
- **La Décima Hermana — Veyra Korr (Antagonista Actos 1–5):** Inquisidora implacable, ágil y obsesiva que empuña un sable de doble hoja giratoria. Caza a Kaelen desde Bracca hasta el duelo definitivo bajo los soles gemelos de Tatooine.
- **Inquisidores Vaelor (*The Twin-Arc*) y Nyx (*The Duelist*):** Lugartenientes de élite de la Inquisición presentes en el catálogo de encuentros avanzados (`ENM_NEW_25` y `ENM_NEW_26`), desplegados en asaltos imperiales y pruebas de élite para probar las posturas de Kaelen antes de llegar a Malakor.
- **Lord Malakor — El Inquisidor Archivista (Antagonista Principal):** Antiguo Caballero Jedi de los Bibliotecarios del Templo y compañero de linaje del Maestro Orin Tahl. Quebrado por la tortura imperial, ahora dirige la purga del Archivo Kyber convencido de que la memoria de los Jedi solo trae sufrimiento. Empuña un sable de guarda cruzada rojo agrietado e inestable.

---

## 2.2 Capítulo por Capítulo (Actos 1 al 10)

---

### ACTO 01 — BRACCA: CENIZAS DEL DESGUACE
- **Mapa:** `/Game/Maps/L01_Bracca_Scrapyard` | **Bioma:** Cementerio industrial de Destructores Venator bajo lluvia ácida nocturna.
- **Montura:** Ninguna (Enfoque 100% en locomoción, parkour, combate `Single` y `Force Push`).
- **Loadout Inicial:** Postura `Single` (Kyber Azul), `100 HP`, `100 Fuerza`, `2 Stims`, `0 SP`.

#### Por qué llega Kaelen y qué avanza en la trama
Kaelen lleva cinco años oculto cortando el blindaje de viejos Destructores Venator de la República en el Sector 4 de Bracca. Una tormenta electromagnética provoca una resonancia involuntaria en la Llave-Holocrón que oculta en su taller; un droide sonda imperial capta la firma Kyber y en cuestión de minutos una lanzadera de la Inquisición desciende sobre el desguace. Kaelen se ve forzado a encender su sable por primera vez desde la Orden 66 para proteger a `K4-L`, abrirse paso por la quilla partida del Venator y abordar la corbeta `Aegis-9` de Sera Vance, quien le entrega las coordenadas cifradas del primer nodo en **Bogano**.

#### Ambiente, Clima, Iluminación Lumen y Sonido
- **Geografía y Clima:** Esqueletos titánicos de naves de la República inclinados a 30° sobre barrancos de chatarra oxidada, pasarelas metálicas mojadas, grúas gigantes y trenes de carga colgantes. Lluvia ácida constante que moja piel y tela (`WetnessAmount = 0.85`, `RainDropRippleIntensity = 0.90`).
- **Paleta e Iluminación Narrativa Lumen:** Cielo nocturno azul-pizarra frío con niebla volumétrica densa. El peligro imperial se marca con **reflectores rojos giratorios** y disparos bláster carmesí. El camino seguro de parkour y escape se guía siempre con **balizas industriales ámbar cálido**, sopletes naranjas, vapor iluminado desde abajo y los destellos turquesa del visor de `K4-L`.
- **Paisaje Sonoro (Sonniss + Footsteps):** Lluvia metálica repiqueteando sobre chapas huecas, crujidos profundos de vigas de acero cediendo al viento, sirenas lejanas de turno de desguace y el zumbido limpio y vibrante del sable azul contrastando con el chisporroteo del agua evaporándose sobre la hoja.

#### Guión de Cinemática Inicial (`LS_L01_Intro` — Tiempo Real, 95 seg)
- **Plano 1 (Lente 50mm, f/2.0, DoF superficial):** Primer plano del rostro MetaHuman de Kaelen bajo la lluvia. Gotas reales resbalan por su mandíbula limpia (sin barba); chispas anaranjadas de un soplete iluminan sus ojos celestes oscuros, serenos pero alerta. Su expresión refleja la determinación contenida de quien sabe que su escondite ha terminado.
- **Plano 2 (Lente 35mm, grúa descendente):** La cámara retrocede revelando la quilla partida de un Venator colosal. `K4-L` salta sobre una viga emitiendo un trino de alarma roja y proyecta un holograma táctico: una lanzadera imperial Lambda atraviesa las nubes volumétricas con escolta de cazas TIE.
- **Plano 3 (Lente 85mm → transición continua a 35mm al hombro, `PlayBlend = 0.6s`):** La rampa de la lanzadera se abre; **La Décima Hermana (Veyra Korr)** baja envuelta en humo rojo: *«Registren el Sector 4. No dejen piedra sin levantar. El Padawan está aquí.»* En las sombras de la pasarela, Kaelen desenrolla la tela mojada de su empuñadura, mira a `K4-L` con una breve sonrisa cómplice y firme, y la cámara se desliza sin corte detrás de su hombro derecho cediendo el control al jugador.
- **Diálogo Clave:**
  - *K4-L:* *(Trino grave y rápido de alerta)*
  - *Kaelen:* «Lo sé, Kal. Cinco años escondidos… y se acabó el tiempo. Quédate cerca de mí.»

#### Recorrido de Gameplay, Tutorial Contextual y Enemigos
1. **Sala 1 — Pasarela de Sopletes (Tutorial Combate y Parry con Pausa Táctica):** `2x Imperial Scout Trooper` (`ENM_EX_02`) y `1x Imperial Stormtrooper` (`ENM_EX_01`). Al primer ataque enemigo, el tiempo se frena suavemente (`TimeDilation = 0.08`) con prompt diegético `[RMB / LB] Bloqueo y Parry Perfecto`. Al desviar el golpe, el *Hitstop* y las chispas Niagara enseñan al jugador la ruptura de postura.
2. **Parkour 1:** Escalada en placas amarillas desgastadas → primer **Wall-Run** en muro inclinado del casco Venator iluminado en ámbar → tirolesa de cable de grúa con lluvia de chispas → aterrizaje sobre vagón de carga.
3. **Sala 2 — Hangar de Chatarrería (Desbloqueo y Tutorial `Force Push`):** `3x Imperial Stormtrooper` (`ENM_EX_01`), `1x Imperial Recon Sniper` (`ENM_NEW_02`) en pasarela alta y `1x Viper-X Recon Probe Droid` (`ENM_NEW_10`). Pausa táctica contextual `[F / RT]` para lanzar `Force Push`, derribando una compuerta de contención y arrojando enemigos al abismo.
4. **Sala 3 — Cubierta del Reactor Venator:** `2x Imperial Riot Shield Trooper` (`ENM_NEW_03`), `2x Imperial Stormtrooper` (`ENM_EX_01`), `1x Imperial Light Skirmisher` (`ENM_NEW_01`) y `1x Syndicate Corporate Guard` (`ENM_EX_04`) colaborando con el bloqueo.
5. **Sala 4 — Plataforma de Aterrizaje `Aegis-9` (Jefe de Nivel):** Escolta inicial de `2x Imperial Scout Trooper` + **Sargento-Comandante Drax** (Purge Trooper Electro-Pica basado en `ENM_EX_03` / `ENM_NEW_04`).

#### Batalla de Jefe: Sargento-Comandante Drax (3 Fases)
- **Fase 1 (100%–66% HP):** Estocadas largas con electro-pica (parreables) y barrido giratorio doble; un Parry en el segundo giro rompe su guardia y abre ventana de combo.
- **Fase 2 (66%–33% HP):** Sobrecarga eléctrica azul-violeta en la pica; introduce ataques con **destello rojo imbloqueable** (tutorial contextual de esquiva corta con i-frames `[Shift / B]`) y salto con onda de choque.
- **Fase 3 (33%–0% HP):** Despliega `2x Viper-X Recon Probe Droid` y encadena combo agresivo de 4 golpes. Al vaciar su postura, Kaelen ejecuta un finisher con Root Motion que parte la electro-pica y lo arroja contra las cajas de carga.

#### Guión de Cinemática Final (`LS_L01_Outro` — 55 seg)
- **Plano 1 (Lente 35mm, cámara en mano dinámica):** La corbeta `Aegis-9` baja entre los reflectores imperiales barriendo la plataforma con sus cañones láser. La rampa hidráulica se despliega entre vapor y chispas.
- **Plano 2 (Lente 50mm):** Sera Vance asoma por la escotilla gritando por encima de los motores: *«¡Si piensas quedarte a charlar con la Inquisición, hazlo en otra nave! ¡Sube ya, chico!»* Kaelen salta a bordo con `K4-L` aferrado a su espalda mientras la Décima Hermana aparece al fondo del muelle encendiendo su hoja doble roja entre la lluvia.
- **Plano 3 (Lente 35mm, interior de cabina):** Ya en órbita, Kaelen coloca la Llave-Holocrón sobre la mesa holográfica; un haz azul proyecta un planeta verde y ventoso: **Bogano**. *Kaelen (mirada resuelta):* «Mi maestro ocultó el primer nodo allí. Si la Inquisición lo encuentra antes que nosotros… todo habrá sido en vano.»

---

### ACTO 02 — BOGANO: LA AGUJA SUMERGIDA
- **Mapa:** `/Game/Maps/L02_Bogano_SunkenSpire` | **Bioma:** Mesetas de piedra caliza verde-dorada, viento constante y ruinas Jedi-Zeffo parcialmente inundadas.
- **Montura:** Biológica — **`Korrak`** (lagarto-corredor ágil de cañón).
- **Loadout Inicial:** Postura `Single`, `Force Push`, `115 HP`, `110 Fuerza`, `2 Stims`, `2 SP`. Desbloquea **`Force Pull`** y monta biológica.

#### Por qué llega Kaelen y qué avanza en la trama
La Llave-Holocrón señala la Aguja Sumergida de Bogano, un observatorio olvidado donde el Maestro Orin Tahl escondió el **Primer Nodo del Archivo Kyber**. Kaelen descubre que el Imperio ya ha enviado avanzadas de reconocimiento y, tras superar las pruebas de la cripta inundada, recupera el holograma póstumo de su maestro: el Archivo está dividido en 10 nodos y **Lord Malakor** ya ha rastreado la señal hacia **Felucia**.

#### Ambiente, Clima, Iluminación Lumen y Sonido
- **Geografía y Clima:** Amplias mesetas herbosas cortadas por abismos profundos, puentes de piedra milenarios, cascadas que caen hacia la niebla y una torre circular semi-inundada con canales subterráneos. Viento cálido constante que agita la hierba Nanite y la ropa Chaos Cloth.
- **Paleta e Iluminación Narrativa Lumen:** Exterior luminoso con rayos de sol dorados cálidos atravesando nubes ligeras; las entradas a ruinas y salientes escalables brillan bajo luz natural cálida. En el interior sumergido, **cristales Kyber cian** incrustados en los muros proyectan cáusticas sobre el agua; los puestos avanzados imperiales rompen la armonía con bengalas rojas y focos blancos fríos.
- **Paisaje Sonoro:** Silbido del viento sobre pastizales, trinos de fauna local, eco cristalino del agua goteando en bóvedas de piedra y pasos diferenciados entre hierba húmeda, caliza seca y agua poco profunda (`Essential_Foosteps_SK`).

#### Guión de Cinemática Inicial (`LS_L02_Intro` — 75 seg)
- **Plano 1 (Lente 35mm, panorámica aérea):** La `Aegis-9` desciende suavemente sobre la meseta, aplastando la hierba con el empuje de sus repulsores mientras la Aguja Sumergida se recorta al fondo bañada en oro.
- **Plano 2 (Lente 50mm):** En la rampa, Sera entrega un comunicador a Kaelen: *«Tormenta iónica en la atmósfera alta. Si bajan cazas imperiales, tendrás tres minutos para volver.»* Kaelen asiente con calma y agradece con sinceridad.
- **Plano 3 (Lente 85mm → 35mm al hombro):** A diez metros, un **Korrak** salvaje observa a Kaelen desde una roca. Kaelen da un paso sereno, extiende la mano derecha usando la Fuerza; su rostro muestra empatía genuina (estilo Cal Kestis conectando con la fauna). La criatura baja la cabeza aceptándolo y la cámara pasa sin cortes a gameplay.

#### Recorrido de Gameplay, Montura, Parkour y Enemigos
1. **Sector 1 — Meseta de los Vientos (Tutorial Montura `Korrak`):** Prompt diegético `[E / Y] Montar Korrak`. Travesía de 900 metros saltando grietas de 12 metros, galopando pendientes de 30° y realizando un desmontaje aéreo hacia una cornisa elevada. Enemigos: `4x Felucian Stalker Hound` (variante fauna Bogano vía MI, `ENM_NEW_18`) y `1x Obsidian Armored Behemoth` juvenil (`ENM_NEW_22` variante roca).
2. **Sector 2 — Puente Roto (Desembarco Imperial):** `3x Imperial Stormtrooper` (`ENM_EX_01`), `2x Imperial Scout Trooper` (`ENM_EX_02`), `1x Imperial Recon Sniper` (`ENM_NEW_02`) y `1x Imperial Flametrooper` (`ENM_NEW_06` — `Force Push` detona su tanque).
3. **Sector 3 — Cripta Inundada (Desbloqueo y Tutorial `Force Pull`):** Pausa táctica contextual `[Q / LT]` para aprender **`Force Pull`**: bajar puentes levadizos, arrancar escudos a `2x Imperial Riot Shield Trooper` (`ENM_NEW_03`), y atraer al combate a `2x Purge Trooper` (`ENM_EX_03`) + `1x DT-Heavy Suppression Droid` (`ENM_NEW_13`) + `2x Viper-X Recon Probe Droid` (`ENM_NEW_10`). Parkour: doble Wall-Run en pilares con musgo + balanceo en lianas atraídas con `Force Pull`.
4. **Sector 4 — Cámara del Núcleo Sumergido (Jefe de Nivel):** **Guardián Constructo MK-IV** (basado en `ENM_NEW_39` / `ENM_NEW_28`).

#### Batalla de Jefe: Guardián Constructo MK-IV (3 Fases)
- **Fase 1 (100%–66% HP):** Golpes pesados con maza de piedra-cortosis; un Parry preciso expone su núcleo pectoral brillante.
- **Fase 2 (66%–33% HP):** Activa escudo de energía frontal y barre la sala con un haz láser bajo (saltar por encima). Tras su carga fallida, Kaelen usa **`Force Pull`** sobre el núcleo para abrirlo y castigarlo.
- **Fase 3 (33%–0% HP):** El agua exterior se electrifica y dos columnas colapsan (`DL_Boss_Arena_State2`). Kaelen utiliza `Force Pull` en un contrapeso antiguo del techo para aplastar la armadura del Guardián y rematarlo.

#### Guión de Cinemática Final (`LS_L02_Outro` — 60 seg)
- **Plano 1 (Lente 50mm):** Kaelen inserta la Llave-Holocrón en el pedestal central. El Primer Nodo se ilumina y proyecta al **Maestro Orin Tahl**: *«Si escuchas esto, Kaelen, el Templo ha caído. No cargues solo con el pasado… protege el futuro. Los nodos te guiarán.»*
- **Plano 2 (Lente 85mm):** Primer plano de los ojos celestes oscuros de Kaelen: una breve sombra de duelo cruza su rostro (micro-expresión FACS de tristeza contenida), reemplazada enseguida por firmeza. `K4-L` apoya su cabezal contra su hombro con un pitido afectuoso.
- **Plano 3 (Lente 35mm):** El holograma marca **Felucia** en rojo: señal imperial detectada. Kaelen: *«No dejaremos que Malakor toque otro santuario. Vamos, Kal.»*

---

### ACTO 03 — FELUCIA: DOSEL BIOLUMINISCENTE
- **Mapa:** `/Game/Maps/L03_Felucia_BiolumeCanopy` | **Bioma:** Selva alienígena vertical de hongos gigantes translúcidos, esporas flotantes y pantanos fosforescentes.
- **Montura:** Biológica — **`Vexar`** (cuadrúpedo trepador de selva, variante MI de `SK_Mount_BioRunner`).
- **Loadout Inicial:** `Single` + desbloqueo de **`Double-Bladed`** (Kyber Verde), `130 HP`, `125 Fuerza`, `3 Stims`, `4 SP`.

#### Por qué llega Kaelen y qué avanza en la trama
Siguiendo la traza del segundo nodo, la `Aegis-9` aterriza bajo el dosel de Felucia. La Décima Hermana ya ha desplegado estaciones de bombeo imperiales y cazadores para arrasar el santuario oculto en las copas fúngicas. En el banco de trabajo de la nave, Kaelen acopla un segundo emisor rescatado, desbloqueando la postura **`Double-Bladed`** —indispensable para el control de masas y el desvío encadenado de fuego bláster.

#### Ambiente, Clima, Iluminación Lumen y Sonido
- **Geografía y Clima:** Troncos fúngicos de 40 metros con sombreros translúcidos (`Subsurface Scattering`), raíces colgantes gigantes, pozos de esporas tóxicas y plataformas metálicas imperiales clavadas en la selva viva. Humedad tropical (`WetnessAmount = 0.45`), neblina orgánica y partículas Niagara de esporas bioluminiscentes violetas y turquesas.
- **Paleta e Iluminación Narrativa Lumen:** Contraste hipnótico entre la selva bioluminiscente fría (violeta/cian) y **haces de sol cálidos dorado-verdosos** que atraviesan el dosel señalando el camino hacia el santuario. Los campamentos imperiales arden con focos rojos y humo negro aceitoso.
- **Paisaje Sonoro:** Coro de insectos alienígenas, pulsos húmedos de esporas al estallar, zumbido grave y envolvente de la doble hoja del sable al girar, y el rugido subterráneo de bestias apex resonando entre raíces.

#### Guión de Cinemática Inicial (`LS_L03_Intro` — 80 seg)
- **Plano 1 (Lente 50mm, macro):** Esporas violetas flotan frente al parabrisas de la `Aegis-9` oculta bajo un hongo colosal.
- **Plano 2 (Lente 50mm, detalle de manos 4K):** En el banco de trabajo, Kaelen ensambla el segundo emisor; venas, tendones y callos de sus manos brillan bajo chispas azules. Enciende ambas hojas por primera vez: el reflejo verde esmeralda ilumina su rostro decidido.
- **Plano 3 (Lente 35mm → transición continua al hombro):** Explosiones lejanas sacuden el dosel; una manada de **Vexar** galopa sobre las raíces huyendo de patrullas imperiales. Kaelen sale a la pasarela orgánica y toma el control inmediato.

#### Recorrido de Gameplay, Montura, Parkour y Enemigos
1. **Sector 1 — Sendero de Esporas (Montura `Vexar`):** 1.2 km de travesía rápida por raíces elevadas, saltos sobre hongos elásticos y derribo de barricadas imperiales. Enemigos: `5x Felucian Stalker Hound` (`ENM_NEW_18`) y `2x Imperial Jumptrooper` (`ENM_NEW_05`).
2. **Sector 2 — Estación de Bombeo Imperial (Tutorial `Double-Bladed` con Pausa Táctica):** Prompt `[1-4 / D-Pad] Cambiar a Double-Bladed` y desvío múltiple continuo. Enemigos: `4x Imperial Stormtrooper` (`ENM_EX_01`), `2x Imperial Riot Shield Trooper` (`ENM_NEW_03`), `1x DT-Heavy Suppression Droid` (`ENM_NEW_13`) y `1x Imperial Recon Sniper` (`ENM_NEW_02`).
3. **Sector 3 — Puente de Raíces Colgantes (Parkour + Emboscada):** Saltos entre sombreros de hongos, Wall-Run en troncos cristalinos y tirolesas. Emboscada de `2x BX-Viper Assassin Droid` (`ENM_NEW_11`), `2x Purge Trooper` (`ENM_EX_03`) y `2x Seeker Kamikaze Micro-Droid` (`ENM_NEW_14`).
4. **Sector 4 — Pozo del Sacrificio Fúngico (Jefe de Nivel):** **Apex Rancor-Fúngico "Maw-Spore"** (`ENM_NEW_21` / `ENM_NEW_22` variante boss).

#### Batalla de Jefe: Apex Rancor-Fúngico "Maw-Spore" (3 Fases)
- **Fase 1 (100%–66% HP):** Zarpazos amplios (Parry en el revés aturde su brazo) y embestida destructiva contra pilares fúngicos.
- **Fase 2 (66%–33% HP):** Expulsa nubes de esporas explosivas y agarre rojo imbloqueable; Kaelen usa **`Force Pull`** para arrancar bulbos volátiles del entorno y lanzarlos a su fauces abiertas, rompiendo su postura.
- **Fase 3 (33%–0% HP):** Furia frenética con golpes sísmicos triples; al quebrar la postura final, Kaelen salta sobre su lomo con la doble hoja en un finisher con Root Motion.

#### Guión de Cinemática Final (`LS_L03_Outro` — 50 seg)
- **Plano 1 (Lente 50mm):** Kaelen extrae el Segundo Nodo de una cápsula Jedi cubierta de raíces bioluminiscentes. `K4-L` descifra una transmisión imperial interceptada: el tercer nodo ya fue saqueado y enviado a la Fundición 7 de **Lothal**.
- **Plano 2 (Lente 35mm):** Mientras las naves imperiales sobrevuelan la selva, Kaelen mira hacia el cielo con calma acerada: *«No nos queda tiempo para escondernos. Si el Imperio tiene el nodo de Lothal, iremos a sacárselo de las manos.»*

---

### ACTO 04 — LOTHAL: LA FUNDICIÓN IMPERIAL
- **Mapa:** `/Game/Maps/L04_Lothal_ImperialFoundry` | **Bioma:** Estepa dorada industrializada bajo cielo ocre y megafundición imperial con hornos de plasma.
- **Montura:** Speeder Repulsor — **`Valkyrie-7`** (`Mount_Speeder_Valkyrie7`).
- **Loadout Inicial:** `Single`, `Double-Bladed`, `145 HP`, `140 Fuerza`, `3 Stims`, `6 SP`. Desbloquea **`Force Slow / Stasis`** y pilotaje de Speeder.

#### Por qué llega Kaelen y qué avanza en la trama
El Imperio arrancó el tercer nodo de un templo antiguo de Lothal y lo trasladó al núcleo de seguridad de la Fundición 7 para descifrar su encriptación. Con baterías antiaéreas bloqueando el cielo, Kaelen roba un Speeder Repulsor `Valkyrie-7`, cruza la autopista logística a máxima velocidad, despierta el poder **`Force Slow / Stasis`** para atravesar turbinas de plasma mortales y recupera el nodo antes de que sea enviado a la base móvil de la Décima Hermana en Tatooine.

#### Ambiente, Clima, Iluminación Lumen y Sonido
- **Geografía y Clima:** Praderas de hierba dorada azotadas por el viento y contaminadas por chimeneas colosales; autopistas de ferrocreto elevadas; naves industriales con crisoles de metal fundido, pistones hidráulicos gigantes y puentes grúa.
- **Paleta e Iluminación Narrativa Lumen:** Atardecer ocre contaminado en el exterior; dentro de la fundición, el **brillo naranja incandescente del metal fundido** en los niveles bajos avisa del peligro mortal, las **lámparas amarillas de mantenimiento** guían los conductos seguros, y la luz blanca-fría estéril domina las salas de control imperiales.
- **Paisaje Sonoro:** Rugido grave y vibrante de turbinas repulsoras del Speeder con efecto Doppler al adelantar convoyes, martillazos rítmicos de prensas hidráulicas, sirenas de fundición y la distorsión temporal grave de `Force Slow` en MetaSounds.

#### Guión de Cinemática Inicial (`LS_L04_Intro` — 85 seg)
- **Plano 1 (Lente 35mm, tracking rasante):** La hierba dorada de Lothal se dobla violentamente al paso de un convoy de speeders imperiales; al fondo, la megafundición vomita humo negro contra el sol ocre.
- **Plano 2 (Lente 50mm):** Desde una colina, Kaelen baja sus electrobinoculares. Voz de Sera por radio: *«Escudo antiaéreo activo en toda la planta. Tendrás que entrar por la autopista, chico.»* Kaelen: *«Perfecto. Me vendrá bien un vehículo.»*
- **Plano 3 (Lente 35mm → cámara dinámica de Speeder, `PlayBlend = 0.5s`):** Kaelen se desliza por la ladera, neutraliza con un toque limpio a un explorador junto a un `Valkyrie-7` encendido, salta al asiento y acelera lanzando una estela de polvo Niagara.

#### Recorrido de Gameplay, Speeder, Parkour y Enemigos
1. **Sector 1 — Autopista Logística de la Estepa (Tutorial Speeder `Valkyrie-7`):** Tramo de 2.4 km hasta `3200 cm/s` con turbo (`[Shift / RT]`), derrape lateral (*drift*), rampas metálicas sobre convoyes y ruptura de barreras de energía. Enemigos: `4x Imperial Speeder Scout`, `4x Imperial Stormtrooper` (`ENM_EX_01`) en barricadas y `2x Imperial Recon Sniper` (`ENM_NEW_02`).
2. **Sector 2 — Naves de Fundición (Desbloqueo y Tutorial `Force Slow`):** Pausa táctica contextual `[C / RB]` para congelar temporalmente ventiladores de plasma y pistones gigantes. Enemigos: `3x Imperial Stormtrooper`, `2x Imperial Riot Shield Trooper` (`ENM_NEW_03`), `2x Purge Trooper Electro-Pike` (`ENM_NEW_04`) y `1x Heavy Assault Gunner` (`ENM_NEW_07`).
3. **Sector 3 — Pasarelas del Reactor (Parkour + Combate):** Wall-Run sobre acero pulido reflejando llamas (Lumen Reflections), tirolesas entre grúas. Enemigos: `2x Imperial Jumptrooper` (`ENM_NEW_05`), `2x BX-Viper Assassin Droid` (`ENM_NEW_11`), `2x Viper-X Recon Probe Droid` (`ENM_NEW_10`) y `1x Syndicate Jetpack Bounty Hunter` (`ENM_NEW_15`).
4. **Sector 4 — Patio de Carga Exterior (Jefe de Nivel):** **AT-ST Experimental "Ironclad-9"** (`ENM_NEW_28` variante blindada) + refuerzos.

#### Batalla de Jefe: AT-ST Experimental "Ironclad-9" (3 Fases)
- **Fase 1 (100%–66% HP):** Cañones bláster gemelos (desviables a la cabina con `Double-Bladed`) y minas de proximidad (devolvibles con `Force Push`).
- **Fase 2 (66%–33% HP):** Escudo frontal + salva de misiles guiados; Kaelen usa **`Force Slow`** para detener los misiles en el aire y **`Force Push`** para estrellarlos contra las articulaciones de las piernas.
- **Fase 3 (33%–0% HP):** El caminante cae de rodillas (`DL_Boss_Arena_State2`); salen `2x Imperial Riot Shield Trooper` de escolta. Kaelen escala la cabina, corta la escotilla con el sable y sobrecarga el reactor antes de saltar a salvo.

#### Guión de Cinemática Final (`LS_L04_Outro` — 55 seg)
- **Plano 1 (Lente 50mm):** Con el tercer nodo asegurado en su cinturón, `K4-L` hackea el registro de vuelo del patio de carga: una baliza cifrada emite desde **Tatooine**, firmada deliberadamente con el código de la Décima Hermana.
- **Plano 2 (Lente 50mm):** Sera advierte por comunicador: *«Es una trampa de manual, Kaelen. Lo sabes, ¿verdad?»* Kaelen mira el humo de la fundición con una calma firme: *«Sí. Pero también es la única forma de quitarla de encima antes de llegar a los nodos internos. Prepara la Aegis-9.»*

---

### ACTO 05 — TATOOINE: PERSECUCIÓN EN EL MAR DE DUNAS
- **Mapa:** `/Game/Maps/L05_Tatooine_DuneSeaChase` | **Bioma:** Soles gemelos abrasadores, dunas dinámicas, cañones de arenisca roja y puesto de escucha oculto en un esqueleto de dragón Krayt.
- **Montura:** Speeder Repulsor — **`Valkyrie-7`** (tramo más rápido del juego: 3.1 km).
- **Loadout Inicial:** `Single`, `Double-Bladed` + desbloqueo de **`Dual-Wield`**, `160 HP`, `155 Fuerza`, `4 Stims`, `8 SP`.

#### Por qué llega Kaelen y qué avanza en la trama
Veyra Korr (La Décima Hermana) usa la señal del cuarto nodo como cebo en el Cañón del Mendigo. Tras una persecución demencial en Speeder bajo el fuego rasante de cazas TIE y el asalto a la fortaleza del Esqueleto Krayt, Kaelen divide su sable en dos hojas independientes —dominando la postura **`Dual-Wield`**— y derrota finalmente a su perseguidora, descubriendo que **Lord Malakor** ya está perforando el glaciar sagrado de **Ilum**.

#### Ambiente, Clima, Iluminación Lumen y Sonido
- **Geografía y Clima:** Dunas doradas interminables con estelas de arena Niagara, gargantas estrechas de arenisca roja con puentes naturales, túneles frescos y un gigantesco esqueleto fosilizado de dragón Krayt convertido en bastión imperial. Polvo seco sobre la ropa (`DustCoverage = 0.90`, `DustColorTint = Arena Ocre`) y distorsión térmica en el horizonte.
- **Paleta e Iluminación Narrativa Lumen:** Luz solar intensa con rebote GI cálido de arenisca guiando las salidas exteriores; interiores en penumbra con lámparas de plasma ámbar; en el coliseo final, la tormenta de arena creciente corta el brillo rojo carmesí del sable giratorio de Veyra.
- **Paisaje Sonoro:** Aullido agudo de motores TIE pasando a ras de suelo, viento arenoso golpeando roca, zumbido agudo y veloz de las dos hojas en `Dual-Wield` y ecos secos de blásteres en el cañón.

#### Guión de Cinemática Inicial (`LS_L05_Intro` — 90 seg)
- **Plano 1 (Lente 85mm, teleobjetivo con distorsión térmica):** Los soles gemelos arden sobre el horizonte. Polvo fino cubre el rostro firme y concentrado de Kaelen.
- **Plano 2 (Lente 35mm):** Kaelen salta una cresta de duna en su `Valkyrie-7` mientras tres cazas TIE cruzan por encima levantando cortinas de arena.
- **Plano 3 (Transición continua):** Transmisión abierta de Veyra Korr en el comunicador: *«Corre todo lo que quieras, Padawan. Tus maestros murieron mirando atrás.»* Kaelen aprieta los mandos del Speeder y el jugador toma el control a máxima velocidad.

#### Recorrido de Gameplay, Speeder, Parkour y Enemigos
1. **Sector 1 — Cañón del Mendigo (Persecución Speeder 3.1 km):** Saltos de 45 metros sobre barrancos, túneles con estalactitas y esquiva de bombardeo TIE. Enemigos: `5x Imperial Speeder Scout`, `2x Cyber-Marksman Bounty Hunter` (`ENM_NEW_17`) y torretas de cañón.
2. **Sector 2 — Campamento Mercenario:** `3x Syndicate Corporate Guard` (`ENM_EX_04`), `2x Syndicate Stim-Berserker` (`ENM_NEW_37`), `2x Dune Sand-Ripper` (`ENM_NEW_19`) y `1x Beskar-Plate Heavy Mercenary` (`ENM_NEW_16`).
3. **Sector 3 — Fortaleza del Esqueleto Krayt (Parkour + Tutorial `Dual-Wield`):** Escalada por costillas gigantes de Krayt, Wall-Run en cañones de arenisca. Pausa táctica contextual enseñando la cancelación de animación y contraataque automático de **`Dual-Wield`**. Enemigos: `3x Imperial Stormtrooper`, `2x Purge Electro-Blade Duelist` (`ENM_NEW_31`), `2x Imperial Rocket Trooper` (`ENM_NEW_09`) y `2x BX-Viper Assassin Droid` (`ENM_NEW_11`).
4. **Sector 4 — Coliseo de Arena bajo los Soles Gemelos (Jefe de Nivel):** **La Décima Hermana — Veyra Korr** (basada en rig Inquisitor `ENM_EX_05` / `ENM_NEW_26`).

#### Batalla de Jefe: La Décima Hermana — Veyra Korr (3 Fases)
- **Fase 1 (100%–66% HP):** Combos de 3 golpes parreables con doble hoja giratoria + lanzamiento de sable bumerán (bloqueable o esquivable).
- **Fase 2 (66%–33% HP):** `Force Pull` + estocada aérea roja imbloqueable y remolinos de arena; la postura **`Dual-Wield`** permite cancelar ataques para parrear instantáneamente sus ráfagas rápidas.
- **Fase 3 (33%–0% HP):** Tormenta de arena densa en el coliseo (`DL_Boss_Arena_State2`) y asalto continuo. Tras tres roturas de postura, Kaelen parte su empuñadura y la desarma; el impacto sobrecarga también el cristal Kyber original de Kaelen, dejándolo agrietado.

#### Guión de Cinemática Final (`LS_L05_Outro` — 70 seg)
- **Plano 1 (Lente 50mm):** Veyra cae de rodillas en la arena, respirando con dificultad. Kaelen mantiene las dos hojas encendidas, luego las apaga con serenidad: *«No soy como ellos, Veyra. Se acabó.»*
- **Plano 2 (Lente 85mm):** Veyra ríe con amargura: *«Crees que ganaste… Lord Malakor ya está abriendo el glaciar de Ilum. Cuando termine, no quedará ni un cristal que responda a los Jedi.»*
- **Plano 3 (Lente 50mm):** El sable de Kaelen chisporrotea y se apaga: su cristal Kyber está fracturado. Kaelen mira la empuñadura con calma y determinación: *«Entonces vamos a Ilum. A salvar el quinto nodo… y a forjar un nuevo comienzo.»*

---

### ACTO 06 — ILUM: EL GLACIAR FRACTURADO
- **Mapa:** `/Game/Maps/L06_Ilum_ShatteredGlacier` | **Bioma:** Ventisca perpetua, glaciares azul zafiro con refracción de hielo Nanite, excavaciones mineras imperiales y las Cavernas de Cristales Kyber.
- **Montura:** Biológica — **`Boreal`** (cuadrúpedo alpino de pelaje blanco grueso y cuernos rompehielo).
- **Loadout Inicial:** `Single`, `Double-Bladed`, `Dual-Wield`, `175 HP`, `170 Fuerza`, `4 Stims`, `10 SP`. Desbloquea **`Force Slam`** y nuevo Cristal Kyber.

#### Por qué llega Kaelen y qué avanza en la trama
Con su cristal original destruido en Tatooine, Kaelen llega al mundo sagrado de Ilum para encontrar un nuevo cristal Kyber resonante y rescatar el quinto nodo antes de que las perforadoras mineras de Lord Malakor colapsen las cavernas. Al descender al Santuario del Cristal Madre, Kaelen despierta **`Force Slam`** (golpe telequinético descendente), tiene su primer enfrentamiento holográfico directo con **Lord Malakor** y descubre que el Inquisidor Archivista se dirige a **Dathomir**.

#### Ambiente, Clima, Iluminación Lumen y Sonido
- **Geografía y Clima:** Llanuras heladas barridas por ventisca horizontal (partículas Niagara de nieve), trincheras mineras imperiales con grúas colosales, toboganes de hielo natural y cavernas catedralicias cubiertas de cristales translúcidos. Escarcha dinámica en rostro y ropa (`DustCoverage = 0.75`, `DustColorTint = Escarcha Blanca`), vaho real al respirar en el rostro MetaHuman.
- **Paleta e Iluminación Narrativa Lumen:** Exterior en azul glacial frío cortado por reflectores rojos imperiales; al penetrar en las cavernas, **cristales Kyber resonantes en blanco-dorado y cian** proyectan cáusticas y rebotes GI Lumen marcando el camino hacia el altar.
- **Paisaje Sonoro:** Aullido agudo de la ventisca, crujido profundo del hielo bajo las pisadas (`Content/Essential_Foosteps_SK` superficie `Snow/Ice`), canto armónico cristalino de los Kyber (sintetizado en MetaSounds + Quartz) y maquinaria perforadora resonando en la roca.

#### Guión de Cinemática Inicial (`LS_L06_Intro` — 85 seg)
- **Plano 1 (Lente 50mm, iluminación fría con aura azul):** Kaelen sostiene su empuñadura abierta; los fragmentos del cristal muerto chispean y se apagan. Vaho visible sale de sus labios mientras el viento agita su flequillo despeinado (`Groom Chaos Hair`).
- **Plano 2 (Lente 35mm):** La `Aegis-9` sobrevuela una gigantesca trinchera excavada por el Imperio en el glaciar. Al borde de un campamento abandonado aguarda un **Boreal** de cuernos escarchados.
- **Plano 3 (Transición continua):** Kaelen se ajusta el chaleco contra el frío, mira con resolución hacia el glaciar fracturado y camina hacia el Boreal mientras el control pasa sin cortes al jugador.

#### Recorrido de Gameplay, Montura, Parkour y Enemigos
1. **Sector 1 — Llanura Glacial (Montura `Boreal`):** 1.5 km rompiendo muros de hielo quebradizo con embestida frontal, escalando pendientes nevadas resbaladizas y saltando grietas heladas. Enemigos: `4x Arctic Snow-Scout Flanker` (`ENM_NEW_32`), `2x Viper-S Cryo Probe Droid` (`ENM_NEW_36`) y fauna glacial.
2. **Sector 2 — Trinchera de Perforación Imperial:** `3x Coruscant Shock Trooper` (variante ártica, `ENM_NEW_30`), `2x Imperial Shadow Sniper` (`ENM_NEW_29`), `2x Imperial Shield-Captain` (`ENM_NEW_33`) y `1x DT-Heavy Suppression Droid` (`ENM_NEW_13`).
3. **Sector 3 — Caverna de Resonancia Kyber (Desbloqueo y Tutorial `Force Slam`):** Escalada en muros de hielo azul, Wall-Run en puentes de cristal y toboganes helados. Pausa táctica contextual `[G / LB+RT]` enseñando **`Force Slam`** para quebrar suelo congelado y escudos pesados. Enemigos: `2x Purge Trooper Electro-Pike` (`ENM_NEW_04`), `2x Dark Side Acolyte — Shadow Blade` (`ENM_NEW_23`) y `2x BX-Viper Assassin Droid` (`ENM_NEW_11`).
4. **Sector 4 — Santuario del Cristal Madre (Jefe de Nivel):** **Wampa Alfa Blindada "Kryo-Fang"** (`ENM_NEW_20` variante boss con implantes imperiales).

#### Batalla de Jefe: Wampa Alfa Blindada "Kryo-Fang" (3 Fases)
- **Fase 1 (100%–66% HP):** Zarpazos brutales y lanzamiento de bloques de hielo (devolvibles con `Force Push` para arrancar su hombrera blindada).
- **Fase 2 (66%–33% HP):** Ruge provocando caída de estalactitas (`DL_Boss_Arena_State2`) y carga ciega imbloqueable; Kaelen usa **`Force Slam`** cuando salta para estrellarla contra el hielo y abrir ventana crítica.
- **Fase 3 (33%–0% HP):** Sobrecarga sus implantes criogénicos congelando el suelo; tras quebrar su postura definitiva, Kaelen la abate y reclama su nuevo Cristal Kyber.

#### Guión de Cinemática Final (`LS_L06_Outro` — 75 seg)
- **Plano 1 (Lente 50mm, luz blanca-dorada):** Kaelen ensambla el nuevo cristal en el altar; al encender el sable, una onda sonora pura retumba por toda la caverna.
- **Plano 2 (Lente 35mm):** Un proyector imperial cercano se activa solo: aparece la figura imponente y encapuchada de **Lord Malakor** en holograma rojo: *«El aprendiz de Orin Tahl… aferrándose a reliquias muertas. ¿Crees que el Archivo salvará a alguien? Solo prolongas el dolor.»*
- **Plano 3 (Lente 85mm):** Kaelen sostiene la mirada del holograma con coraje sereno (expresión pura de Cal Kestis): *«El Archivo no es el pasado, Malakor. Es una promesa. Y no vas a borrarla.»* El holograma se corta dejando las coordenadas residuales de **Dathomir**.

---

### ACTO 07 — DATHOMIR: EL CAÑÓN DE SANGRE
- **Mapa:** `/Game/Maps/L07_Dathomir_BloodCanyon` | **Bioma:** Cielo carmesí perpetuo, cañones de roca basáltica, pantanos de niebla verde esmeralda y ruinas tribales en acantilados.
- **Montura:** Biológica — **`Siltback`** (montura anfibia acorazada de pantano y cañón).
- **Loadout Inicial:** `Single`, `Double-Bladed`, `Dual-Wield` + desbloqueo de **`Crossguard`**, `190 HP`, `185 Fuerza`, `5 Stims`, `12 SP`.

#### Por qué llega Kaelen y qué avanza en la trama
Lord Malakor ha sellado una alianza con un enclave disidente de Acólitos Oscuros en Dathomir para corromper el sexto nodo del Archivo y convertirlo en una baliza inversa que delate los cuatro nodos finales. Kaelen cruza los pantanos venenosos, resiste la hostilidad sobrenatural del planeta y forja el módulo de potencia pesada de su sable, desbloqueando la postura **`Crossguard`** (guarda cruzada pesada, máximo daño a postura y ruptura de blindajes).

#### Ambiente, Clima, Iluminación Lumen y Sonido
- **Geografía y Clima:** Acantilados verticales de basalto negro y rojo, pantanos de agua oscura humeante, aldeas de huesos y piedra suspendidas sobre abismos y altares rúnicos. Humo volumétrico verde esmeralda de Magia de la Noche a ras de suelo y lluvia de ceniza fina.
- **Paleta e Iluminación Narrativa Lumen:** Cielo carmesí opresivo + niebla verde tóxica en emboscadas; **antorchas cálidas doradas y grietas de cielo abierto** guían las cornisas seguras y los Puntos de Meditación.
- **Paisaje Sonoro:** Susurros espectrales sutiles en el viento, burbujeo de ciénagas, tambores tribales lejanos integrados en la música adaptativa Quartz y el rugido grave, casi volcánico, de la hoja `Crossguard`.

#### Guión de Cinemática Inicial (`LS_L07_Intro` — 80 seg)
- **Plano 1 (Lente 35mm, contraluz carmesí):** La estrella roja de Dathomir tiñe las nubes mientras la niebla esmeralda envuelve el tren de aterrizaje de la `Aegis-9`.
- **Plano 2 (Lente 50mm):** Sera desde cabina: *«Este lugar me eriza la piel, Kaelen. Los sensores detectan ecos de energía que no son imperiales.»* Kaelen (sereno, mano sobre el sable): *«Lo siento. Quédate con los motores calientes, Sera.»*
- **Plano 3 (Transición continua):** Un **Siltback** acorazado emerge del fango; Kaelen calma su instinto con la Fuerza y la cámara se acomoda a su espalda en control activo.

#### Recorrido de Gameplay, Montura, Parkour y Enemigos
1. **Sector 1 — Pantano de los Susurros (Montura `Siltback`):** 1.3 km cruzando aguas ácidas profundas, trepando rampas de barro y rompiendo barricadas óseas. Enemigos: `4x Underworld Acid-Gorger` (`ENM_NEW_21`) y `3x Dark Side Acolyte — Shadow Blade` (`ENM_NEW_23`).
2. **Sector 2 — Aldea del Acantilado:** `3x Cyber-Marksman Bounty Hunter` (variante arquero tribal de plasma), `2x Obsidian Armored Behemoth` (`ENM_NEW_22`) y `2x Dark Side Acolyte — Force Weaver` (`ENM_NEW_24`).
3. **Sector 3 — Altar del Sacrificio (Desbloqueo y Tutorial `Crossguard`):** Parkour con `Force Pull` en ramas muertas y Wall-Run sobre runas de basalto. Pausa táctica contextual enseñando **`Crossguard`** para quebrar de dos golpes guardias pesadas. Enemigos: `2x Imperial Shield-Captain` (`ENM_NEW_33`), `2x Dark Side Acolyte — Force Weaver` (`ENM_NEW_24`) y `1x Heavy Mortar/Flak Trooper` (`ENM_NEW_34`).
4. **Sector 4 — Puente del Abismo Carmesí (Jefe de Nivel):** **Acólito Oscuro Vaelis** (jefe multi-fase invocador, rig `ENM_NEW_24` / `ENM_NEW_25`).

#### Batalla de Jefe: Acólito Oscuro Vaelis (3 Fases)
- **Fase 1 (100%–66% HP):** Pica oscura imbuida en fuego verde; sus guardias pesadas ceden ante los impactos devastadores de **`Crossguard`**.
- **Fase 2 (66%–33% HP):** Invoca `2x Shadow Blade` espectrales y se teletransporta en nubes esmeralda (`Force Slow` al reaparecer abre ventana de castigo).
- **Fase 3 (33%–0% HP):** Destruye ambos extremos del puente (`DL_Boss_Arena_State2`) y desata arcos de rayos oscuros (desviables con `Crossguard` cargado). Al derrotarlo, Kaelen purifica el sexto nodo.

#### Guión de Cinemática Final (`LS_L07_Outro` — 55 seg)
- **Plano 1 (Lente 50mm):** La luz cian del sexto nodo disipa la niebla verde alrededor del altar. `K4-L` proyecta una señal de robo interceptada: un sindicato de cazarrecompensas contratado por Malakor ha llevado el séptimo nodo al **Dique Seco Orbital 12 de Corellia**.
- **Plano 2 (Lente 50mm):** Sera sonríe por primera vez en toda la misión al oírlo por radio: *«¿El Dique 12 de Corellia? Trabajé cinco años soldando cascos allí. Esta vez jugamos en mi casa, Kaelen.»*

---

### ACTO 08 — CORELLIA: DIQUE SECO ORBITAL
- **Mapa:** `/Game/Maps/L08_Corellia_OrbitalDrydock` | **Bioma:** Astillero orbital de acero titánico en atmósfera superior, gravedad parcial y pistas exteriores de mantenimiento.
- **Montura:** Speeder Repulsor — **`Valkyrie-7`** sobre el casco exterior del astillero (1.8 km).
- **Loadout Inicial:** Las 4 posturas (`Single`, `Double-Bladed`, `Dual-Wield`, `Crossguard`), `205 HP`, `200 Fuerza`, `5 Stims`, `15 SP`. Desbloquea **`Force Dash` aéreo**.

#### Por qué llega Kaelen y qué avanza en la trama
Con ayuda de los códigos antiguos de Sera Vance, la `Aegis-9` se acopla en secreto bajo la quilla de un Destructor Estelar en ensamblaje. Kaelen cruza las pistas exteriores en su Speeder, domina el **`Force Dash` aéreo** en esclusas de gravedad parcial y desmantela al escuadrón asesino de **Krall-09**, recuperando el séptimo nodo y descubriendo que Malakor ha llevado los nodos 8 y 9 a las catacumbas Sith de **Moraband**.

#### Ambiente, Clima, Iluminación Lumen y Sonido
- **Geografía y Clima:** Vigas titánicas de acero suspendidas sobre el horizonte azul curvado de Corellia, brazos robóticos de soldadura arrojando cascadas de chispas, esclusas con campos de contención energéticos y cubiertas de crucero en ensamblaje.
- **Paleta e Iluminación Narrativa Lumen:** Luz espacial azul-plata fría con reflejos nítidos Lumen sobre acero pulido; **luces aeronáuticas cálidas ámbar** guían los corredores de salto y pistas del Speeder; sirenas rojas giratorias señalan cierres de seguridad.
- **Paisaje Sonoro:** Zumbido grave de campos de contención, amortiguación acústica en esclusas de baja presión, chispas de soldadores automáticos y silbido metálico de jetpacks en combate aéreo.

#### Guión de Cinemática Inicial (`LS_L08_Intro` — 85 seg)
- **Plano 1 (Lente 35mm, escala colosal):** La `Aegis-9` se desliza silenciosa bajo un Destructor Estelar a medio construir entre arcos de soldadura.
- **Plano 2 (Lente 50mm):** Sera golpea la consola: *«Cinco años de mi vida en estas vigas. Le pasé todos los conductos de mantenimiento a Kal.»* Kaelen: *«Gracias, Sera. No habríamos llegado tan lejos sin ti.»*
- **Plano 3 (Transición continua):** Se abre la esclusa; el aire de descompresión agita la ropa Chaos Cloth de Kaelen mientras salta hacia el `Valkyrie-7` recién desplegado.

#### Recorrido de Gameplay, Speeder, Parkour y Enemigos
1. **Sector 1 — Pista Exterior de Casco (Speeder `Valkyrie-7` 1.8 km):** Saltos magnéticos de 50 metros entre módulos flotantes esquivando brazos robóticos, `4x Imperial Jumptrooper` (`ENM_NEW_05`) y `3x Imperial Speeder Scout`.
2. **Sector 2 — Esclusas de Gravedad Parcial (Desbloqueo y Tutorial `Force Dash` aéreo):** Pausa táctica contextual `[Space + Shift / A + B]` para ejecutar impulso aéreo en mitad del salto y encadenar Wall-Runs sobre paneles solares reflectantes. Enemigos: `4x Coruscant Shock Trooper` (`ENM_NEW_30`), `2x BX-Commando Sniper Droid` (`ENM_NEW_35`) y `2x KX-9 Enforcer Security Droid` (`ENM_NEW_12`).
3. **Sector 3 — Puente de Ensamblaje del Crucero:** `2x Purge Commander Dual-Batons` (`ENM_NEW_08`), `2x Beskar-Plate Heavy Mercenary` (`ENM_NEW_16`), `1x Heavy Assault Gunner` (`ENM_NEW_07`) y encuentro de élite opcional contra **Inquisidor Vaelor** (`ENM_NEW_25`) o **Inquisidora Nyx** (`ENM_NEW_26`) como mini-jefe de pasarela.
4. **Sector 4 — Hangar de Carga Principal (Jefe de Nivel):** **Cazarrecompensas Krall-09 y su Escuadrón Asesino** (`ENM_NEW_15` / `ENM_NEW_16` boss multi-fase).

#### Batalla de Jefe: Krall-09 y Escuadrón Asesino (3 Fases)
- **Fase 1 (100%–66% HP):** Krall-09 ataca desde el aire con jetpack, lanzallamas (esquiva corta) y carabina pesada (desviable). **`Force Pull`** en pleno vuelo lo estrella contra el suelo.
- **Fase 2 (66%–33% HP):** Despliega `2x BX-Viper Assassin Droid` (`ENM_NEW_11`) y activa escudo deflector de muñeca (requiere `Crossguard` o `Force Slam`).
- **Fase 3 (33%–0% HP):** Sobrecarga su jetpack para embestidas supersónicas en picada (`DL_Boss_Arena_State2`); un Parry perfecto + `Force Dash` aéreo permite el finisher definitivo.

#### Guión de Cinemática Final (`LS_L08_Outro` — 60 seg)
- **Plano 1 (Lente 50mm):** Kaelen recupera el séptimo nodo y el transpondedor de Krall-09. Las coordenadas muestran un mundo prohibido en los mapas Jedi: **Moraband**.
- **Plano 2 (Lente 50mm):** Sera palidece al ver el nombre: *«Moraband… el cementerio Sith. Si bajas ahí, la Aegis-9 no podrá acercarse por las tormentas eléctricas.»* Kaelen mira el sable en su cinturón con determinación absoluta: *«Entonces bajaré solo con Kal. Malakor tiene los nodos ocho y nueve allí. Es la única forma de llegar a Tython.»*

---

### ACTO 09 — MORABAND: CATACUMBAS DE OBSIDIANA
- **Mapa:** `/Game/Maps/L09_Moraband_SithCatacombs` | **Bioma:** Desierto de arena negra volcánica, tormentas eléctricas secas y catacumbas monumentales de obsidiana y oro antiguo.
- **Montura:** Ninguna (Prueba Jedi pura: combate técnico, parkour de maestría y puzles de la Fuerza).
- **Loadout Inicial:** Todas las posturas y poderes, `225 HP`, `220 Fuerza`, `6 Stims`, `18 SP`. Desbloquea **Cambio de Postura Fluido en Medio de Combo**.

#### Por qué llega Kaelen y qué avanza en la trama
Penúltimo acto y prueba espiritual definitiva. Kaelen desciende solo a las catacumbas de Moraband para arrebatar los nodos 8 y 9 antes de que el ritual de borrado los reduzca a ceniza. Entre los ecos del Lado Oscuro descubre la verdad: **Lord Malakor** entrenó bajo el mismo linaje archivista que el Maestro Orin Tahl. Tras vencer al **Espectro de Darth Velor** en una prueba mental, Kaelen supera definitivamente la culpa de la Orden 66 y alcanza el dominio pleno de un Caballero Jedi.

#### Ambiente, Clima, Iluminación Lumen y Sonido
- **Geografía y Clima:** Estatuas Sith de 60 metros emergiendo de tormentas de ceniza negra, pasillos laberínticos de obsidiana reflectante, fosos de lava seca y cámaras de sarcófagos monumentales.
- **Paleta e Iluminación Narrativa Lumen:** Oscuridad densa con humo volumétrico; **el propio sable de Kaelen se convierte en la luz principal** iluminando dinámicamente relieves y columnas con Lumen GI. Estrechos rayos de luz pálida dorada desde fisuras del techo guían las salidas; braseros carmesí advierten trampas y combates.
- **Paisaje Sonoro:** Truenos secos retumbando en el valle, silencio opresivo en catacumbas roto solo por ecos de voces susurradas, el zumbido del sable rebotando en piedra pulida y cuerdas tensas minimalistas en MetaSounds.

#### Guión de Cinemática Inicial (`LS_L09_Intro` — 95 seg)
- **Plano 1 (Lente 85mm → zoom atrás lento):** Relámpagos púrpura-rojizos recortan las estatuas Sith gigantes con sombras VSM afiladas.
- **Plano 2 (Lente 50mm):** `K4-L` tiembla con estática en su lente; Kaelen coloca su mano suavemente sobre el droide (gesto cálido idéntico a Cal con BD-1): *«No es una falla, Kal. Es este lugar. Quédate conmigo.»*
- **Plano 3 (Transición continua):** Kaelen enciende su sable; la luz azul/índigo inunda el umbral de obsidiana y la cámara se sitúa detrás de su hombro sin cortes.

#### Recorrido de Gameplay, Parkour de Maestría y Enemigos
1. **Sala 1 — Atrio de las Estatuas:** `3x Moraband Sith Marauder` (`ENM_NEW_38`), `2x Purge Trooper Electro-Pike` (`ENM_NEW_04`) y `1x Imperial Shadow Sniper` (`ENM_NEW_29`).
2. **Sala 2 — Corredor de los Espejos de Obsidiana (Parkour de Maestría):** Cadena de 3 Wall-Runs alternos sobre fosos de lava seca + `Force Dash` aéreo + `Force Slow` sobre plataformas que colapsan + `Force Pull` en bloques colgantes. Enemigos: `2x BX-Viper Assassin Droid` (`ENM_NEW_11`), `2x Dark Side Acolyte — Force Weaver` (`ENM_NEW_24`) y `2x Viper-X Recon Probe Droid` (`ENM_NEW_10`).
3. **Sala 3 — Cámara del Juicio (Oleada Táctica + Tutorial Cambio de Postura en Combo):** `2x Imperial Shield-Captain` (`ENM_NEW_33`), `2x Imperial Rocket Trooper` (`ENM_NEW_09`), `1x DT-Heavy Suppression Droid` (`ENM_NEW_13`) y `2x Moraband Sith Marauder` (`ENM_NEW_38`).
4. **Sala 4 — Santuario del Sarcófago (Jefe de Nivel):** **Espectro de Darth Velor** (basado en `ENM_NEW_40` Grand Inquisitor Echo / Sith Specter).

#### Batalla de Jefe: Espectro de Darth Velor (3 Fases)
- **Fase 1 (100%–66% HP):** Esgrima clásica Makashi 1v1 pura; exige cadenas de Parries precisos y lectura de fintas.
- **Fase 2 (66%–33% HP):** Invoca dos ilusiones espectrales sincronizadas (`Dual-Wield` o `Double-Bladed` las disipa con un solo Parry perfecto) y ondas oscuras anulables con `Force Push`.
- **Fase 3 (33%–0% HP):** El suelo se fragmenta en islas flotantes suspendidas por la Fuerza (`DL_Boss_Arena_State2`); exige combinar `Force Dash`, `Force Pull` y cambio fluido de postura para purificar la cámara.

#### Guión de Cinemática Final (`LS_L09_Outro` — 65 seg)
- **Plano 1 (Lente 50mm):** Al disiparse el espectro, los nodos 8 y 9 flotan hacia las manos de Kaelen y se acoplan a la Llave-Holocrón. Una luz dorada proyecta el destino final: **Tython — La Ciudadela Kyber**.
- **Plano 2 (Lente 85mm):** Primer plano del rostro de Kaelen: ya no queda sombra de duda ni culpa en sus ojos celestes oscuros. Habla en voz baja pero inquebrantable: *«Maestro Tahl… ya entendí lo que querías enseñarme. La Orden no son los muros del Templo. Somos nosotros.»*

---

### ACTO 10 — TYTHON: LA CIUDADELA KYBER (ACTO FINAL)
- **Mapa:** `/Game/Maps/L10_Tython_KyberCitadel` | **Bioma:** Mundo natal de los Jedi; montañas escarpadas sobre mares de nubes, cascadas iluminadas por tormentas de la Fuerza y la Ciudadela Kyber flotando parcialmente sobre un precipicio.
- **Montura:** **Ambas (`Both`)** — `Korrak` en los senderos de montaña + `Valkyrie-7` en el asalto final por la calzada del puente colosal bajo bombardeo.
- **Loadout Inicial:** Todas las posturas y poderes al 100%, `250 HP`, `250 Fuerza`, `6 Stims`, `22 SP`.

#### Por qué llega Kaelen y qué avanza en la trama
El clímax absoluto de *Star Wars: Ash of the Archive*. Lord Malakor ha desplegado una flota de asalto imperial sobre Tython para destruir el décimo y último nodo —el Núcleo Central del Archivo— antes de que Kaelen pueda activarlo. Mientras Sera Vance distrae a los cazas TIE con la `Aegis-9`, Kaelen ejecuta un asalto total combinando montura biológica, Speeder bajo bombardeo orbital, parkour maestro entre ruinas flotantes y el duelo definitivo de 3 fases contra **Lord Malakor**.

#### Ambiente, Clima, Iluminación Lumen y Sonido
- **Geografía y Clima:** Picos montañosos coronados por templos antiguos, cascadas cayendo hacia mares de nubes, un puente colosal de piedra y acero de 1.6 km destruyéndose en tiempo real (Chaos Destruction) y la Cúpula del Archivo Kyber con un cristal madre colosal en su centro. Tormenta épica de la Fuerza con relámpagos dorados y azules.
- **Paleta e Iluminación Narrativa Lumen:** Máximo escaparate de UE 5.9: haces de sol dorado atravesando nubes de tormenta + el **Núcleo Kyber irradiando luz global azul-blanca (Lumen GI)** que choca visualmente contra el resplandor carmesí agrietado del sable de guarda cruzada de Lord Malakor.
- **Paisaje Sonoro:** Orquestación climática completa sincronizada en **Quartz** con coros épicos que mutan dinámicamente con cada fase del jefe, bombardeos orbitales distantes, truenos y el choque vibrante de sables con *Hitstop* audiovisual.

#### Guión de Cinemática Inicial (`LS_L10_Intro` — 100 seg)
- **Plano 1 (Lente 35mm, épico):** La `Aegis-9` atraviesa nubes electrificadas sobre las montañas de Tython mientras dos cruceros imperiales abren fuego sobre la Ciudadela Kyber.
- **Plano 2 (Lente 50mm):** Sera esquiva fuego antiaéreo con una sonrisa valiente: *«Te dejo en la cresta baja, Kaelen. Mantendré a sus cazas ocupados todo lo que pueda. ¡Acaba con esto!»*
- **Plano 3 (Lente 85mm → transición continua al hombro):** Kaelen mira la Ciudadela lejana, comprueba su sable completo y salta de la rampa junto a `K4-L` hacia la cresta donde aguarda un `Korrak` salvaje de Tython.

#### Recorrido de Gameplay, Monturas Dobles, Parkour y Enemigos
1. **Sector 1 — Sendero de las Cascadas (Montura Biológica `Korrak`):** Escalada y saltos sobre precipicios entre cascadas. Enemigos: `4x Coruscant Shock Trooper` (`ENM_NEW_30`), `2x Imperial Jumptrooper` (`ENM_NEW_05`), `2x Felucian Stalker Hound` (variante Tython) y `1x Obsidian Armored Behemoth` (`ENM_NEW_22`).
2. **Sector 2 — Calzada del Puente Colosal (Speeder `Valkyrie-7` bajo Bombardeo):** 1.6 km a máxima velocidad atravesando fuego orbital, `4x Imperial Speeder Scout`, barricadas destructibles y tramos del puente colapsando en tiempo real con Chaos Destruction.
3. **Sector 3 — Gran Escalera de la Ciudadela (Prueba Final de Combate):** Escuadra imperial de élite: `2x Imperial Shield-Captain` (`ENM_NEW_33`), `2x Purge Commander Dual-Batons` (`ENM_NEW_08`), `2x BX-Viper Assassin Droid` (`ENM_NEW_11`), `1x DT-Heavy Suppression Droid` (`ENM_NEW_13`), `2x Dark Side Acolyte — Force Weaver` (`ENM_NEW_24`) y `2x Imperial Shadow Sniper` (`ENM_NEW_29`).
4. **Ascenso Final (Parkour Maestro):** Wall-Runs sobre columnas rotas suspendidas por la tormenta, `Force Dash`, `Force Slow` en escombros cayendo y tirolesa atravesando un vitral hacia la cúpula.
5. **Sector 4 — Cúpula del Archivo Kyber (Jefe Final):** **Lord Malakor, El Inquisidor Archivista** (`ENM_NEW_27`).

#### Batalla de Jefe Final: Lord Malakor — El Inquisidor Archivista (3 Fases Cinematográficas)
- **Fase 1 (100%–66% HP — "El Bibliotecario Caído"):** Esgrima implacable con sable de guarda cruzada rojo agrietado. Golpes pesados que dejan decals incandescentes en el suelo, empujes de Fuerza y contra-parries si el jugador repite ataques ligeros sin variar posturas.
- **Fase 2 (66%–33% HP — "Tormenta del Archivo"):** Malakor fractura la cúpula (`DL_Boss_Arena_State2`), haciendo levitar pilares y fragmentos del archivo para arrojarlos contra Kaelen (devolvibles con `Force Push` o congelables con `Force Slow` para usarlos de plataforma). Combina estocadas rápidas con ondas rojas imbloqueables.
- **Fase 3 (33%–0% HP — "Ceniza o Renacimiento"):** Combate feroz en el anillo central alrededor del Núcleo Kyber expuesto. Incluye un **Choque de Sables (*Saber Clash*) interactivo** con diálogo directo (*Malakor: «¡Solo guardas cenizas, niño!»* / *Kaelen: «¡No son cenizas… son semillas!»*), seguido de combos de 5 golpes de máxima exigencia de Parry, esquiva corta y cambio de postura. Al vaciar su barra final, Kaelen ejecuta el finisher definitivo, desarma a Malakor y sella el Núcleo.

#### Guión de Cinemática Final (`LS_L10_Outro` — 120 seg, Tiempo Real)
- **Plano 1 (Lente 50mm):** Kaelen inserta los nueve nodos en el Núcleo Central de Tython. Un pulso de luz azul-dorada recorre toda la cúpula, descargando el Archivo Kyber completo de forma segura en la memoria encriptada de `K4-L` mientras los sistemas de la Ciudadela se sellan para siempre fuera del alcance imperial.
- **Plano 2 (Lente 35mm):** La `Aegis-9` desciende entre las nubes doradas al despejarse la tormenta. Sera abre la rampa; Kaelen aborda cargando a `K4-L` en su hombro.
- **Plano 3 (Lente 50mm, puente de la `Aegis-9`):** Ya en el espacio, `K4-L` proyecta una galaxia llena de pequeños puntos de luz azul: los futuros sensibles a la Fuerza, a salvo. Sera: *«¿Y ahora a dónde vamos, Caballero Jedi?»* Kaelen mira las estrellas con la calma, valentía y esperanza de un nuevo comienzo: *«A donde nos necesiten.»* La nave salta al hiperespacio en tiempo real.

---

# SECCIÓN 3 — INVENTARIO COMPLETO DE ESTA PC: POR QUÉ EXISTE CADA RECURSO Y CÓMO USARLO

Antes de descargar o generar nada nuevo, el siguiente agente debe explotar al 100% los recursos **ya verificados en el disco duro de esta máquina**:

| Recurso / Ruta Exacta en Disco | Qué Contiene | Por Qué Existe y Cómo Usarlo en UE 5.9 |
|---|---|---|
| **`C:\Program Files\Epic Games\UE_5.9`** + **Visual Studio Community 2026 (`MSVC 14.52`)** | Motor Unreal Engine 5.9 completo + toolchain C++ nativo. | Ya ha compilado limpiamente `StarWarsUE59Editor` (`Binaries/Win64/UnrealEditor-StarWarsUE59.dll`) con **0 errores**. Abrir siempre `c:\Proyectos\El juego definitivo\StarWarsUE59.uproject` directamente con UE 5.9. |
| **`C:\Proyectos\El juego definitivo\`** *(y junction en `C:\Users\lucma\Documents\Unreal Projects\StarWarsUE59`)* | Proyecto maestro UE 5.9: **36 archivos C++** (`Source/StarWarsUE59/`), `Config/DefaultEngine.ini` (Lumen/Nanite/VSM/MetaSounds preconfigurados), `Data/Levels_1_To_10.json` (10 capítulos desbloqueados), `Data/Enemies_Catalog.json` (**45 enemigos**), `Data/SkillTree_Data.json`, `Docs/01..09`, y `Tools/import_existing_assets.py`. | Es la fuente única de verdad. El junction en `Documents\Unreal Projects\StarWarsUE59` permite que Epic Games Launcher y Fab inyecten packs directamente en `Content/` del proyecto real sin duplicar gigabytes. |
| **`C:\Proyectos\Jedi\public\models\`** | **56 assets 3D heredados de calidad aprovechable:** **5 enemigos existentes** (`stormtrooper.dae`, `scout_trooper.glb`, `purge_trooper.glb`, `Soldier.glb`, `inquisitor_boss.glb`), **4 empuñaduras de sable** (`lightsaber1.glb`, `lightsaber2.glb`, `lightsaber3.glb`, `saber_hjun.glb`), **2 naves** y **34 módulos arquitectónicos sci-fi**. | Existen para ahorrar cientos de créditos de Tripo AI (**coste = 0 créditos**). Ejecutar `Tools/import_existing_assets.py` desde el editor de Python de UE 5.9 para importarlos automáticamente a `/Game/ImportedAssets/` con escala, colisiones y slots de material listos. |
| **`C:\Proyectos\Animaciones AAA\`** | **6 clips largos de gameplay** (`clips/01..06*.mp4` con parkour, tirolesa, wall-run, combate), **10 acciones con trío completo** (`acciones/*.mp4` + `mocap_json/*.json` + `proyectos_animaciones/*.blend`: force push, sprint, combo sable, ataque pesado, parry, doble salto, trote/corrida con y sin sable) y **8 proyectos Tripo `.blend`** (`proyectos_animaciones_tripo/01..08*.blend`). | **NO descartar:** exportar las 10 acciones `.blend` a FBX 60 FPS, limpiar peso/física en Cascadeur si es necesario, e importar a `/Game/Characters/Jedi/Animations/` retargeteando a MetaHuman/Manny mediante `IK_MetaHuman_Jedi` y `RTG_BlenderHero_To_MetaHuman`. Los 8 `.blend` de `proyectos_animaciones_tripo` sirven como librería secundaria para enemigos modulares. **Prohibido** usar las mallas del viejo `hero_v2` para render final. |
| **`C:\Proyectos\Audio_SFX\Sonniss_GDC2026\`** + **`Content\Essential_Foosteps_SK\`** | Banco profesional masivo de SFX CC0/royalty-free (Sonniss GDC 2026: impactos metálicos, viento, lluvia, fuego, motores, UI, ambientes) + pack nativo de pasos por superficie (`Essential_Foosteps_SK`). | Existen para cubrir el **100% de SFX, pasos y ambientes a coste 0 de ElevenLabs**. Mapear `Essential_Foosteps_SK` a `Physical Surfaces` (`Dirt`, `Metal`, `Snow`, `Ice`, `Water`, `Stone`, `Sand`, `Wood`) en `AnimNotify_Footstep` y conectar los SFX de Sonniss a `MetaSounds`. Reservar **ElevenLabs exclusivamente para diálogos principales**. |
| **`C:\Proyectos\El juego definitivo\ExternalAssets\PolyHaven_4K\`** | Texturas PBR 4K CC0 reales de **Cuero (`Leather`)**, **Tela (`Fabric`)**, **Metal desgastado (`Metal`)** y **Barro (`Mud`)**. | Utilizar como mapas base y `Detail Normal Maps` 4K/2K en el shader `M_Jedi_Outfit_Master` (chaleco, correa diagonal, pantalones cargo, hebillas y máscara de barro en botas) y en los `Material Instances` de enemigos modulares. |
| **MCPs Disponibles (`tripo-studio`, `elevenlabs`, `blender`, `image-generator`)** | `tripo-studio` (tope **≤ 2,945 cr**), `elevenlabs` (solo voces principales en español), `blender` (limpieza de mallas/FBX/UVs/retopo antes de importar a UE), `image-generator` (arte conceptual, iconos HUD, decals, emblemas). | Usar cada MCP estrictamente en su especialidad: `tripo-studio` solo para las 40 piezas hero/modulares del plan `Docs/04_Tripo_2900_Credit_Budget_Plan.md`; `blender` para verificar topología/pivotes/exportar `.blend` de `Animaciones AAA`; `elevenlabs` solo para las voces del elenco principal; `image-generator` para iconos UI y decals. |

---

# SECCIÓN 4 — CATÁLOGO DE TODOS LOS PACKS DE FAB / EPIC EQUIPADOS Y CÓMO USAR CADA UNO

Todos los packs siguientes están instalados o en cola de inyección directa sobre `StarWarsUE59/Content/`. Su propósito es ofrecer calidad AAA fotorrealista inmediata en los 10 planetas y en los 45 enemigos **gastando 0 créditos de Tripo en entornos, vegetación, rocas, VFX o cuerpos humanos**:

| Pack Fab / Epic | Categoría | Uso Exacto y Planetas / Sistemas Asignados | Reglas Críticas / Qué Ignorar |
|---|---|---|---|
| **`GameAnimationSample (GASP)`** | Animación & Rigs | Base del sistema **Motion Matching** (`UCharacterTrajectoryComponent`, `Pose Search Databases`, `Chooser Tables`) para Kaelen y esqueletos base **`SKM_Manny` / `SKM_Quinn`** para ensamblar los **40 enemigos humanos modulares** con sockets (`head_helmet`, `clavicle_l/r_pauldron`, `spine_03_backpack`, `hand_r_weapon`, `hand_l_offhand`). | Retargetear locomotion a `BP_JediProtagonist_MetaHuman` vía `RTG_Manny_To_MetaHuman`. Mantener `EnableRootMotion = true` en combate. |
| **`Lyra Starter Game`** | UI, Cámara & Armas | Plantillas **CommonUI** (detección automática KBM/Gamepad para `UMainMenuWidget`, `UChapterSelectorWidget`, `UDiegeticTutorialWidget`), lógica de cámara suave con spring-arm/colisión y sistema de **blásteres/proyectiles** para Stormtroopers, Snipers y Cazarrecompensas. | Extraer únicamente módulos UI, cámara y proyectiles; no importar mapas de prueba de Lyra. |
| **`Paragon: Kwang / Countess / Gideon / Grux / Rampage / Minions`** | Combate, Fuerza & Criaturas | **Kwang:** animaciones de esgrima pesada (`Single` / `Crossguard`), ataques cargados y rayos/energía. **Countess:** combos ultra-rápidos de doble hoja (`Dual-Wield`) y esquivas ágiles (también para Inquisidora Nyx y La Décima Hermana). **Gideon:** poses de canalización de la Fuerza (`Force Push/Pull/Slow/Slam`), portales/distorsiones y VFX oscuros para Acólitos/Malakor. **Grux & Rampage:** animaciones y rigs de bestias pesadas/apex (Maw-Spore, Kryo-Fang, Behemoth). **Minions:** esqueletos/animaciones auxiliares de droides y enjambres. | Retargetear animaciones a `IK_MetaHuman_Jedi` / `IK_UE5_Manny` y limpiar curvas Root Motion en ataques comprometidos. |
| **`DeadBodies_Poses_nikoff`** | Narrativa Ambiental | Poses realistas de cuerpos caídos (clones, exploradores, mercenarios) para **Ecos de la Fuerza (*Force Echoes*)** y storytelling ambiental en Bracca (L01), Bogano (L02), Lothal (L04), Corellia (L08) y Moraband (L09). | Aplicar armaduras/materiales del juego; colocar en `DL_Geo_Base` con Trigger Volume de Eco de la Fuerza. |
| **`DynamicFalling`** | Supervivencia & Parkour | Animaciones de caída realista, rodadas de absorción de impacto (*Landing Roll*), tropiezos en bordes y recuperación tras ser derribado por jefes o explosiones. | Conectar al estado aéreo/aterrizaje de `CHT_Jedi_Locomotion` y a las caídas de montura. |
| **`60 Finger Poses`** | Detalle de Manos | Poses aditivas de dedos para agarre exacto de empuñadura (`Single`, `Double-Bladed`, `Dual-Wield`, `Crossguard`), gestos abiertos/tensos de mano en `Force Push / Pull / Slow / Slam`, agarre de riendas (`Mount_LeftRein/RightRein`) y escalada en salientes. | Mezclar como capa aditiva solo en huesos de mano (`hand_l`, `hand_r` y falanges) dentro de `ABP_JediProtagonist`. |
| **`Free Animation Library (125+)`** | Combate & Traversal | Clips complementarios de lanza/bastón para **Purge Troopers (`Electro-Pike`)**, balanceo en gancho/liana (*Grapple Swing*), volteretas tácticas y finishers cuerpo a cuerpo. | Retargetear a Manny y MetaHuman; activar `EnableRootMotion` en ataques y finishers. |
| **`Perfect Fire VFX`** + **`Niagara Examples Pack`** + **`Good Sky`** | VFX & Atmósfera | **`Perfect Fire VFX`:** fuego de sopletes en Bracca (L01), hornos de plasma en Lothal (L04), antorchas en Dathomir (L07) y llamas de bombardeo en Tython (L10). **`Niagara Examples Pack`:** base GPU para chispas de sable, estelas de polvo de Speeder, esporas de Felucia (L03), lluvia ácida y ventiscas de Ilum (L06). **`Good Sky`:** cielos dinámicos, tormentas eléctricas (Moraband L09 / Tython L10), soles gemelos (Tatooine L05) y ciclo atmosférico. | Integrar siempre con `Sky Atmosphere` y `Volumetric Fog` para que Lumen GI herede el color real del cielo. |
| **`MW Landscape Auto Material`** | Terrenos (10 Planetas) | Pintado automático de terreno por pendiente y altura (roca en acantilados, hierba/arena/nieve en planos) con `Nanite Tessellation` para los 10 planetas. | Sustituir sus capas de textura con las superficies Megascans de `Content/Fab/Megascans/Surfaces/` según el bioma de cada mapa. |
| **`Dark Ruins`** | Arquitectura Antigua | Ruinas monumentales de piedra erosionada, arcos, columnas y cámaras subterráneas para **Bogano (L02)**, **Dathomir (L07)**, **Moraband (L09)** y la **Ciudadela Kyber de Tython (L10)**. | Combinar con cristales Kyber emisivos y luces cálidas Lumen para marcar rutas de parkour. |
| **`Medieval Village Megascans Sample`** | Naturaleza & Roca | Bosque denso, rocas musgosas, senderos naturales, vegetación y muros de piedra rústica para **Bogano (L02)**, **Felucia (L03)** y laderas bajas de **Tython (L10)**. | **REGLA ESTRICTA:** Usar **ÚNICAMENTE** bosque, árboles, rocas, tierra, senderos y piedra natural. **IGNORAR Y NO USAR JAMÁS** casas medievales, tejados, muebles ni props de época. |
| **`Electric Dreams Env`** | Selva & Cañón Nanite | Selva hiperdensa Nanite, acantilados orgánicos, raíces monumentales y musgos fotorrealistas para **Felucia (L03)**, **Bogano (L02)** y zonas selváticas de **Dathomir (L07)**. | Re-tintar materiales con `Material Instances` bioluminiscentes para Felucia y tonos carmesí/ceniza para Dathomir. |
| **`Rural Australia`** | Desierto & Cañones | Rocas de arenisca roja, cañones áridos, tierra seca, matorrales desérticos y arena para **Tatooine (L05)** y estepas secas de **Lothal (L04)**. | **REGLA ESTRICTA:** Usar **ÚNICAMENTE** rocas, cañones rojos, tierra y arena. **IGNORAR Y NO USAR JAMÁS** carreteras asfaltadas, postes eléctricos, vallas modernas ni señales de tráfico. |
| **`Frostscape`** | Glaciar & Nieve | Glaciares masivos, grietas heladas, picos nevados y estalactitas de hielo para **Ilum (L06)** y cumbres altas de **Tython (L10)**. | Activar refracción/SSS en bloques de hielo y combinar con caústicas de cristales Kyber. |
| **`Scifi Hallway`** + **`Sci FI Hallway Asset Pack`** | Interiores Imperiales | Corredores metálicos modulares, compuertas, pasarelas industriales y hangares para **Bracca (L01)**, **Fundición de Lothal (L04)**, **Dique Seco Orbital de Corellia (L08)** e interiores de la **`Aegis-9`**. | Combinar con los 34 módulos sci-fi importados desde `C:\Proyectos\Jedi\public\models\` para máxima variedad sin gasto de créditos. |
| **`Content\Fab\Megascans\Surfaces\`** | Materiales 4K/8K | Superficies PBR listas: **`Fresh Snow`** (Ilum L06), **`Ice Wall`** (Ilum L06), **`Icelandic Rock Cliff`** (Bogano L02 / Tython L10 / Moraband L09), **`Volcanic Stone Wall`** (Dathomir L07 / Moraband L09), **`Rusty Metal Sheet`** (Bracca L01 / Lothal L04 / Corellia L08), **`Dirt Ground`** (Bogano / Lothal / Tatooine). | Conectar a `MW Landscape Auto Material` y asignar `Physical Material` correspondiente (`PM_Snow`, `PM_Ice`, `PM_Stone`, `PM_Metal`, `PM_Dirt`) para disparar los pasos exactos de `Essential_Foosteps_SK`. |

---

# SECCIÓN 5 — GUÍA PRECISA Y LARGA PARA CREAR Y TEXTURIZAR EL METAHUMAN PROTAGONISTA (**KAELEN VARR**)

> **Referencia Visual Obligatoria:**  
> La fotografía maestra de referencia del protagonista está guardada en disco en:  
> **`C:\Proyectos\El juego definitivo\Docs\Reference\Protagonist_Reference.jpg`**  
> *(Además, el usuario adjuntará esta misma imagen al iniciar la sesión con el siguiente agente).*  
> **Nota Canónica Importante:** En la línea 235 del borrador inicial de `Docs/05_MetaHuman_4K8K_Lookdev_And_Animation_Pipeline.md` quedó un residuo antiguo ("expresión nerviosa/tímida") que queda **OFICIALMENTE REEMPLAZADO** por la especificación canónica aprobada de la Sección 1.2 de ese mismo documento y esta Sección 5: **comportamiento y expresiones exactas de Cal Kestis en *Star Wars Jedi: Fallen Order*** (valiente, decidido, sereno en la soledad, empático con su droide `K4-L` y ágil en combate).

---

## 5.1 Identidad Facial, Proporciones y Cabello (Fiel a `Protagonist_Reference.jpg`)

Abre **MetaHuman Creator nativo dentro de Unreal Engine 5.9** y crea el asset maestro `/Game/Characters/Hero_KaelenVarr/BP_JediProtagonist_MetaHuman` siguiendo exactamente estas especificaciones:

1. **Estructura Craneal y Edad:**
   - Joven adulto humano de **21 años**, complexión atlética media-esbelta (`Height = 181 cm`), tono de piel caucásico natural con ligera fatiga de superviviente (sin envejecer el rostro).
   - Proporciones faciales exactas de `Protagonist_Reference.jpg`: pómulos definidos pero juveniles, nariz recta de puente medio, labios naturales de grosor equilibrado, mandíbula firme y limpia.
2. **Cabello (`Groom_Jedi_Hair` — Groom Strands Reales en Alembic `.abc`):**
   - Estilo **corto, ondulado y despeinado**, en tono **castaño arenoso / cobrizo (`sandy/auburn-brown`)**, con **flequillo ligeramente revuelto cayendo de forma natural sobre la frente**, replicando exactamente el volumen y silueta de `Protagonist_Reference.jpg`.
   - Presupuesto Groom: `~48,000` hebras reales en `LOD0` (cinemáticas Sequencer), `18,000` hebras en `LOD1` (gameplay 60 FPS), Hair Cards de transición suave en `LOD2`.
   - Shader **Marschner Hair**: doble lóbulo especular (`R + TRT`), brillo anisotrópico tangencial, variación natural de melanina por hebra (`RandomMelanin = 0.08`), simulación física **Chaos Hair** con rigidez de raíz `0.85` para que el flequillo y las puntas reaccionen al viento de Bogano, ventiscas de Ilum, saltos y `Force Push`.
   - Cejas y pestañas con Groom dedicado en tono castaño arenoso/oscuro acorde al cabello.

---

## 5.2 Las 3 Modificaciones Explícitas Obligatorias sobre la Foto de Referencia

El modelo final **DEBE** aplicar de forma estricta estas 3 modificaciones respecto a `Protagonist_Reference.jpg`:

### Modificación Explícita 1 — SIN BARBA / TOTALMENTE AFEITADO
- **Eliminar el 100% de la barba y de la barba incipiente (*stubble*)** visibles en la fotografía de referencia.
- En MetaHuman Creator: desactivar por completo cualquier `Beard`, `Mustache` o `Stubble Groom` y poner a `0.0` cualquier máscara de folículos faciales en la textura base del rostro (`T_Jedi_Face_BaseColor`).
- La mandíbula, barbilla y labio superior deben mostrar **piel juvenil limpia, firme y completamente afeitada**, con poros anatómicos reales (Canal B de `T_Jedi_Face_ZoneMask`, `Roughness = 0.47`), sin sombra azulada de vello.

### Modificación Explícita 2 — OJOS CELESTES OSCURO (`M_Jedi_Eye_Refractive`)
- Sustituir el color de ojos de la referencia por **ojos celestes oscuro (azul cielo profundo / cerúleo oscuro)** con anillo límbico oscuro bien marcado que refuerce una mirada resuelta, intensa y empática.
- Configuración obligatoria del shader ocular:
  - **Córnea húmeda fotorrealista:** `IOR = 1.376`, `Roughness = 0.02`, recibiendo reflejos nítidos de **Lumen Reflections** (el brillo del sable láser debe reflejarse limpiamente sobre la córnea en planos cortos).
  - **Estroma radial fibroso con Parallax Occlusion Mapping (POM):** Textura 2K de fibras radiales en azul cerúleo oscuro con profundidad de cámara anterior y cáusticas internas reactivas a la luz direccional.
  - **Tear Line y Eye Occlusion:** Malla `M_Eye_TearLine` de menisco lagrimal húmedo en el borde inferior del párpado + malla `M_Eye_Occlusion` de sombra ambiental suave bajo el párpado superior.
  - **Esclerótica natural:** Tono marfil cálido (nunca blanco puro `#FFFFFF`) con micro-capilares sutiles en los cantos oculares.

### Modificación Explícita 3 — COMPORTAMIENTO Y EXPRESIONES EXACTAS DE CAL KESTIS EN *STAR WARS JEDI: FALLEN ORDER*
- Kaelen Varr no es un personaje pasivo ni tímido; encarna exactamente el espíritu de **Cal Kestis en *Jedi: Fallen Order***: un Padawan superviviente valiente, determinado, acostumbrado a la soledad tras la Orden 66, que carga con el peso silencioso de su pasado pero enfrenta cada peligro con coraje sereno y muestra calidez sincera hacia su droide compañero `K4-L`.
- **Sesgo FACS Base (`Face_ControlBoard_CtrlRig` — RigLogic >800 joints, >200 controles FACS):**
  - **Idle / Exploración:** Cejas firmes y levemente enfocadas (`CTRL_expressions_browDownL/R = 0.14–0.22`), mirada directa y alerta (seguimiento `Head/Eye LookAt` hacia puntos de interés o amenazas), mandíbula serena y decidida (`mouthPressD = 0.08`, `jawClench = 0.10`).
  - **Momentos de Soledad / Ecos de la Fuerza:** Transición sutil a introspección contenida (ligera relajación de párpados y elevación interna de cejas `browInnerUp = 0.18`) al examinar ruinas Jedi o recuerdos de la Orden 66.
  - **Interacción con `K4-L` y Sera Vance:** Calidez genuina y sonrisa contenida (`mouthSmileL/R = 0.22–0.35`, arruga suave `eyeSquintL/R = 0.15`), idéntica a la complicidad de Cal con BD-1.
  - **Curvas de Intensidad en Combate y Parkour:** Conducidas en tiempo real desde `UJediAnimInstance` y `Wrinkle Maps A/B/C`: compresión de entrecejo (`browDownL/R → 0.65`), tensión mandibular (`jawClench → 0.55`) y enrojecimiento subsuperficial sutil (`Bloodflow Tint`) durante Parries, golpes pesados, `Force Push/Pull/Slam` y aterrizajes duros.
  - **Lenguaje Corporal:** Postura erguida, atlética y equilibrada; mano derecha cercana a la funda del sable en el muslo izquierdo al detectar enemigos; transiciones ágiles al encender, girar y enfundar el sable.

---

## 5.3 Lookdev 4K/8K de Piel, Manos, RigLogic, ML Deformer y Chaos Panel Cloth

1. **Presupuesto de Texturas Virtual Texturing (`SVT`, `BC7` sRGB / `BC5` Linear):**
   - **Rostro (`T_Jedi_Face_BaseColor` / `Normal`):** **8K (8192×8192)** con poros multicapa por zona (`T_Jedi_Face_ZoneMask`: R=Frente `Roughness 0.44`, G=Nariz/Zona T dual-lobe `Roughness 0.22`, B=Mejillas/Mandíbula **afeitado limpio** `Roughness 0.47`, A=Labios/Párpados `Roughness 0.28–0.36`).
   - **Animated Wrinkle Maps (`Wrinkle_A/B/C`):** **4K × 3** mezclados por curvas FACS afectando Normal, Cavity AO y Bloodflow.
   - **Subsurface Scattering (`SP_JediProtagonist_Skin`):** `MeanFreePathColor = (0.88, 0.24, 0.14)`, `MeanFreePathDistance = 1.15 cm`, calibrado en `L_Lookdev_Calibration` tanto bajo sol directo de Tatooine (`100,000 lux`) como con la hoja del sable encendida a `25 cm` del rostro en cuevas oscuras (sin aspecto ceroso ni plástico).
   - **Manos y Antebrazos (`T_Jedi_HandsForearms_*` — 4K):** Al ir remangado, los antebrazos y manos son visibles constantemente. Incluir mapa dinámico de **venas dorsales y tendones extensores** modulado por `GripTension` (`0.0` relajado → `1.0` empuñando sable/escalando), micro-vello fino, nudillos tensos, uñas diferenciadas (`Roughness 0.22`) y callosidades reales en palma/pulgar por fricción con la empuñadura.
2. **Modeling Mode (UE 5.9):**
   - Ajustar el cuerpo paramétrico **MetaHuman Body** y la ropa con `Displace`, `Sculpt`, `PolyGroup Edit` y `TransferSkinWeights` para garantizar **cero penetración y cero huecos** en cuello, hombros, mangas remangadas, muñequera, cinturón y botas.
3. **ML Deformer (`MLDeformerFramework` + `NeuralMorphModel`):**
   - Entrenar sobre 2,500 poses de esgrima, parkour y escalada cubriendo deltoides, pectorales, trapecios, bíceps/tríceps, flexores del antebrazo y torsión anatómica de clavícula y muñeca (eliminando el *candy-wrapper twist* en giros de 180°). Presupuesto estricto: **`< 0.35 ms` GPU** en LOD0/LOD1 (desactivado en LOD2+).
4. **Chaos Panel Cloth (`CA_Jedi_VestAndStraps` vía Dataflow):**
   - Simular físicamente faldones inferiores de la camiseta interior, extremos libres de la correa diagonal, cintas del cinturón y cualquier poncho/capa desbloqueable.
   - `PhysicsAsset` dedicado con cápsulas suaves en torso/pelvis/muslos, `MaxDistance = 0 cm` en costuras/hombros y `12–45 cm` en bordes libres, `VelocityScale = 0.65`, y acoplamiento dinámico a `Force Push/Pull` y velocidad del Speeder vía `ChaosClothComponent->SetWindVelocity()`.

---

## 5.4 Reconstrucción Pieza por Pieza del Atuendo 4K PBR (`M_Jedi_Outfit_Master`)

Reconstruir **exactamente** cada prenda de `C:\Proyectos\El juego definitivo\Docs\Reference\Protagonist_Reference.jpg` usando UDIMs **4K (`BC7`/`BC5`)** + `Detail Normal Maps` 2K derivados de `ExternalAssets/PolyHaven_4K/` (Leather, Fabric, Metal, Mud):

1. **Chaleco Asimétrico de Cuero Envejecido (Verde Oliva Oscuro / Carbón):**
   - Cremallera frontal **asimétrica** metálica envejecida con micro-dientes visibles y desgaste de roce en la solapa.
   - **Paneles acanalados / acolchados (*ribbed panels*)** en hombros y laterales inferiores de cadera con relieve profundo, costuras reforzadas y *edge wear* (`Roughness 0.38` en aristas pulidas, `0.72` en pliegues polvorientos).
2. **Correa Diagonal de Pecho (Cuero Marrón Oscuro):**
   - Cruza desde el **hombro derecho hacia el costado izquierdo del torso**, con hebillas metálicas desgastadas, costuras gruesas y tensión realista sobre el chaleco.
3. **Camiseta / Túnica Interior de Manga Larga Remangada (Verde Oliva-Gris):**
   - Algodón/lino rústico (`DetailTile = 28.0`, `FuzzAmount = 0.35`, `Roughness 0.78–0.92`).
   - **Mangas remangadas hasta medio antebrazo**, dejando expuestos los antebrazos fibrosos con venas, tendones y micro-vello.
4. **Brazal / Muñequera de Cuero Oscuro (Antebrazo Derecho):**
   - Protector grueso de cuero oscuro ceñido al antebrazo derecho con correas, remaches metálicos y arañazos de combate.
5. **Cinturón Utilitario con Tachuelas (Cuero Marrón Oscuro):**
   - **Hebilla central rectangular metálica grande y desgastada** (`Metalness 0.90` en bordes, `0.0` en óxido/suciedad; `Roughness 0.32–0.68`).
   - Tachuelas metálicas a lo largo de la banda y **cartucheras/bolsillos (*pouches*)** de cuero moldeado con remaches.
6. **Funda / Correa de Muslo Izquierdo (`Saber_HolsterLeftThigh`):**
   - Correa de cuero ajustada al muslo izquierdo con enganche metálico donde descansa la empuñadura del sable cuando está apagado (animación de desenfunde rápido conectada al socket).
7. **Pantalones Cargo (Azul Marino-Carbón Descolorido):**
   - Tejido grueso (*twill*) con bolsillos laterales de solapa, costuras reforzadas y decoloración por uso en muslos.
   - **Rodilleras pesadas redondas y desgastadas:** Protección rígida/semi-rígida con arañazos de impacto, rozaduras y polvo en los bordes.
8. **Botas Altas de Combate Oscuras y Desgastadas:**
   - Múltiples **correas horizontales con hebillas metálicas**, arrugas de flexión en empeine y suela gruesa con máscara de barro seco desde `BootHeightMask`.

---

## 5.5 Integración Climática Dinámica (`MPC_EnvironmentWeather`)

Conectar todos los `Material Instances` de piel, Groom y vestimenta (`MI_Jedi_Protagonist_*`) al `MaterialParameterCollection` global **`MPC_EnvironmentWeather`** para que Kaelen reaccione en tiempo real a cada uno de los 10 planetas:

| Parámetro `MPC_EnvironmentWeather` | Rango | Planetas Principales y Efecto Visual |
|---|---|---|
| `WetnessAmount` | `0.0 – 1.0` | **Bracca (0.85), Felucia (0.45), Dathomir (0.50), Tython (0.65):** Oscurece tela hasta `-45%`, baja `Roughness` de piel a `0.15` y cuero a `0.18`, agrupa puntas de cabello Groom. |
| `RainDropRippleIntensity` | `0.0 – 1.0` | **Bracca (0.90), Tython (0.75):** Activa normales animadas de gotas golpeando hombros y gotas escurriendo por rostro y antebrazos. |
| `DustCoverage` + `DustColorTint` | `0.0 – 1.0` + RGB | **Tatooine (Arena Ocre 0.90), Ilum (Escarcha Blanca 0.75), Lothal (Ceniza 0.55), Moraband (Polvo Volcánico 0.80):** Proyección triplanar superior (`WorldUpMask`) + altura desde botas (`BootHeightMask`). |
| `EmberSootIntensity` | `0.0 – 1.0` | **Combate / Lothal / Jefes:** Acumula hollín temporal tras explosiones y Parries que se limpia al entrar en agua o lluvia. |
| `SaberProximityGlow` | Vector4 (RGB+Int) | **Todos los niveles (clave en Moraband L09 e Ilum L06):** Refuerza rebote especular/SSS del cristal Kyber equipado sobre ojos, piel y cuero cercano. |

---

> **ORDEN FINAL DE ARRANQUE PARA EL SIGUIENTE AGENTE:**  
> 1. Abre `c:\Proyectos\El juego definitivo\StarWarsUE59.uproject` en **UE 5.9** (el C++ ya está compilado).  
> 2. Ejecuta `Tools/import_existing_assets.py` para traer los 56 assets existentes a **0 créditos**.  
> 3. Crea `BP_JediProtagonist_MetaHuman` siguiendo la **Sección 5** y retargetea `GASP` + `C:\Proyectos\Animaciones AAA`.  
> 4. Genera solo las piezas del plan `Docs/04_Tripo_2900_Credit_Budget_Plan.md` respetando el tope **≤ 2,945 cr** y ensambla los 45 enemigos modulares.  
> 5. Construye e ilumina los 10 mapas (`L01`..`L10`) + `L00_MainMenu_Sanctuary` con los packs de la **Sección 4**, conecta las voces en español con ElevenLabs y valida los 10 capítulos a 60 FPS en UE 5.9.
