int pinEntrada = 36;   
int estadoActual = 0;
int estadoAnterior = 0;
bool vaso = 0;

void setup() {
  Serial.begin(115200);
  pinMode(pinEntrada, INPUT);
}

void loop() {
  estadoActual = digitalRead(pinEntrada);  
  
  if (estadoAnterior == HIGH && estadoActual == LOW) {
    vaso = 1;
    Serial.print("hay vaso = ");
    Serial.println(vaso);
  }
  estadoAnterior = estadoActual;
  vaso = 0;
  delay(10); 
}
