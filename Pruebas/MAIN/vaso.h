#ifndef vaso
#define vaso
int pinEntrada = 34;   
String pin;

void setupVaso() {
  Serial.begin(115200);
  pinMode(pinEntrada, INPUT);
}

String loopVaso() {
  bool pinLector = digitalRead(pinEntrada);
  
  if (pinLector == 0){
    pin = "SI"; 
  }
  else{
    pin = "NO";
  }
  Serial.println("Hay vaso?  "+ String(pin)); 
  return pin;
}


#endif
