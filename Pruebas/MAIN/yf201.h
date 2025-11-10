#ifndef yf201                //esto evita incluciones multiples
#define yf201
#define sensorYF 15  // Pin de señal del YF-201

#include <Arduino.h> //activar si es necesario solo si me da errores de tipo "'Serial' was not declared in this scope

float flujoAcumulado = 0;
volatile unsigned char contadorPulsos = 0;  // Variable que aumenta con cada pulso
unsigned long tiempoAnterior = 0;
float factorCalibracion = 4.5;  // Ajustar según pruebas
float flujo = 0.0;
float volumenTotal = 0.0;

// Variables para seguridad
unsigned long ultimoFlujo = 0;             // Guarda el último momento donde hubo flujo
const unsigned long tiempoMaximo = 3000;   // Tiempo máximo sin flujo (ms)
bool fallaSensor = false;                  // Indica si hubo falla

void contarPulso() {
  contadorPulsos++;  // Se ejecuta cada vez que hay un flanco de subida
  ultimoFlujo = millis();  // Actualiza el tiempo del último flujo
}

void setupYF() {
  pinMode(sensorYF, INPUT_PULLUP);  // Entrada digital con pull-up
  attachInterrupt(digitalPinToInterrupt(sensorYF), contarPulso, RISING);  // Interrupción por flanco positivo
  tiempoAnterior = millis();
  ultimoFlujo = millis();
}

float lecturaYF() {
  unsigned long tiempoActual = millis();
  
  if (tiempoActual - tiempoAnterior >= 1000) {  // cada 1 segundo
    flujo = (contadorPulsos / factorCalibracion); // L/min aproximado
    flujo = flujo / 60.0;                         // convertir a L/s
    volumenTotal += flujo;                        // acumular volumen

    contadorPulsos = 0;
    tiempoAnterior = tiempoActual;
        
    if ((millis() - ultimoFlujo) > tiempoMaximo) {      // Detecta si hay falla: si pasan más de X segundos sin flujo
      fallaSensor = true;
    } else {
      fallaSensor = false;
    }
  }
  return volumenTotal;
}


bool hayFallaFlujo() {    // función para consultar si hay falla
  return fallaSensor;
}


void reiniciarYF() {      // Reinicia para comenzar otra medición
  volumenTotal = 0;
  fallaSensor = false;
}

#endif //cierra el .h para evitar saturacion
