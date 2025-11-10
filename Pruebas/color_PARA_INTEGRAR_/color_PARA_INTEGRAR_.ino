#define color 39
char gaseosa = 0;
int ficha = 0;

char detectar(){
  int x = analogRead(color);
  ficha = x/30;    
  delay(1000);
  if (ficha >=80  && ficha <=91){
    gaseosa = 'a';
  }
  if (ficha >=92  && ficha <=98){
    gaseosa = 'b';
  }
  if (ficha >=99  && ficha <=105){
    gaseosa = 'c';
  }
  if (ficha >=109  && ficha <=113){
    gaseosa = 'd';
  }
  if (ficha >=114  && ficha <=120){
    gaseosa = 'e';
  }
  if (ficha >=106  && ficha <=108){
    gaseosa = 'x';
  }
  return gaseosa;
}

void setup() {
  Serial.begin(115200);
  pinMode(color, INPUT);
}
void loop(){
  Serial.println(detectar());
}
