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
// ----------------- SENSOR ULTRASONIDO -----------------
int medirDistancia() {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);
  duracion = pulseIn(echoPin, HIGH);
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
}
// ----------------- LOOP PRINCIPAL -----------------
void loop() {
  int dist = medirDistancia();
  int lineaIzq = analogRead(sensorIzq);
  int lineaDer = analogRead(sensorDer);
  Serial.print("Distancia: ");
  Serial.println(dist);
  Serial.print("Linea Izq: ");
  Serial.println(lineaIzq);
  Serial.print("Linea Der: ");
  Serial.println(lineaDer);
  // --- Evitar salirse del ring ---
  if (lineaIzq < umbralLinea || lineaDer < umbralLinea) {
    retroceder();
    delay(1500);
    girarDerecha();
    delay(500);
  }
  // --- Si el rival está cerca ---
  else if (dist > 0 && dist < 20) {
    avanzar(); // atacar
  }
  // --- Si no detecta nada ---
  else {
    girarIzquierda(); // buscar rival
  }
}
