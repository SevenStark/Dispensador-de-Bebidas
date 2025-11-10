#ifndef botones
#define botones
#define tamaño1 23
#define tamaño2 22
#define tamaño3 32
int seleccion;

int cantidad() {
  if(tamaño1 == HIGH){
    seleccion = 100;
  }
  if(tamaño2 == HIGH){
    seleccion = 200;
  }
  if(tamaño3 == HIGH){
    seleccion = 300;
  }
  return seleccion;
}

void setupBotones() {
  Serial.begin(115200);
  pinMode(tamaño1, INPUT_PULLUP);
  pinMode(tamaño2, INPUT_PULLUP);
  pinMode(tamaño3, INPUT_PULLUP);
}

#endif
