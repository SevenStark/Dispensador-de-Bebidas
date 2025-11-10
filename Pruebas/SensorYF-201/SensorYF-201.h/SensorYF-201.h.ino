#define sensorYF 15  // Pin de señal del YF-201
volatile unsigned char contadorPulsos = 0;  // Variable que aumenta con cada pulso
unsigned long tiempoAnterior = 0;

void contarPulso() {
  contadorPulsos++;  // Se ejecuta cada vez que hay un flanco de subida
}

void declaracionYF() {// *** EL SEPTUP DEBO PASARLO A UN SOLO ARCHIVO POR QUE LA TARJETA SOLO LEE UN VOID SEPTUP()
  Serial1.begin(115200);
  pinMode(sensorYF, INPUT_PULLUP);  // Entrada digital con pull-up
  attachInterrupt(digitalPinToInterrupt(sensorYF), contarPulso, RISING);  // Interrupción por flanco positivo
}

void lecturaYF() {
  unsigned long tiempoActual = millis();
  
  if (tiempoActual - tiempoAnterior >= 1000) {
    tiempoAnterior = tiempoActual;
    unsigned char pulsos;
    noInterrupts();
    pulsos = contadorPulsos;
    contadorPulsos = 0;
    interrupts();    
    float flujo = (float)pulsos / 7.5; // Calcula L/min 
    Serial1.println(flujo, 2); //*** ESTO ES UNA BANDERA (BORRAR,BORRAR,BORRAR)
  }
}
