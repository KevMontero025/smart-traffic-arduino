/*
  Proyecto: Sistema Inteligente de Control de Tráfico en una Maqueta de Ciudad
  Curso: Arquitectura y Organización de Computadores

  Descripción:
  Este programa controla dos vías principales de una intersección:
  - Vía A
  - Vía B

  Funcionalidades incluidas:
  1. Lectura de 4 sensores de flujo vehicular (2 por vía)
  2. Cambio de luces según la cantidad de vehículos detectados
  3. Activación de paso peatonal mediante botón
  4. Visualización de datos en pantalla LCD
  5. Sistema de emergencia con prioridad para ambulancias o vehículos especiales

  Nota:
  Este código usa una LCD en modo de 4 bits con la librería LiquidCrystal.
*/

#include <LiquidCrystal.h>

// ---------------------------
// CONFIGURACIÓN DE LA LCD
// ---------------------------
// RS, E, D4, D5, D6, D7
LiquidCrystal lcd(7, 8, 9, 10, 11, 12);

// ---------------------------
// PINES DE LOS SEMÁFOROS
// ---------------------------
// Semáforo Vía A
const int rojoA = 2;
const int amarilloA = 3;
const int verdeA = 4;

// Semáforo Vía B
const int rojoB = 5;
const int amarilloB = 6;
const int verdeB = 13;

// ---------------------------
// PINES DE ENTRADA
// ---------------------------
// Sensores de flujo vehicular
const int sensorA1 = A0;
const int sensorA2 = A1;
const int sensorB1 = A2;
const int sensorB2 = A3;

// Botón peatonal
const int botonPeatonal = A4;

// Botón de emergencia
const int botonEmergencia = A5;

// ---------------------------
// VARIABLES GLOBALES
// ---------------------------
int traficoA = 0;
int traficoB = 0;

bool solicitudPeatonal = false;
bool modoEmergencia = false;

// Tiempos base de semáforo en milisegundos
int tiempoVerdeBase = 3000;
int tiempoAmarillo = 1500;

// ----------------------------------------------------
// FUNCIÓN: setup()
// Se ejecuta una sola vez al iniciar el Arduino
// ----------------------------------------------------
void setup() {
  // Configuración de pines de salida
  pinMode(rojoA, OUTPUT);
  pinMode(amarilloA, OUTPUT);
  pinMode(verdeA, OUTPUT);

  pinMode(rojoB, OUTPUT);
  pinMode(amarilloB, OUTPUT);
  pinMode(verdeB, OUTPUT);

  // Configuración de pines de entrada
  pinMode(sensorA1, INPUT);
  pinMode(sensorA2, INPUT);
  pinMode(sensorB1, INPUT);
  pinMode(sensorB2, INPUT);

  pinMode(botonPeatonal, INPUT);
  pinMode(botonEmergencia, INPUT);

  // Inicialización de pantalla LCD
  lcd.begin(16, 2);
  lcd.clear();
  lcd.print("Sistema Trafico");
  lcd.setCursor(0, 1);
  lcd.print("Iniciando...");
  delay(2000);

  // Estado inicial seguro
  todosEnRojo();
}

// ----------------------------------------------------
// FUNCIÓN: loop()
// Se ejecuta continuamente
// ----------------------------------------------------
void loop() {
  // Leer sensores y botones
  leerSensores();
  leerBotones();

  // Si hay emergencia, tiene prioridad
  if (modoEmergencia) {
    activarModoEmergencia();
    return;
  }

  // Si un peatón presionó el botón, se atiende primero
  if (solicitudPeatonal) {
    activarPasoPeatonal();
    solicitudPeatonal = false;
    return;
  }

  // Decidir cuál vía tiene más tráfico
  if (traficoA >= traficoB) {
    cicloViaA();
    cicloViaB();
  } else {
    cicloViaB();
    cicloViaA();
  }
}

// ----------------------------------------------------
// FUNCIÓN: leerSensores()
// Lee el estado de los 4 sensores vehiculares
// ----------------------------------------------------
void leerSensores() {
  traficoA = 0;
  traficoB = 0;

  // Suma vehículos detectados en la Vía A
  if (digitalRead(sensorA1) == HIGH) {
    traficoA++;
  }
  if (digitalRead(sensorA2) == HIGH) {
    traficoA++;
  }

  // Suma vehículos detectados en la Vía B
  if (digitalRead(sensorB1) == HIGH) {
    traficoB++;
  }
  if (digitalRead(sensorB2) == HIGH) {
    traficoB++;
  }

  mostrarEstadoLCD();
}

// ----------------------------------------------------
// FUNCIÓN: leerBotones()
// Revisa si se presionó el botón peatonal o emergencia
// ----------------------------------------------------
void leerBotones() {
  if (digitalRead(botonPeatonal) == HIGH) {
    solicitudPeatonal = true;
  }

  if (digitalRead(botonEmergencia) == HIGH) {
    modoEmergencia = true;
  }
}

