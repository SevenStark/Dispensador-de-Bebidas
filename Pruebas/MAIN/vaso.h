#ifndef vaso
#define vaso
int pinEntrada = 36;   
int estadoActual = 0;
int estadoAnterior = 0;
char confirmacion;
char hayVaso() {
  estadoActual = digitalRead(pinEntrada);  
  
  if (estadoAnterior == HIGH && estadoActual == LOW) {
    confirmacion = 'y';
    Serial.print("hay vaso = ");
    Serial.println(vaso);
  }
  estadoAnterior = estadoActual;
  confirmacion = 'n';
  delay(10);
  return confirmacion; 
}
void setupVaso() {
  Serial.begin(115200);
  pinMode(pinEntrada, INPUT);
}

#endif
