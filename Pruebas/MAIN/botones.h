#ifndef botones
#define botones

#define tamaño1 32
#define tamaño2 22
#define tamaño3 23

#define vasoPequeño 4.50   // 7 oz     
#define vasoMediano 6.80   // 11 oz     
#define vasoGrande  4.73   // 16 oz


float cantidad() {
  float seleccion;
  if(digitalRead(tamaño1) == LOW){
    delay(5);                                          //evita rebotes de los botones
    seleccion = vasoPequeño;
    Serial.println("SE SELECCIONO EL VASO PEQUEÑO");
  }
  else if(digitalRead(tamaño2) == LOW){
    delay(5);                                          //evita rebotes de los botones
    seleccion = vasoMediano;
    Serial.println("SE SELECCIONO EL VASO MEDIANO");
  }
  else if(digitalRead(tamaño3) == LOW){
    delay(5);                                          //evita rebotes de los botones
    seleccion = vasoGrande;
     Serial.println("SE SELECCIONO EL VASO GRANDE");
  }
  else {
    seleccion = 0;
     Serial.println("NINGUN VASO SELECCIONADO");
  }
  return seleccion;
}

void setupBotones() {
  pinMode(tamaño1, INPUT_PULLUP);
  pinMode(tamaño2, INPUT_PULLUP);
  pinMode(tamaño3, INPUT_PULLUP);
}

#endif
