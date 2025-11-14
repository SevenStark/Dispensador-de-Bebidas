#ifndef vaso
#define vaso
int pinEntrada = 34;   
bool pin = 0;

void setupVaso() {
  Serial.begin(115200);
  pinMode(pinEntrada, INPUT);
}

bool loopVaso() {
  pin = digitalRead(pinEntrada); 
  Serial.println("Hay vaso ? 0 = SI / 1 = NO:  "+ String(pin)); 
  return pin;
}


#endif
