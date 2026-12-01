// ----------------- CONFIGURACIÓN DE PINES -----------------

// Motores (L298N)
int IN1 = 7; // Motor A (izquierdo)
int IN2 = 6;
int IN3 = 5; // Motor B (derecho)
int IN4 = 4;

// Sensor ultrasonido
int trigPin = 9;
int echoPin = 8;

// Sensores de línea (IR)
int sensorIzq = A0;
int sensorDer = A1;

/* codigo nuevo
// --- LIBRERÍAS Y PINES PARA AMPLIACIONES FUTURAS ---
#include <Wire.h> // Comunicación I2C para MPU-6050

// Indicadores LED de estado
const int ledListo  = 10; // LED verde: robot listo / esperando 5s
const int ledActivo = 11; // LED azul/amarillo: combate activo
const int ledError  = 12; // LED rojo: error, vuelco o apagado por inactividad

// Bumpers táctiles o sensores de proximidad adicionales (INPUT_PULLUP)
const int bumperIzq = 2;
const int bumperDer = 3;

// Selector de modo de combate (ej. dip-switch o jumpers a GND con INPUT_PULLUP)
// Ambos HIGH = MIXTO | pinModo1 LOW = AGRESIVO | pinModo2 LOW = DEFENSIVO
const int pinModo1 = A2;
const int pinModo2 = A3;

// Dirección I2C del acelerómetro/giroscopio MPU-6050 (SDA -> A4, SCL -> A5)
const int MPU_ADDR = 0x68;
int16_t accelX, accelY, accelZ, gyroX, gyroY, gyroZ;

// Modos de combate seleccionables
enum ModoCombate { AGRESIVO, DEFENSIVO, MIXTO };
ModoCombate modoActual = MIXTO;

// Variables de control de tiempo e inactividad
unsigned long tiempoUltimaActividad = 0;
const unsigned long TIEMPO_MAX_INACTIVIDAD = 60000; // 60 segundos sin detectar rival ni borde
bool sistemaApagadoPorInactividad = false;
*/

// Variables
long duracion;
int distancia;
int umbralLinea = 500; // Valor analógico para diferenciar negro/blanco

// ----------------- FUNCIONES DE MOTORES -----------------
void avanzar() {
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
}

void retroceder() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
}

void girarDerecha() {
  // Motor izquierdo adelante, motor derecho atrás
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
}

void girarIzquierda() {
  // Motor izquierdo atrás, motor derecho adelante
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
}

void detener() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);
}

/* codigo nuevo
// ----------------- FUNCIONES AUXILIARES DE AMPLIACIÓN -----------------

// Gestión visual de LEDs de estado
void actualizarEstadoLED(bool listo, bool activo, bool error) {
  digitalWrite(ledListo,  listo  ? HIGH : LOW);
  digitalWrite(ledActivo, activo ? HIGH : LOW);
  digitalWrite(ledError,  error  ? HIGH : LOW);
}

// Lectura del selector físico de modo de combate
ModoCombate leerModoCombate() {
  bool m1 = (digitalRead(pinModo1) == LOW);
  bool m2 = (digitalRead(pinModo2) == LOW);
  if (m1 && !m2) return AGRESIVO;
  if (!m1 && m2) return DEFENSIVO;
  return MIXTO;
}

// Inicialización y lectura del MPU-6050 (vuelco e inestabilidad)
void iniciarMPU6050() {
  Wire.begin();
  Wire.beginTransmission(MPU_ADDR);
  Wire.write(0x6B); // Registro PWR_MGMT_1
  Wire.write(0);    // Despertar el MPU-6050
  Wire.endTransmission(true);
}

bool detectarVuelcoOInestabilidad() {
  Wire.beginTransmission(MPU_ADDR);
  Wire.write(0x3B); // Comenzar lectura en ACCEL_XOUT_H
  Wire.endTransmission(false);
  Wire.requestFrom(MPU_ADDR, 14, true);

  if (Wire.available() < 14) return false; // Evita bloqueo si no está conectado

  accelX = Wire.read() << 8 | Wire.read();
  accelY = Wire.read() << 8 | Wire.read();
  accelZ = Wire.read() << 8 | Wire.read();
  Wire.read(); Wire.read(); // Temperatura (ignorada)
  gyroX  = Wire.read() << 8 | Wire.read();
  gyroY  = Wire.read() << 8 | Wire.read();
  gyroZ  = Wire.read() << 8 | Wire.read();

  // En reposo horizontal, accelZ ronda +16384 (1g). Si es negativo o muy bajo, está volcado/inclinado
  if (accelZ < 4000) {
    return true;
  }
  return false;
}

// Maniobras avanzadas de evasión y bloqueo según estrategia
void maniobraEvasionLateral() {
  retroceder();
  delay(350);
  girarDerecha();
  delay(300);
  avanzar();
  delay(400);
}

void maniobraBloqueoEmpuje() {
  // Empuje sostenido con leve oscilación para desestabilizar al rival
  avanzar();
  delay(300);
  girarIzquierda();
  delay(80);
  girarDerecha();
  delay(80);
  avanzar();
}
*/

