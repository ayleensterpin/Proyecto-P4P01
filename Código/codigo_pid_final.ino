#include <Wire.h>

// --- Configuración de hardware ---
const uint8_t DIR_MPU = 0x68;

struct Motor {
  uint8_t pinA;
  uint8_t pinB;
  uint8_t pinPWM;
};

// Ajusta estos números a los pines físicos de tu Arduino
// pinPWM debe ser un pin con ~ (3, 5, 6, 9, 10 u 11 en Arduino Uno)
const Motor motorIzq = {4, 3, 5};
const Motor motorDer = {7, 8, 6};

// --- Configuración del sensor ---
float offsetGx = 0.0;
float anguloRoll = 0.0;
const float ALPHA = 0.98; // 98% giroscopio, 2% acelerómetro

// --- Configuración del controlador PID ---
struct PID {
  float kp;
  float ki;
  float kd;
  float objetivo;
  float acumulado;
  float errorAnterior;
};

// Modifica estos valores durante la sintonización
PID controlRoll = {40.0, 0.0, 4.0, 0.2, 0.0, 0.0};

// --- Temporización ---
const unsigned long PERIODO_MS = 10;
unsigned long ultimoCiclo = 0;

void setup() {
  Serial.begin(9600);
  Wire.begin();
  iniciarSensor();
  configurarMotor(motorIzq);
  configurarMotor(motorDer);

  // Calibrar giroscopio (mantener el robot quieto ~2 segundos al encender)
  calibrarGiroscopio();

  // Inicializar el ángulo con la lectura actual del acelerómetro
  anguloRoll = leerRollAcelerometro();

  // Mostrar constantes configuradas al inicio
  Serial.print("Kp: "); Serial.print(controlRoll.kp);
  Serial.print(" | Ki: "); Serial.print(controlRoll.ki);
  Serial.print(" | Kd: "); Serial.print(controlRoll.kd);
  Serial.print(" | Obj: "); Serial.println(controlRoll.objetivo);
  Serial.println("Roll\tError\tPWM");

  ultimoCiclo = millis();
}

void loop() {
  unsigned long ahora = millis();
  unsigned long transcurrido = ahora - ultimoCiclo;

  if (transcurrido < PERIODO_MS) {
    return;
  }

  float dt = transcurrido / 1000.0;
  ultimoCiclo = ahora;

  actualizarAnguloRoll(dt);
  int potencia = calcularSalidaPID(controlRoll, anguloRoll, dt);

  accionarMotor(motorIzq, -potencia);
  accionarMotor(motorDer, -potencia);

  // Imprimir cada 10 ciclos (100 ms) para no retrasar el control
  static uint8_t contadorPrint = 0;
  contadorPrint++;
  if (contadorPrint >= 10) {
    contadorPrint = 0;
    float errorActual = controlRoll.objetivo - anguloRoll;

    Serial.print(anguloRoll, 2); Serial.print('\t');
    Serial.print(errorActual, 2); Serial.print('\t');
    Serial.println(potencia);
  }
}

// --- Funciones del sensor ---

void iniciarSensor() {
  Wire.beginTransmission(DIR_MPU);
  Wire.write(0x6B);
  Wire.write(0x00);
  Wire.endTransmission(true);
}

void calibrarGiroscopio() {
  long sumaGx = 0;
  const int muestras = 500;

  delay(1000);
  for (int i = 0; i < muestras; i++) {
    Wire.beginTransmission(DIR_MPU);
    Wire.write(0x43); // Registro inicial de gx
    Wire.endTransmission(false);
    Wire.requestFrom(DIR_MPU, (uint8_t)2, (uint8_t)true);

    int16_t gx = (Wire.read() << 8) | Wire.read();
    sumaGx += gx;
    delay(2);
  }
  offsetGx = (float)sumaGx / muestras;
}

float leerRollAcelerometro() {
  Wire.beginTransmission(DIR_MPU);
  Wire.write(0x3D); // Registro inicial de ay
  Wire.endTransmission(false);
  Wire.requestFrom(DIR_MPU, (uint8_t)4, (uint8_t)true);

  int16_t ay = (Wire.read() << 8) | Wire.read();
  int16_t az = (Wire.read() << 8) | Wire.read();

  return atan2((float)ay, (float)-az) * (180.0 / PI);
}

void actualizarAnguloRoll(float dt) {
  Wire.beginTransmission(DIR_MPU);
  Wire.write(0x3D); // Desde ay (0x3D) hasta gx (0x44) son 8 bytes seguidos
  Wire.endTransmission(false);
  Wire.requestFrom(DIR_MPU, (uint8_t)8, (uint8_t)true);

  int16_t ay = (Wire.read() << 8) | Wire.read();
  int16_t az = (Wire.read() << 8) | Wire.read();
  Wire.read(); Wire.read(); // Descartar temperatura (0x41 y 0x42)
  int16_t gx = (Wire.read() << 8) | Wire.read();

  float rollAccel = atan2((float)ay, (float)-az) * (180.0 / PI);
  float velGyroX = (gx - offsetGx) / 131.0;

  // Filtro complementario: Cambiar + por - en velGyroX si vibra al moverse rápido
  anguloRoll = ALPHA * (anguloRoll + velGyroX * dt) + (1.0 - ALPHA) * rollAccel;
}

// --- Funciones de control ---

int calcularSalidaPID(PID &pid, float medicion, float dt) {
  float error = pid.objetivo - medicion;

  float proporcional = pid.kp * error;
  pid.acumulado += error * dt;
  float integral = pid.ki * pid.acumulado;
  float derivativo = pid.kd * ((error - pid.errorAnterior) / dt);

  float salida = proporcional + integral + derivativo;

  if (salida > 255.0) {
    salida = 255.0;
    pid.acumulado -= error * dt;
  } else if (salida < -255.0) {
    salida = -255.0;
    pid.acumulado -= error * dt;
  }

  pid.errorAnterior = error;

 
  return (int)constrain(salida, -255, 255);
}

// --- Funciones de motores ---

void configurarMotor(const Motor &m) {
  pinMode(m.pinA, OUTPUT);
  pinMode(m.pinB, OUTPUT);
  pinMode(m.pinPWM, OUTPUT);
  accionarMotor(m, 0);
}

void accionarMotor(const Motor &m, int velocidad) {
  if (velocidad > 0) {
    digitalWrite(m.pinA, LOW);
    digitalWrite(m.pinB, HIGH);
    analogWrite(m.pinPWM, velocidad);
  } else if (velocidad < 0) {
    digitalWrite(m.pinA, HIGH);
    digitalWrite(m.pinB, LOW);
    analogWrite(m.pinPWM, -velocidad);
  } else {
    digitalWrite(m.pinA, LOW);
    digitalWrite(m.pinB, LOW);
    analogWrite(m.pinPWM, 0);
  }
}