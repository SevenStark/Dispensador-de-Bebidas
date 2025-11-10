#ifndef yf201                //esto evita incluciones multiples
#define yf201
#define sensorYF 15  // Pin de señal del YF-201

float flujoAcumulado;
int flujo;
volatile unsigned char contadorPulsos = 0;  // Variable que aumenta con cada pulso
unsigned long tiempoAnterior = 0;

void contarPulso() {
  contadorPulsos++;  // Se ejecuta cada vez que hay un flanco de subida
}

void setupYF() {// *** EL SEPTUP DEBO PASARLO A UN SOLO ARCHIVO POR QUE LA TARJETA SOLO LEE UN VOID SEPTUP()
  Serial.begin(115200);
  pinMode(sensorYF, INPUT_PULLUP);  // Entrada digital con pull-up
  attachInterrupt(digitalPinToInterrupt(sensorYF), contarPulso, RISING);  // Interrupción por flanco positivo
}

float lecturaYF() {
  unsigned long tiempoActual = millis();
  flujoAcumulado = 0;
  if (tiempoActual - tiempoAnterior >= 1000) {
    tiempoAnterior = tiempoActual;
    unsigned char pulsos;
    noInterrupts();
    pulsos = contadorPulsos;
    contadorPulsos = 0;
    interrupts();    
    flujo = (float)pulsos / 7.5; // Calcula L/min 
    flujoAcumulado = flujo + flujoAcumulado;
  }
  
  return flujoAcumulado;
}
#endif //cierra el .h par evitar saturacion
