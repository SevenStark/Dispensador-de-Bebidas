#ifndef color
#define color
#define detectorColor 39

char gaseosa(){
  char detectar;
  byte ldr = analogRead(detectorColor)/30;
  
  if (ldr >=85 && ldr <=95){
    detectar = a;// no poner comillas
  }else if (ldr >=96 && ldr <=105){
    detectar = b;//no poner comillas
  }else if (ldr >=106 && ldr <=113){
    detectar = c;//no poner comillas
  }else if (ldr >=115 && ldr <=124){
    detectar = d;//no poner comillas
  }else if (ldr >=125 && ldr >=130){
    detectar = e;//no poner comillas
  }else {
    detectar = 0;
  }
  
  return detectar;
}

void setupColor() {
  pinMode(detectorColor, INPUT);
}

#endif
