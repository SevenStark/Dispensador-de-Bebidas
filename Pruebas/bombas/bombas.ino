#define a 16           //pines ENA o ENB para activar las bombas
#define b 17
#define c 18
#define d 19
//#define e 21

void activarBomba(char bomba){
  digitalWrite(bomba, HIGH);
  delay(2000);
}

void desactivarBomba(char bomba){
  digitalWrite(bomba, LOW);
  delay(2000);
}

void setup() {
  Serial.begin(115200);
  pinMode(a, OUTPUT);    //definiendo los pines como salida 
  pinMode(b, OUTPUT);
  pinMode(c, OUTPUT);
  pinMode(d, OUTPUT);
  //pinMode(e, OUTPUT);
  digitalWrite(a, LOW);  // inicializandolas apagadas
  digitalWrite(b, LOW);
  digitalWrite(c, LOW);
  digitalWrite(d, LOW);
  //digitalWrite(e, LOW);
}

void loop() {   
   for (char letra = a; letra <= d; letra++) {
    activarBomba(letra);
    desactivarBomba(letra);
  }  
}
