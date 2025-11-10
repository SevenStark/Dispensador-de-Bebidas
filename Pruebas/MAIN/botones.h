#ifndef botones
#define botones

#define tamaño1 23
#define tamaño2 22
#define tamaño3 32

#define vasoPequeño 3.20   // 7 oz     //1.50 esta bien pero en realidad el sensor conto 1.67 
#define vasoMediano 3.25   // 11 oz     
#define vasoGrande  4.73   // 16 oz


float cantidad() {
  float seleccion;
  if(digitalRead(tamaño1) == LOW){
    delay(10);                                          //evita rebotes de los botones
    seleccion = vasoPequeño;
    Serial.println("SE SELECCIONO EL VASO PEQUEÑO");
  }
  else if(digitalRead(tamaño2) == LOW){
    delay(10);                                          //evita rebotes de los botones
    seleccion = vasoMediano;
    Serial.println("SE SELECCIONO EL VASO MEDIANO");
  }
  else if(digitalRead(tamaño3) == LOW){
    delay(10);                                          //evita rebotes de los botones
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
