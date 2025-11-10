#ifndef botones
#define botones
#define tamaño1 23
#define tamaño2 22
#define tamaño3 32
char boton;

char seleccion() {
  if(tamaño1 == HIGH){
    boton = 'a'
  }
  if(tamaño1 == HIGH){
    boton = 'b'
  }
  if(tamaño1 == HIGH){
    boton = 'c'
  }
  return boton;
}

void setupBotones() {
  Serial.begin(115200);
  pinMode(tamaño1, INPUT_PULLUP);
  pinMode(tamaño2, INPUT_PULLUP);
  pinMode(tamaño3, INPUT_PULLUP);
}

#endif
