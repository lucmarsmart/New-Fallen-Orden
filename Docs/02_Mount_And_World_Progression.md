# Diseño de Niveles para Monturas y Progresión de Mundo Metroidvania-Lineal

> **Proyecto:** `StarWarsUE59` — *Star Wars: Ash of the Archive*  
> **Objetivo AAA:** Superar explícitamente a *Star Wars Jedi: Survivor* en sensación de velocidad, respuesta de controles de monturas, diseño espacial dedicado (tanto para criaturas biológicas como para Speeder Repulsor de alta velocidad) y ritmo de progresión sin rellenos lentos.

---

## 1. Filosofía de Diseño: Por Qué Supera a *Star Wars Jedi: Survivor*

En *Jedi: Survivor*, las monturas (Nekko y Spamel) se limitaban a travesía terrestre lenta en un solo planeta (Koboh/Jedha) sin persecuciones a alta velocidad, sin combate montado fluido y sin vehículos repulsores jugables. En **Star Wars: Ash of the Archive**, las monturas son un **pilar mecánico central** integrado en 7 de los 10 niveles con dos clases físicas radicalmente distintas manejadas por `AStarWarsMountPawn` y `UMountRiderComponent`:

| Dimensión | *Star Wars Jedi: Survivor* | **Star Wars UE 5.9 (*Ash of the Archive*)** |
|---|---|---|
| **Tipos de Montura** | Solo criaturas biológicas lentas (Nekko, Spamel) | **4 Criaturas Biológicas adaptadas por bioma** (`BiologicalCreature`) + **Speeder Repulsor `Valkyrie-7`** (`RepulsorSpeeder`) |
| **Velocidad y Sensación** | Trote/galope moderado (~900 cm/s) | Biológicas: `1350–1650 cm/s` con embestida y salto ágil. Speeder: `1800 cm/s` crucero / **`3200 cm/s` Turbo** con drift físico |
| **Combate Montado** | Cortes básicos muy limitados | **Desvío de blásteres en marcha**, corte lateral en pasada, embestida destructora de barricadas, **desmontaje aéreo directo a asesinato/parkour** |
| **Diseño Espacial** | Llanuras abiertas con poca señalización | Pistas dedicadas con **rampas calibradas (15°–32°)**, rutas paralelas (Speeder vs. Parkour Alto vs. Sigilo), obstáculos destructibles Chaos y persecuciones cinematográficas |
| **Streaming / Rendimiento** | *Traversal stutter* notable al galopar rápido | **World Partition `MountVistaGrid`** + `UWorldPartitionStreamingSourceComponent` proyectado 300 m adelante en dirección del vector velocidad |
| **Acceso a Contenido** | Rejugar niveles exige nueva partida o backtracking lento | **Selector Directo de Capítulos 1–10 desbloqueado desde el inicio** con `InitialLoadout` calibrado por nivel |

---

## 2. Especificación Técnica y Métricas de Monturas Biológicas (`EMountKind::BiologicalCreature`)

Todas las criaturas biológicas comparten el esqueleto lógico de `AStarWarsMountPawn` (`BiologicalCreature`) con **Terrain Foot IK** (4 raycasts en patas), **Hand IK** de Kaelen sujetando riendas/cuello y **Input Mapping Context `IMC_Mount_Biological`**.

### 2.1 Catálogo de 4 Monturas Biológicas por Bioma

| Nombre | Niveles | Bioma / Terreno Especializado | Velocidad Galope / Sprint | Salto Horizontal / Vertical | Habilidad Única de Bioma |
|---|---|---|---|---|---|
| **Korrak** *(Varactyl-Class Canyon Runner)* | L02 (Bogano), L10 (Tython) | Cañones rocosos, mesetas y senderos de montaña | `1100` / `1550 cm/s` | `1350 cm` / `380 cm` | **Salto de Impulso Vertical** para catapultar a Kaelen hacia cornisas de parkour a `620 cm` de altura |
| **Vexar** *(Felucian Canopy Stalker)* | L03 (Felucia) | Selvas bioluminiscentes, raíces curvas y hongos elásticos | `1050` / `1500 cm/s` | `1450 cm` / `420 cm` | **Garras Trepadoras:** sube pendientes orgánicas de hasta `45°` sin perder tracción |
| **Boreal** *(Glacial Alpine Strider)* | L06 (Ilum) | Glaciares, nieve profunda y puentes de hielo | `980` / `1420 cm/s` | `1150 cm` / `310 cm` | **Embestida Rompehielo:** destruye muros de hielo fracturado y atraviesa ventiscas sin penalización de velocidad |
| **Siltback** *(Dathomir Marsh Strider)* | L07 (Dathomir) | Pantanos ácidos, barro profundo y cañones basálticos | `950` / `1380 cm/s` | `1050 cm` / `290 cm` | **Paso Anfibio Acorazado:** inmunidad al lodo ralentizador y aguas tóxicas superficiales + aturdimiento por cornada |

