#ifndef vaso
#include vaso
int pinEntrada = 36;   
int estadoActual = 0;
int estadoAnterior = 0;
bool vaso = 0;

void hayVaso() {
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
void setupVaso() {
  Serial.begin(115200);
  pinMode(pinEntrada, INPUT);
}

#endif
