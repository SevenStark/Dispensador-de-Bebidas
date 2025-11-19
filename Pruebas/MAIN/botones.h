#ifndef botones
#define botones

#define tamaño1 32
#define tamaño2 22
#define tamaño3 23

#define vasoPequeño 6000   // 7 oz     
#define vasoMediano 10000   // 11 oz     
#define vasoGrande  15000   // 16 oz


float cantidad() {
  float seleccion;
  if(digitalRead(tamaño1) == LOW){
    delay(5);                                          //evita rebotes de los botones
    seleccion = vasoPequeño;
  }
  else if(digitalRead(tamaño2) == LOW){
    delay(5);                                          //evita rebotes de los botones
    seleccion = vasoMediano;
  }
  else if(digitalRead(tamaño3) == LOW){
    delay(5);                                          //evita rebotes de los botones
    seleccion = vasoGrande;
  }
  else {
    seleccion = 0;
  }
  return seleccion;
}

void setupBotones() {
  pinMode(tamaño1, INPUT_PULLUP);
  pinMode(tamaño2, INPUT_PULLUP);
  pinMode(tamaño3, INPUT_PULLUP);
}

#endif