### 2.2 Métricas Obligatorias de Level Design para Criaturas Biológicas
- **Ancho mínimo de sendero:** `450 cm` (permite giro en U suave y esquiva lateral `Side-Dodge` de `220 cm` sin engancharse en rocas).
- **Ancho de corredor de combate montado:** `900–1400 cm` (espacio para rodear enemigos y esquivar embestidas de `ArmoredBeast`).
- **Altura libre vertical (techos/ramas):** mínimo `420 cm` (jinete + montura = `295 cm`, margen de salto + cámara SpringArm).
- **Brechas de salto de cañón:** estándar `800–1150 cm`, máximo con sprint `1350 cm` (siempre señalizadas con roca clara, sol Lumen o polvo en el borde de despegue).
- **Pendiente máxima caminable:** `38°` estándar (`45°` para `Vexar` en Felucia).
- **Plataformas de Desmontaje Aéreo (*Dismount Launch Pads*):** cornisas situadas entre `500 cm` y `650 cm` sobre el suelo con pintura/musgo iluminado por Lumen; pulsar `[Espacio / A]` en el pico del salto de la montura lanza a Kaelen directamente al agarre o Wall-Run.

---

## 3. Especificación Técnica y Métricas del Speeder Repulsor (`EMountKind::RepulsorSpeeder`)

El **`Valkyrie-7` (Recon Swoop Modificado)** se despliega en **L04 (Lothal)**, **L05 (Tatooine)**, **L08 (Corellia)** y **L10 (Tython)**. Utiliza física real de suspensión mediante **4 raycasts de esquina** (`HoverHeight = 95 cm` nominal, rango `70–140 cm`), cámara SpringArm dinámica que amplía el FOV de `75°` a `92°` en Turbo y estelas Niagara de arena/polvo/chispas térmicas.

### 3.1 Métricas de Conducción y Física
- **Velocidad de Crucero:** `1800 cm/s` (64.8 km/h equivalentes en escala UE).
- **Velocidad Turbo (`Boost`):** `3200 cm/s` (115.2 km/h) con recarga automática tras `3.5 s` o al realizar derrapes limpios.
- **Radio de Giro y Drift Lateral:** Giro normal `120°/s`; manteniendo freno lateral `[Shift / LT]` activa **Repulsor Drift** (deslizamiento controlado con chispas laterales para tomar curvas de `90°` sin perder más del 15% de velocidad).
- **Protección Anti-Penetración y Deflexión Suave:** Cápsula de colisión principal + trazado frontal predictivo (`SweepTrace` a `250 cm`). Al rozar paredes en ángulo `< 35°`, el Speeder **desliza y rebota suavemente** lanzando chispas Niagara sin atascarse ni atravesar jamás la geometría (`Use Complex Collision As Simple` en arquitectura).
- **Combate Montado en Speeder:**
  - **Desvío de Blásteres (`[Clic Derecho / LB]`):** Kaelen levanta el sable con una mano mientras pilota con la otra, devolviendo disparos hacia speeders enemigos o torretas.
  - **Corte en Pasada (`[Clic Izquierdo / X]`):** Tajo lateral automático hacia el lado del enemigo más cercano dentro de `320 cm`, derribando motos imperiales en persecución.

### 3.2 Métricas Obligatorias de Level Design para Speeder
- **Ancho mínimo de pista/cañón:** `1200 cm` en túneles/puentes estrechos; `2400–4500 cm` en dunas abiertas y autopistas industriales.
- **Rampas de Salto Calibradas:**
  - Rampa media (salto sobre barricadas/convoyes): inclinación `18°`, longitud `900 cm` -> vuelo de `25–30 m` a velocidad crucero.
  - Rampa épica (salto entre módulos orbitales en Corellia o barrancos en Tatooine): inclinación `26°–30°`, longitud `1400 cm` -> vuelo de `45–60 m` con Turbo activo.
- **Obstáculos Destructibles Chaos:** Barricadas imperiales de madera/metal ligero y campos de fuerza con generadores laterales; atravesarlos con Turbo los fragmenta en tiempo real sin frenar el flujo.
- **Balizas de Invocación (`MountSummonBeacon`):** Terminales/estacas iluminadas en ámbar al inicio y final de cada sector amplio; Kaelen puede silbar a su criatura biológica o llamar al Speeder aparcado en el último punto seguro.

---

## 4. Rutas Alternativas y Diseño de Riesgo-Recompensa

Cada sector de montura en los niveles `L02, L03, L04, L05, L06, L07, L08 y L10` se diseña con **3 carriles espaciales interconectados** que recompensan el estilo del jugador:

