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
  delay(5); //antirrebotes
  
  if (pinLector == 0){
    pin = "SI"; 
  }
  else{
    pin = "NO";
  } 
  return pin;
}


#endif
