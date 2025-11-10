//#include "yf201.h"
#include "bombas.h"
//#include "vaso.h"
#include "color.h"
//#include "botones.h"

void setup() {
  Serial.begin(115200);
  //setupYF();                //llamada del "setup" del sensor YF
  setupBombas();            //llamada del "setup" de las bombas
  //setupVaso();              //llamada del "setup" que detecta si hay vaso o no
  setupColor();             //llamada del "setup" que detecta que color se escogio
  //setupBotones();           //llamada del "setup" que detecta que cantidad se escogio
}

void loop() {
   
   char contenedor = gaseosa();
   desactivarBomba(contenedor);
   if(gaseosa() != 0){
      activarBomba(contenedor);
   }  
}