// ----------------------------------------------------
// FUNCIÓN: mostrarEstadoLCD()
// Muestra en la LCD la cantidad de tráfico por vía
// ----------------------------------------------------
void mostrarEstadoLCD() {
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Via A:");
  lcd.print(traficoA);
  lcd.print(" Via B:");
  lcd.print(traficoB);

  lcd.setCursor(0, 1);

  if (modoEmergencia) {
    lcd.print("Modo Emergencia");
  } else if (solicitudPeatonal) {
    lcd.print("Paso Peatonal");
  } else {
    lcd.print("Control Normal");
  }
}

// ----------------------------------------------------
// FUNCIÓN: calcularTiempoVerde()
// Ajusta el tiempo verde según la cantidad de tráfico
// ----------------------------------------------------
int calcularTiempoVerde(int trafico) {
  // Tiempo base + incremento según vehículos detectados
  return tiempoVerdeBase + (trafico * 2000);
}

// ----------------------------------------------------
// FUNCIÓN: todosEnRojo()
// Pone ambos semáforos en rojo
// ----------------------------------------------------
void todosEnRojo() {
  digitalWrite(rojoA, HIGH);
  digitalWrite(amarilloA, LOW);
  digitalWrite(verdeA, LOW);

  digitalWrite(rojoB, HIGH);
  digitalWrite(amarilloB, LOW);
  digitalWrite(verdeB, LOW);
}

// ----------------------------------------------------
// FUNCIÓN: cicloViaA()
// Da paso a la Vía A y detiene la Vía B
// ----------------------------------------------------
void cicloViaA() {
  int tiempoVerdeA = calcularTiempoVerde(traficoA);

  // Vía A en verde, Vía B en rojo
  digitalWrite(rojoA, LOW);
  digitalWrite(amarilloA, LOW);
  digitalWrite(verdeA, HIGH);

  digitalWrite(rojoB, HIGH);
  digitalWrite(amarilloB, LOW);
  digitalWrite(verdeB, LOW);

  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Via A: VERDE");
  lcd.setCursor(0, 1);
  lcd.print("Tiempo:");
  lcd.print(tiempoVerdeA / 1000);
  lcd.print(" seg");

  delay(tiempoVerdeA);

  // Cambio a amarillo en Vía A
  digitalWrite(verdeA, LOW);
  digitalWrite(amarilloA, HIGH);

  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Via A: AMARILLO");
  delay(tiempoAmarillo);

  // Pasar a rojo
  digitalWrite(amarilloA, LOW);
  digitalWrite(rojoA, HIGH);
}

// ----------------------------------------------------
// FUNCIÓN: cicloViaB()
// Da paso a la Vía B y detiene la Vía A
// ----------------------------------------------------
void cicloViaB() {
  int tiempoVerdeB = calcularTiempoVerde(traficoB);

  // Vía B en verde, Vía A en rojo
  digitalWrite(rojoB, LOW);
  digitalWrite(amarilloB, LOW);
  digitalWrite(verdeB, HIGH);

  digitalWrite(rojoA, HIGH);
  digitalWrite(amarilloA, LOW);
  digitalWrite(verdeA, LOW);

  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Via B: VERDE");
  lcd.setCursor(0, 1);
  lcd.print("Tiempo:");
  lcd.print(tiempoVerdeB / 1000);
  lcd.print(" seg");

  delay(tiempoVerdeB);

  // Cambio a amarillo en Vía B
  digitalWrite(verdeB, LOW);
  digitalWrite(amarilloB, HIGH);

  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Via B: AMARILLO");
  delay(tiempoAmarillo);

  // Pasar a rojo
  digitalWrite(amarilloB, LOW);
  digitalWrite(rojoB, HIGH);
}

// ----------------------------------------------------
// FUNCIÓN: activarPasoPeatonal()
// Detiene ambas vías temporalmente para paso peatonal
// ----------------------------------------------------
void activarPasoPeatonal() {
  todosEnRojo();

  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Paso Peatonal");
  lcd.setCursor(0, 1);
  lcd.print("Cruce Seguro");

  delay(4000);
}

// ----------------------------------------------------
// FUNCIÓN: activarModoEmergencia()
// Prioriza el paso de un vehículo de emergencia
// ----------------------------------------------------
void activarModoEmergencia() {
  // Ambas vías en rojo al inicio
  todosEnRojo();

  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("EMERGENCIA");
  lcd.setCursor(0, 1);
  lcd.print("Prioridad activa");
  delay(2000);

  // En este ejemplo se da prioridad a la Vía A
  digitalWrite(rojoA, LOW);
  digitalWrite(verdeA, HIGH);
  digitalWrite(rojoB, HIGH);

  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Ambulancia Via A");
  lcd.setCursor(0, 1);
  lcd.print("Paso liberado");

  delay(5000);

  // Finaliza la emergencia y vuelve a estado normal
  digitalWrite(verdeA, LOW);
  digitalWrite(rojoA, HIGH);
  digitalWrite(rojoB, HIGH);

  modoEmergencia = false;
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Fin Emergencia");
  delay(1500);
}
