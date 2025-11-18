#ifndef bombas
#define bombas

#define A 16           //pines ENA o ENB para activar las bombas
#define B 17
#define C 18
#define D 19
#define E 21

void desactivarBomba(uint8_t bomba){
  digitalWrite(bomba, LOW);
}
void activarBomba(uint8_t bomba){
  digitalWrite(bomba, HIGH);
}
void activarSolo(char bomba){
  desactivarBomba(A);
  desactivarBomba(B);
  desactivarBomba(C);
  desactivarBomba(D);
  desactivarBomba(E);
  
  if (bomba != 0){
    activarBomba(bomba);
  }
}

void setupBombas() {
  pinMode(A, OUTPUT);    //definiendo los pines como salida 
  pinMode(B, OUTPUT);
  pinMode(C, OUTPUT);
  pinMode(D, OUTPUT);
  pinMode(E, OUTPUT);
  digitalWrite(A, LOW);  // inicializandolas apagadas
  digitalWrite(B, LOW);
  digitalWrite(C, LOW);
  digitalWrite(D, LOW);
  digitalWrite(E, LOW);
}

#endif
