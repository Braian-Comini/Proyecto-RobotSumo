// =========================================================================
// ARCHIVO: robot_test.ino
// PROYECTO: Robot Sumo Autonomo - Escuela Tecnica N° 32
// ESTUDIANTE: Braian Elias Comini (4° 3° T.V.)
// DESCRIPCION: Sketch de prueba aislada y calibracion de sensores en mesa
//              (sin activar los motores de traccion).
// =========================================================================

// ----------------- CONFIGURACION DE PINES (BASE) -----------------
// Sensor ultrasonido HC-SR04
const int trig = 9;
const int echo = 8;

// Sensores de linea infrarrojos (IR)
const int sensorIzq = A0;
const int sensorDer = A1;

int umbralLinea = 500; // Valor de referencia para diferenciar negro/blanco

/* codigo nuevo - Librerias y pines para pruebas de ampliaciones
#include <Wire.h>

// LEDs de estado
const int ledListo  = 10;
const int ledActivo = 11;
const int ledError  = 12;

// Bumpers tactiles / sensores de proximidad extra (con INPUT_PULLUP)
const int bumperIzq = 2;
const int bumperDer = 3;

// Selector de modo de combate (dip-switch o jumpers a GND)
const int pinModo1 = A2;
const int pinModo2 = A3;

// Direccion I2C del acelerometro/giroscopio MPU-6050
const int MPU_ADDR = 0x68;
*/

// ----------------- FUNCION DE MEDICION ULTRASONICA -----------------
long distancia() {
  digitalWrite(trig, LOW);
  delayMicroseconds(3);
  digitalWrite(trig, HIGH);
  delayMicroseconds(10);
  digitalWrite(trig, LOW);

  // Timeout de 25000 us para evitar eco nulo (0 cm)
  long duracion = pulseIn(echo, HIGH, 25000);
  if (duracion == 0) return 999;

  return duracion * 0.034 / 2;
}

/* codigo nuevo - Funcion auxiliar de prueba para MPU-6050
int16_t leerEjeZ_MPU() {
  Wire.beginTransmission(MPU_ADDR);
  Wire.write(0x3F); // Registro ACCEL_ZOUT_H
  Wire.endTransmission(false);
  Wire.requestFrom(MPU_ADDR, 2, true);
  return (Wire.read() << 8) | Wire.read();
}
*/

// ----------------- SETUP -----------------
void setup() {
  pinMode(trig, OUTPUT);
  pinMode(echo, INPUT);
  pinMode(sensorIzq, INPUT);
  pinMode(sensorDer, INPUT);

  Serial.begin(9600);
  Serial.println("=== INICIO DE PRUEBA DE SENSORES (robot_test.ino) ===");

  /* codigo nuevo - Inicializacion de componentes extra en setup()
  pinMode(ledListo, OUTPUT);
  pinMode(ledActivo, OUTPUT);
  pinMode(ledError, OUTPUT);

  pinMode(bumperIzq, INPUT_PULLUP);
  pinMode(bumperDer, INPUT_PULLUP);

  pinMode(pinModo1, INPUT_PULLUP);
  pinMode(pinModo2, INPUT_PULLUP);

  // Test visual rapido de LEDs al encender
  digitalWrite(ledListo, HIGH);
  delay(300);
  digitalWrite(ledActivo, HIGH);
  delay(300);
  digitalWrite(ledError, HIGH);
  delay(300);
  digitalWrite(ledListo, LOW);
  digitalWrite(ledActivo, LOW);
  digitalWrite(ledError, LOW);

  // Inicializar MPU-6050
  Wire.begin();
  Wire.beginTransmission(MPU_ADDR);
  Wire.write(0x6B); // Registro PWR_MGMT_1
  Wire.write(0);    // Despertar sensor
  Wire.endTransmission(true);
  */
}

// ----------------- LOOP DE CALIBRACION -----------------
void loop() {
  long dist = distancia();
  int lineaIzq = analogRead(sensorIzq);
  int lineaDer = analogRead(sensorDer);

  Serial.print("Distancia (cm): ");
  if (dist == 999) {
    Serial.print("Sin eco (999)");
  } else {
    Serial.print(dist);
  }

  Serial.print(" | IR Izq: ");
  Serial.print(lineaIzq);
  Serial.print(lineaIzq < umbralLinea ? " [BORDE]" : " [PISTA]");

  Serial.print(" | IR Der: ");
  Serial.print(lineaDer);
  Serial.println(lineaDer < umbralLinea ? " [BORDE]" : " [PISTA]");

  /* codigo nuevo - Lectura en Monitor Serie de sensores extra
  bool impactoIzq = (digitalRead(bumperIzq) == LOW);
  bool impactoDer = (digitalRead(bumperDer) == LOW);

  Serial.print("   -> Bumpers [Izq/Der]: ");
  Serial.print(impactoIzq ? "ACTIVO" : "Libre");
  Serial.print(" / ");
  Serial.print(impactoDer ? "ACTIVO" : "Libre");

  int m1 = digitalRead(pinModo1);
  int m2 = digitalRead(pinModo2);
  Serial.print(" | Modo: ");
  if (m1 == LOW && m2 == HIGH) Serial.print("AGRESIVO");
  else if (m1 == HIGH && m2 == LOW) Serial.print("DEFENSIVO");
  else Serial.print("MIXTO");

  int16_t accelZ = leerEjeZ_MPU();
  Serial.print(" | MPU Accel Z: ");
  Serial.print(accelZ);
  if (accelZ < 0) Serial.print(" [ALERTA VUELCO]");
  Serial.println();

  // Encender LED segun estado de deteccion
  digitalWrite(ledError, (lineaIzq < umbralLinea || lineaDer < umbralLinea) ? HIGH : LOW);
  digitalWrite(ledActivo, (dist < 20) ? HIGH : LOW);
  digitalWrite(ledListo, (dist >= 20 && lineaIzq >= umbralLinea && lineaDer >= umbralLinea) ? HIGH : LOW);
  */

  delay(300); // Pausa breve para leer comodamente en el Monitor Serie
}
