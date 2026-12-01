# Robot Sumo Autónomo

Proyecto de robótica competitiva diseñado para operar de forma completamente autónoma dentro de un dojo (ring de combate), cumpliendo con especificaciones estrictas de dimensiones, peso, electrónica y lógica de control.

---

## Especificaciones Técnicas

| Parámetro | Especificación |
| :--- | :--- |
| **Dimensiones máximas** | 30 × 30 cm |
| **Peso máximo** | 1 kg |
| **Alimentación** | 2 baterías LiPo (dimensionadas para carga y autonomía óptima) |
| **Tracción** | 2 o 4 motores con control independiente mediante puente H doble |

---

## Arquitectura y Componentes Principales

### 1. Diseño Físico y Alimentación
* **Chasis:** Estructura compacta que respeta el límite reglamentario de **30×30 cm** y un peso total inferior o igual a **1 kg**.
* **Sistema de Energía:** Configuración de **2 baterías LiPo** seleccionadas para garantizar la entrega de corriente necesaria a los motores y autonomía suficiente durante los combates.
* **Tracción y Control:** Sistema de **2 o 4 motores** gestionados por un **puente H doble**, permitiendo el control independiente de giro y velocidad en cada lado.

### 2. Sistema de Sensores
* **Detección de Borde (IR):** Sensores infrarrojos orientados al suelo para identificar los límites del ring (línea blanca o negra) y evitar la descalificación por salida.
* **Detección de Adversario (Ultrasónico):** Sensores ultrasónicos frontales/laterales para rastrear, localizar y medir la distancia respecto al oponente.

### 3. Lógica de Control e Interfaz
* **Algoritmo Autónomo:** Rutina principal estructurada en estados de **búsqueda**, **persecución** y **empuje** del rival, priorizando siempre la evasión de bordes mediante la lectura de sensores IR.
* **Indicadores Visuales:** Sistema de **LEDs de estado** para diagnosticar rápidamente el modo actual del robot (`Activo`, `Listo`, `Error`).

### 4. Seguridad y Protección
* **Protección Electrónica:** Circuitos básicos de resguardo contra **cortocircuitos y sobrecalentamiento**.
* **Desconexión de Emergencia:** Mecanismo físico de corte rápido de energía ante fallos críticos o situaciones de emergencia.

---

## Funcionalidades Extra (Roadmap / Mejoras)

Funcionalidades avanzadas planificadas para potenciar el rendimiento táctico y la robustez del robot:

- [ ] **Sensores Táctiles / Bumpers:** Detección de contacto físico directo con el adversario para confirmar enganches o empujes.
- [ ] **Sensores de Proximidad Adicionales:** Ampliación del campo de visión para eliminar puntos ciegos y mejorar la detección de obstáculos.
- [ ] **Unidad de Medición Inercial (IMU):** Incorporación de acelerómetro y giroscopio para detectar vuelcos, impactos fuertes o pérdida de estabilidad.
- [ ] **IA Básica y Estrategia:** Algoritmos avanzados de evasión, bloqueo y maniobras tácticas de combate.
- [ ] **Modos de Combate Seleccionables:** Selector físico o por software para alternar entre estrategias (`Agresivo`, `Defensivo`, `Mixto`).
- [ ] **Gestión de Energía Inteligente:** Sistema de apagado automático tras un período de inactividad prolongada para preservar las baterías LiPo.
