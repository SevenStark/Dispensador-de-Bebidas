#ifndef bombas
#define bombas

#define a 16           //pines ENA o ENB para activar las bombas
#define b 17
#define c 18
#define d 19
#define e 21

void desactivarBomba(char bomba){
  digitalWrite(bomba, LOW);
}
void activarBomba(char bomba){
  digitalWrite(bomba, HIGH);
}
void activarSolo(char bomba){
  desactivarBomba(a);
  desactivarBomba(b);
  desactivarBomba(c);
  desactivarBomba(d);
  desactivarBomba(e);
  
  if (bomba != 0){
    activarBomba(bomba);
  }
}

void setupBombas() {
  pinMode(a, OUTPUT);    //definiendo los pines como salida 
  pinMode(b, OUTPUT);
  pinMode(c, OUTPUT);
  pinMode(d, OUTPUT);
  pinMode(e, OUTPUT);
  digitalWrite(a, LOW);  // inicializandolas apagadas
  digitalWrite(b, LOW);
  digitalWrite(c, LOW);
  digitalWrite(d, LOW);
  digitalWrite(e, LOW);
}

#endif
