#ifndef botones
#define botones

#define tamaño1 23
#define tamaño2 22
#define tamaño3 32

#define vasoPequeño 0.207   // 7 oz     // toca calibrar los vasos (teer en cuenta que la manguera 
#define vasoMediano 0.325   // 11 oz    // acumula liquido asi que hay que apagarla unpoco antes 
#define vasoGrande  0.473   // 16 oz


float cantidad() {
  float seleccion;
  if(digitalRead(tamaño1) == LOW){
    delay(50);                                          //evita rebotes de los botones
    seleccion = vasoPequeño;
    Serial.println("SE SELECCIONO EL VASO PEQUEÑO");
  }
  else if(digitalRead(tamaño2) == LOW){
    delay(50);                                          //evita rebotes de los botones
    seleccion = vasoMediano;
    Serial.println("SE SELECCIONO EL VASO MEDIANO");
  }
  else if(digitalRead(tamaño3) == LOW){
    delay(50);                                          //evita rebotes de los botones
    seleccion = vasoGrande;
     Serial.println("SE SELECCIONO EL VASO GRANDE");
  }
  else{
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
