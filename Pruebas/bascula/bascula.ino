#include "HX711.h"

// Pines donde conectaste el HX711
#define DOUT_PIN 4  // DT → D4 (GPIO4)
#define CLK_PIN 5   // CLK → D5 (GPIO5)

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

void setup() {
  Serial.begin(115200);
  balanza.begin(DOUT_PIN, CLK_PIN);
  balanza.set_scale(11.4444444444444444);  // Tu factor de escala inicial
  balanza.tare();         // Establece tara al encender

  calcularCalibracion();

  Serial.println("Balanza lista. Envía 't' para tarear.");
  delay(1500);
}

void loop() {
  if (balanza.is_ready()) {
    float lecturaCruda = balanza.get_units(10);

    // Aplicar tara manual
    float lecturaNeta = lecturaCruda - valorTara;

    // Zona muerta: ignorar valores pequeños
    if (lecturaNeta > -3 && lecturaNeta < 3) {
      lecturaNeta = 0;
    }

    // Calcular peso usando la regresión
    float peso = pendiente * lecturaNeta + intercepto;
    if (peso < 0) peso = 0;  // evitar negativos

    Serial.print("Lectura: ");
    Serial.print(lecturaCruda);
    Serial.print(" | Peso: ");
    Serial.print(peso, 2);
    Serial.println(" g");
  } else {
    Serial.println("Esperando HX711...");
  }

  // Leer comandos desde Serial
  if (Serial.available()) {
    char comando = Serial.read();
    if (comando == 't') {
      valorTara = balanza.get_units(25);  // Guardar lectura actual como tara
      Serial.println("¡Tara aplicada!");
    }
  }
delay(300);
}
