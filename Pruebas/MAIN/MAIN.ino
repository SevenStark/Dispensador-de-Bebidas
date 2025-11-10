//********RECORDAR BORRAR TODAS LAS DEPURACIONES EN PRODUCCION PARA LIBERAR ESPACIO ***********

#include "yf201.h"
#include "bombas.h"
//#include "vaso.h"
#include "color.h"
#include "botones.h"

float vaso = 0;           //este guarda la la seleccion del vaso
bool dispensando = false; // bandera para que no se pueda selccionar otra gaseosa mientras se dispensa

void setup() {
  Serial.begin(115200);
  setupYF();                //llamada del "setup" del sensor YF
  setupBombas();            //llamada del "setup" de las bombas
  //setupVaso();              //llamada del "setup" que detecta si hay vaso o no
  setupColor();             //llamada del "setup" que detecta que color se escogio
  setupBotones();           //llamada del "setup" que detecta que cantidad se escogio
}

void loop() {   
   char recipiente = gaseosa();
   float litros = lecturaYF();
   float boton = cantidad();

   if (!dispensando && boton > 0){      //determina si se selecciono o no un vaso y usa la bandera para no dejar escoger otro mientras esta dispensandose
      vaso = boton;
      Serial.print("Vaso seleccionado: ");
      Serial.println(vaso);
      
   }
     
   if(recipiente != 0 && litros < vaso && vaso > 0 && !hayFallaFlujo()){
      activarBomba(recipiente);
      dispensando = true;       //bloquea que no se pueda seleccionar otro vaso mientras se este sirviendo 
   }  
   else if ((litros >= vaso || hayFallaFlujo()) && dispensando ) {
      desactivarBomba(recipiente);
      dispensando = false; // libera la seleccion del tamaño
      
      if (hayFallaFlujo()) {
        Serial.println("Falla en el sensor de flujo: bomba apagada por seguridad.");
      } else {
        Serial.println("DISFRUTA TU BEBIDA... !");
      }

      reiniciarYF(); // reinicia valores para el siguiente ciclo
   }
}