// ----------------- SENSOR ULTRASONIDO -----------------
int medirDistancia() {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  duracion = pulseIn(echoPin, HIGH);
  /* codigo nuevo
  // Reemplazar la línea anterior de pulseIn() por esta con timeout de 20000 us:
  duracion = pulseIn(echoPin, HIGH, 20000);
  if (duracion == 0) return 999; // Sin eco dentro del rango válido
  */
  distancia = duracion * 0.034 / 2; // Convertir a cm
  return distancia;
}

// ----------------- SETUP -----------------
void setup() {
  // Motores
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);

  // Sensores
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
  pinMode(sensorIzq, INPUT);
  pinMode(sensorDer, INPUT);

  Serial.begin(9600);

  /* codigo nuevo
  // Configuración de LEDs de estado
  pinMode(ledListo, OUTPUT);
  pinMode(ledActivo, OUTPUT);
  pinMode(ledError, OUTPUT);

  // Configuración de bumpers táctiles / proximidad y selector de modo
  pinMode(bumperIzq, INPUT_PULLUP);
  pinMode(bumperDer, INPUT_PULLUP);
  pinMode(pinModo1, INPUT_PULLUP);
  pinMode(pinModo2, INPUT_PULLUP);

  // Inicializar MPU-6050
  iniciarMPU6050();

  // Leer modo seleccionado antes del combate
  modoActual = leerModoCombate();

  // Retardo reglamentario inicial de 5 segundos con indicación LED "Listo"
  detener();
  actualizarEstadoLED(true, false, false);
  for (int i = 0; i < 5; i++) {
    digitalWrite(ledListo, HIGH);
    delay(500);
    digitalWrite(ledListo, LOW);
    delay(500);
  }

  // Cambio a estado "Activo" al iniciar el combate
  actualizarEstadoLED(false, true, false);
  tiempoUltimaActividad = millis();
  */
}

// ----------------- LOOP PRINCIPAL -----------------
void loop() {
  /* codigo nuevo
  // 1. Verificar apagado automático por inactividad prolongada
  if (sistemaApagadoPorInactividad) {
    detener();
    actualizarEstadoLED(false, false, true);
    return;
  }

  if (millis() - tiempoUltimaActividad > TIEMPO_MAX_INACTIVIDAD) {
    sistemaApagadoPorInactividad = true;
    detener();
    actualizarEstadoLED(false, false, true);
    Serial.println("APAGADO AUTOMATICO POR INACTIVIDAD");
    return;
  }

  // 2. Verificar vuelco o inestabilidad crítica con MPU-6050
  if (detectarVuelcoOInestabilidad()) {
    detener();
    actualizarEstadoLED(false, false, true);
    Serial.println("ALERTA: Vuelco o inestabilidad detectada");
    delay(200);
    return;
  } else {
    actualizarEstadoLED(false, true, false);
  }
  */

  int dist = medirDistancia();
  int lineaIzq = analogRead(sensorIzq);
  int lineaDer = analogRead(sensorDer);

  Serial.print("Distancia: ");
  Serial.println(dist);
  Serial.print("Linea Izq: ");
  Serial.println(lineaIzq);
  Serial.print("Linea Der: ");
  Serial.println(lineaDer);

  /* codigo nuevo
  // 3. Lectura de bumpers táctiles / proximidad adicional (activos en LOW)
  bool impactoIzq = (digitalRead(bumperIzq) == LOW);
  bool impactoDer = (digitalRead(bumperDer) == LOW);

  if (impactoIzq || impactoDer) {
    tiempoUltimaActividad = millis();
    if (modoActual == DEFENSIVO) {
      maniobraEvasionLateral();
    } else {
      // En modo AGRESIVO o MIXTO: orientar hacia el contacto y empujar
      if (impactoIzq && !impactoDer) {
        girarIzquierda();
        delay(120);
      } else if (impactoDer && !impactoIzq) {
        girarDerecha();
        delay(120);
      }
      maniobraBloqueoEmpuje();
    }
    return; // Priorizar respuesta táctil antes de continuar el ciclo
  }
  */

  // --- Evitar salirse del ring ---
  if (lineaIzq < umbralLinea || lineaDer < umbralLinea) {
    /* codigo nuevo
    tiempoUltimaActividad = millis();
    */
    retroceder();
    delay(1500);
    girarDerecha();
    delay(500);
  }
  // --- Si el rival está cerca ---
  else if (dist > 0 && dist < 20) {
    /* codigo nuevo
    tiempoUltimaActividad = millis();
    modoActual = leerModoCombate();
    if (modoActual == DEFENSIVO) {
      // Esquiva en lugar de chocar frontalmente
      maniobraEvasionLateral();
    } else if (modoActual == MIXTO && dist < 8) {
      // A muy corta distancia aplica bloqueo y empuje táctico
      maniobraBloqueoEmpuje();
    } else {
      avanzar(); // Ataque directo (modo AGRESIVO o distancia media en MIXTO)
    }
    // (Si activas este bloque, comenta la línea 'avanzar();' de abajo)
    */
    avanzar(); // atacar
  }
  // --- Si no detecta nada ---
  else {
    /* codigo nuevo
    modoActual = leerModoCombate();
    if (modoActual == DEFENSIVO) {
      // En modo defensivo gira de forma intermitente para ahorrar energía y vigilar
      girarIzquierda();
      delay(150);
      detener();
      delay(150);
    } else {
      girarIzquierda();
    }
    // (Si activas este bloque, comenta la línea 'girarIzquierda();' de abajo)
    */
    girarIzquierda(); // buscar rival
  }
}