1. **Carril Central — Velocidad y Acción Montada (Ruta Principal):**
   - Pista amplia con rampas, enemigos móviles, barricadas destructibles y persecuciones cinematográficas.
   - Ideal para jugadores que buscan adrenalina, derrapes y combate montado.
2. **Carril Elevado — Parkour y Reconocimiento (Ruta de Reliquias):**
   - Accesible mediante desmontaje aéreo desde la montura hacia paredes de Wall-Run o cornisas de escalada.
   - Contiene **Holocrones, Ecos de la Fuerza, Cristales Kyber** y posiciones elevadas para caer con ataque aéreo (*Plunge Attack*) sobre enemigos pesados (`HeavyDroid_Minigun`, `RiotShield_Trooper`).
3. **Carril Inferior / Lateral — Sigilo y Flanqueo (Ruta Táctica):**
   - Túneles de mantenimiento, lechos de río o cuevas bajo las autopistas imperiales.
   - Permite rodear puestos de francotiradores (`ImperialSniper_Elevated`), hackear terminales con `K4-L` para desactivar torretas y activar atajos permanentes hacia el último Punto de Meditación.

---

## 5. Progresión Metroidvania-Lineal en los 10 Actos

El juego utiliza una estructura **Metroidvania-Lineal de Ritmo AAA** (inspirada en *God of War Ragnarök* + *Jedi: Survivor* pero eliminando el backtracking vacío): la campaña avanza linealmente por 10 planetas únicos, mientras que **cada nivel integra bucles internos de atajos desbloqueables** (puertas de un solo sentido, tirolesas activadas por `K4-L`, puentes bajados con `Force Pull`) y **puertas de habilidad opcionales** que recompensan volver desde el Selector de Capítulos con el arsenal completo.

### 5.1 Curva de Desbloqueo de Habilidades y Posturas (Niveles 1–10)

| Nivel | Desbloqueo Principal de Combate / Fuerza | Desbloqueo de Travesía / Montura | Puertas / Secretos de Maestría (Rejugabilidad) |
|---|---|---|---|
| **L01 Bracca** | Postura `Single` + `Force Push` | Wall-Run básico + Tirolesas | Pared reforzada con `Force Slam` (reliquia secreta) |
| **L02 Bogano** | `Force Pull` | Montura Biológica `Korrak` + Balanceo | Plataforma alta accesible con `Force Dash` aéreo |
| **L03 Felucia** | Postura `Double-Bladed` | Montura `Vexar` (escalada `45°`) | Cueva de esporas sellada por turbina (`Force Slow`) |
| **L04 Lothal** | `Force Slow / Stasis` | Speeder Repulsor `Valkyrie-7` | Bóveda blindada rompible con `Crossguard` / `Force Slam` |
| **L05 Tatooine** | Postura `Dual-Wield` | Speeder en Dunas + Combate Aéreo | Grieta alta en esqueleto Krayt (`Force Dash`) |
| **L06 Ilum** | `Force Slam` + Nuevo Cristal Kyber | Montura `Boreal` (rompehielo) | Altar oculto tras doble Wall-Run + `Force Dash` |
| **L07 Dathomir** | Postura `Crossguard` | Montura Anfibia `Siltback` | Santuario de runas con desafío de 4 posturas |
| **L08 Corellia** | `Force Dash` Aéreo | Speeder en Pista Orbital (saltos 50 m) | Hangar secreto con módulo de mejora de `K4-L` |
| **L09 Moraband** | Cambio de Postura en Medio de Combo | Parkour Maestro (encadenado 100%) | Reliquia Sith purificable con todos los poderes |
| **L10 Tython** | Maestría Completa (4 Posturas + 5 Poderes) | Secuencia Dual (`Korrak` -> `Valkyrie-7`) | Desafío Final y desbloqueo de Modo Maestro NG+ |

### 5.2 Reglas de Puntos de Meditación y Flujo Sin Fricción
- **Espaciado calibrado:** Un Punto de Meditación cada `6–8 minutos` de juego efectivo y **siempre** a menos de `30 metros` de la arena de cada Jefe de Nivel (cero caminatas tediosas al reintentar un jefe).
- **Atajos Metroidvania internos:** Cada nivel cuenta con al menos **2 atajos desbloqueables** (compuertas de `Force Push`, cuerdas cortadas con sable o ascensores hackeados por `K4-L`) que conectan el sector avanzado con el Punto de Meditación central.
- **Compatibilidad Total con Selector Directo 1–10:** Al seleccionar cualquier nivel desde el Menú Principal, el jugador recibe automáticamente las habilidades y monturas previstas en la tabla anterior (`InitialLoadout` en `Data/Levels_1_To_10.json`), permitiendo disfrutar o auditar cualquier planeta (L01, L05, L10, etc.) de forma inmediata sin bloqueos.
