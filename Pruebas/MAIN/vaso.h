#ifndef vaso
#define vaso

int pinEntrada = 36;     // Pin digital donde llega la señal
int estadoActual = 0;
int estadoAnterior = 0;
int contador = 0;

void setupVaso() {
  pinMode(pinEntrada, INPUT);
}

void loop() {
  estadoActual = digitalRead(pinEntrada);  // Leer el estado actual del pin
  
  if (estadoAnterior == HIGH && estadoActual == LOW) {      // Detectar transición de 1 a 0
    contador++;
    Serial.print("Vaso detectado = ");
    Serial.println(contador);
  }

  // Actualizar el estado anterior
  estadoAnterior = estadoActual;

  delay(10); // Pequeño retardo para evitar rebotes


#endif
