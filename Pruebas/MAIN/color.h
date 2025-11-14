#ifndef color
#define color
#define detectorColor 39

char gaseosa(){
  char detectar;
  byte ldr = analogRead(detectorColor)/30;
  delay(100);// para que no hayan picos en las lecturas de la LDR
  
  if (ldr >=85 && ldr <=95){
    detectar = a;// no poner comillas
    Serial.println("Gaseosa escogida (1) ---> A");//BORRAR
  }else if (ldr >=96 && ldr <=105){
    detectar = b;//no poner comillas
    Serial.println("Gaseosa escogida (2) ---> B");//BORRAR
  }else if (ldr >=106 && ldr <=113){
    detectar = c;//no poner comillas
    Serial.println("Gaseosa escogida (3) ---> C");//BORRAR
  }else if (ldr >=115 && ldr <=124){
    detectar = d;//no poner comillas
    Serial.println("Gaseosa escogida (4) ---> D");//BORRAR
  }else if (ldr >=125 && ldr >=130){
    detectar = e;//no poner comillas
    Serial.println("Gaseosa escogida (5) ---> E");//BORRAR
  }else {
    detectar = 0;
    Serial.println("!!! NINIGUNA GASEOSA ESCOGIDA ¡¡¡");//BORRAR
  }
  
  return detectar;
}

void setupColor() {
  pinMode(detectorColor, INPUT);
}

#endif
