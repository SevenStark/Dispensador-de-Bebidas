//#ifndef vaso
//#include vaso
int pinEntrada = 34;   
bool pin = 0;

void setup() {
  Serial.begin(115200);
  pinMode(pinEntrada, INPUT);
}

void loop() {
  pin = digitalRead(pinEntrada); 
  Serial.println(pin); 
}


//#endif
