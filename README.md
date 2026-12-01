# Robot Sumo Autónomo

Proyecto desarrollado para la materia **Proyecto Informático** — **Escuela Técnica N.º 32 "Gral. José de San Martín"**.

[![Arduino](https://img.shields.io/badge/Plataforma-Arduino%20UNO-00979D?logo=arduino&logoColor=white)](https://www.arduino.cc/)
[![Lenguaje](https://img.shields.io/badge/Lenguaje-C%2B%2B%20(Arduino)-00599C?logo=c%2B%2B&logoColor=white)](https://docs.arduino.cc/)
[![Estado](https://img.shields.io/badge/Estado-En%20desarrollo-yellow)](#)

---

## Equipo de Trabajo

* **Institución:** Escuela Técnica N.º 32
* **Curso y División:** 4° 3° — Turno Vespertino (T.V.)
* **Docente:** Prof. Gonzalo Consorti
* **Año Lectivo:** 2026

### Integrantes

| Integrante | Correo Electrónico |
| :--- | :--- |
| **Braian Elías Comini** | `braiancomini14et32@gmail.com` |
| **Thiago Leschinski** | `thiagoleschinskiet32@gmail.com` |
| **Manuel Gabarrús** | `manuelgabarruset32@gmail.com` |
| **Rodrigo Pintos** | `rodrigopintos970@gmail.com` |

---

## Especificaciones Técnicas

| Característica | Detalle |
| :--- | :--- |
| **Dimensiones máximas** | 20 × 20 cm (límite reglamentario hasta 30 × 30 cm) |
| **Peso máximo** | 1 kg |
| **Microcontrolador** | Arduino UNO (ATmega328P) |
| **Alimentación** | 2 baterías LiPo (potencia y lógica separadas para evitar reinicios) |
| **Tracción y Control** | 2 o 4 motores DC con motoreductor + Puente H doble **L298N** |
| **Detección de borde** | 2 sensores infrarrojos (IR) analógicos (línea blanca o negra) |
| **Detección de rival** | Sensor ultrasónico frontal **HC-SR04** |

---

## Arquitectura y Funcionalidades Base

* **Evasión de borde (Prioridad 1):** Lectura analógica (`A0` y `A1`) calibrada mediante umbral (`umbralLinea = 500`) para detectar el límite del *dohyo* y ejecutar retroceso y giro de escape.
* **Búsqueda y Ataque (Prioridad 2 y 3):** Barrido rotacional continuo para localizar al oponente y embestida frontal al detectarlo dentro del rango de combate (`< 20 cm`).
* **Control Diferencial:** Manejo independiente de motores mediante lógica digital en el driver L298N (`avanzar`, `retroceder`, `girarDerecha`, `girarIzquierda`, `detener`).
* **Seguridad y Estado:** Interruptor de desconexión rápida de emergencia, fusible de protección contra cortocircuitos/sobrecalentamiento e indicadores LED de estado (`listo`, `activo`, `error`).

---

## Mapa de Pines (Arduino UNO)

| Componente | Pin en Arduino | Tipo / Función |
| :--- | :---: | :--- |
| **L298N — IN1** | `D7` | Salida Digital (Motor Izquierdo) |
| **L298N — IN2** | `D6` | Salida Digital (Motor Izquierdo) |
| **L298N — IN3** | `D5` | Salida Digital (Motor Derecho) |
| **L298N — IN4** | `D4` | Salida Digital (Motor Derecho) |
| **HC-SR04 — TRIG** | `D9` | Salida Digital (Disparo ultrasonido) |
| **HC-SR04 — ECHO** | `D8` | Entrada Digital (Lectura de eco) |
| **Sensor IR Izquierdo** | `A0` | Entrada Analógica (Borde del ring) |
| **Sensor IR Derecho** | `A1` | Entrada Analógica (Borde del ring) |

---

## Estructura del Repositorio

```text
Proyecto-RobotSumo/
├── diseño robot/
|   └── imágenes                                        # Imágenes del diseño 3D  
├── docs/
|   ├── Consigna.md                                     # Consigna del proyecto
|   ├── sketch_oct1a.ino                                # Firmware principal autónomo (versión base estable)
|   ├── sketch_oct1a_version_extendida.ino              # Firmware con funciones extras del robot
|   └── robot_test.ino                                  # Sketch de diagnóstico y calibración de sensores en mesa
└── README.md                                           # Documentación general del proyecto
```

---

## Instalación y Uso

1. Clonar este repositorio o descargar los archivos `.ino`:
   ```bash
   git clone https://github.com/Braian-Comini/Proyecto-RobotSumo.git
   ```
2. Abrir `sketch_oct1a.ino` en **Arduino IDE**.
3. Seleccionar la placa **Arduino UNO** y el puerto COM correspondiente (`Herramientas > Placa / Puerto`).
4. Compilar y subir el código a la placa (recordar cerrar el Monitor Serie antes de cargar).
5. Colocar el robot dentro del ring y accionar el interruptor general de alimentación.

---

## Ampliaciones Futuras (Roadmap)

Las siguientes mejoras ya se encuentran preparadas y comentadas dentro de `sketch_oct1a_comentado.ino` para habilitarse al incorporar el hardware adicional:

- [ ] **Timeout en `pulseIn()`:** Límite de `20000 µs` en el HC-SR04 para evitar bloqueos sin eco.
- [ ] **Retardo reglamentario inicial:** Espera de seguridad de 5 segundos antes de iniciar el combate.
- [ ] **Indicadores LED de estado:** Señalización visual para modos *listo*, *activo* y *error* (`D10`–`D12`).
- [ ] **Sensores táctiles / Bumpers:** Microswitches frontales/laterales para confirmar contacto físico con el rival (`D2`, `D3`).
- [ ] **Sensores de proximidad adicionales:** Cobertura lateral para detección rápida sin punto ciego.
- [ ] **Acelerómetro y Giroscopio (MPU-6050):** Detección de vuelcos o pérdida de estabilidad vía bus I2C (`A4`/`SDA`, `A5`/`SCL`).
- [ ] **Modos de combate seleccionables:** Estrategias *Agresivo*, *Defensivo* y *Mixto* mediante selector físico (`A2`, `A3`).
- [ ] **Algoritmos avanzados:** Rutinas de evasión, finta y bloqueo ante impacto.
- [ ] **Apagado automático:** Detención de motores tras inactividad prolongada para proteger las baterías LiPo.
