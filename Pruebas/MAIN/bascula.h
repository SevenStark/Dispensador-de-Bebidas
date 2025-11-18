#ifndef bascula
#define bascula
#include "HX711.h"

// Pines donde conectaste el HX711
#define DOUT_PIN 4  // DT → D4 (GPIO4)
#define CLK_PIN 5   // CLK → D5 (GPIO5)

float turmeque = 0;

HX711 balanza;

// Variables para regresión lineal
const int numPuntos = 5;
float pesos[numPuntos] = { 0, 100, 200, 300, 400 };            // g
float lecturas[numPuntos] = { 0, 8000, 16000, 24000, 32000 };  // lectura cruda

float pendiente = 1.0;
float intercepto = 0.0;
float valorTara = 0.0;

void calcularCalibracion() {
  float sumaX = 0, sumaY = 0, sumaXY = 0, sumaX2 = 0;

  for (int i = 0; i < numPuntos; i++) {
    sumaX += lecturas[i];
    sumaY += pesos[i];
    sumaXY += lecturas[i] * pesos[i];
    sumaX2 += lecturas[i] * lecturas[i];
  }

  float n = numPuntos;
  pendiente = (n * sumaXY - sumaX * sumaY) / (n * sumaX2 - sumaX * sumaX);
  intercepto = (sumaY - pendiente * sumaX) / n;
}

void setupBascula() {
  balanza.begin(DOUT_PIN, CLK_PIN);
  balanza.set_scale(11.4444444444444444);  // Tu factor de escala inicial
  balanza.tare();                          // Establece tara al encender

  calcularCalibracion();

  Serial.println("Balanza lista. Envía 't' para tarear.");
}

float pesaje() {
  if (balanza.is_ready()) {
    float lecturaCruda = balanza.get_units(2);    
    float lecturaNeta = lecturaCruda - valorTara;     // Aplicar tara manual

    
    if (lecturaNeta > -3 && lecturaNeta < 3) {        // Zona muerta: ignorar valores pequeños
      lecturaNeta = 0;
    }

    
    float peso = pendiente * lecturaNeta + intercepto;    // Calcular peso usando la regresión
    if (peso < 0) peso = 0;                               // evitar negativos

    //Serial.print("Lectura: ");
    //Serial.print(lecturaCruda);
    //Serial.print(" | Peso: ");
    //Serial.print(peso, 2);
    //Serial.println(" g");
  } else {
    //Serial.println("Esperando HX711...");
  }

  // Leer comandos desde Serial
  if (Serial.available()) {
    char comando = Serial.read();
    if (comando == 't') {
      valorTara = balanza.get_units(5);  // Guardar lectura actual como tara (ESTABA EN 25)
      Serial.println("¡Tara aplicada!");
    }
  }
  return turmeque;

}
#endif
