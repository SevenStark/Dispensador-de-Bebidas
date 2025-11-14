#define sensorYF 15  // Pin de señal del YF-201
volatile unsigned char contadorPulsos = 0;  // Variable que aumenta con cada pulso
unsigned long tiempoAnterior = 0;
#define c 18

void contarPulso() {
  contadorPulsos++;  // Se ejecuta cada vez que hay un flanco de subida
}

void setup() {// *** EL SEPTUP DEBO PASARLO A UN SOLO ARCHIVO POR QUE LA TARJETA SOLO LEE UN VOID SEPTUP()
  Serial.begin(115200);
  pinMode(sensorYF, INPUT_PULLUP);  // Entrada digital con pull-up
  attachInterrupt(digitalPinToInterrupt(sensorYF), contarPulso, RISING);  // Interrupción por flanco positivo
  pinMode(c, OUTPUT); 
  digitalWrite(c, HIGH);
}

void loop() {
  unsigned long tiempoActual = millis();
  
  if (tiempoActual - tiempoAnterior >= 500) {
    tiempoAnterior = tiempoActual;
    unsigned char pulsos;
    noInterrupts();
    pulsos = contadorPulsos;
    Serial.println(pulsos);
    contadorPulsos = 0;
    interrupts();    
    float flujo = (float)pulsos / 7.5; // Calcula L/min 

  }
}
