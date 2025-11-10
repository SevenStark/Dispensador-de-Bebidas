int pinEntrada = 36;     // Pin digital donde llega la señal
int estadoActual = 0;
int estadoAnterior = 0;
int contador = 0;

void setup() {
  Serial.begin(115200);
  pinMode(pinEntrada, INPUT);
}

void loop() {
  estadoActual = digitalRead(pinEntrada);  // Leer el estado actual del pin

  // Detectar transición de 1 a 0
  if (estadoAnterior == HIGH && estadoActual == LOW) {
    contador++;
    Serial.print("Transicion detectada. Contador = ");
    Serial.println(contador);
  }

  // Actualizar el estado anterior
  estadoAnterior = estadoActual;

  delay(10); // Pequeño retardo para evitar rebotes
}
