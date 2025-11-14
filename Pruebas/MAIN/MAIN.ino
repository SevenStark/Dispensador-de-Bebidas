//********RECORDAR BORRAR TODAS LAS DEPURACIONES EN PRODUCCION PARA LIBERAR ESPACIO ***********
#include <WiFi.h>
#include "index.h" 
#include "yf201.h"
#include "bombas.h"
#include "bascula.h"
#include "vaso.h"
#include "color.h"
#include "botones.h"

const char* ssid = "sevenstark";       // variables para crear el servidor
const char* password = "12345677";     // variables para crear el servidor
WiFiServer server(80);                  // variables para crear el servidor

float vasoSel = 0;           //este guarda la la seleccion del vaso

void setup() {
  Serial.begin(115200);
  setupYF();                //llamada del "setup" del sensor YF
  setupBombas();            //llamada del "setup" de las bombas
  setupVaso();              //llamada del "setup" que detecta si hay vaso o no
  setupColor();             //llamada del "setup" que detecta que color se escogio
  setupBotones();           //DULCE_MARIAllamada del "setup" que detecta que cantidad se escogio
  setupBascula();           //llamada del "setup" que detecta el peso de la bascula
  
  WiFi.begin(ssid, password);                 // Conexión Wi-Fi
  while (WiFi.status() != WL_CONNECTED) {     // Conexión Wi-Fi
    delay(1000);                              // Conexión Wi-Fi
    Serial.print(".");                        // Conexión Wi-Fi
  }
  Serial.println("");                         // Conexión Wi-Fi
  Serial.println("✅Conectado a WiFi");         // Conexión Wi-Fi
  Serial.print("IP del servidor: ");          // Conexión Wi-Fi
  Serial.println(WiFi.localIP());             // Conexión Wi-Fi
  server.begin();                             // Conexión Wi-Fi
}

void loop() {
   WiFiClient client = server.available();      //conexion con el HTMl 

   char recipiente = gaseosa();
   float litros = lecturaYF();
   float boton = cantidad();
   float pesoBascula = pesaje();
   String permisoVaso = loopVaso();

  if (client) {                                       //conexion con el HTMl           
      String request = client.readStringUntil('\r');  //conexion con el HTMl
      client.flush();                                 //conexion con el HTMl
      String html = pagina;                           //conexion con el HTMl
      
      
      html.replace("%recipiente%", String(recipiente));       // Reemplazar el marcador con el valor actual
      html.replace("%permisoVaso%", String(permisoVaso));       // Reemplazar el marcador con el valor actual
      html.replace("%litros%", String(litros));       // Reemplazar el marcador con el valor actual
      html.replace("%boton%", String(boton));
      html.replace("%pesoBascula%", String(pesoBascula));       // Reemplazar el marcador con el valor actual
      html.replace("%permiso%", String(permisoVaso));       // Reemplazar el marcador con el valor actual
      
      
       if (boton > 0){      //determina si se selecciono o no un vaso y usa la bandera para no dejar escoger otro mientras esta dispensandose
          vasoSel = boton;
          reiniciarYF();    // creo que esta funcion me esta dando problema por que reinicia los valores desde el comienzo    
       }
       Serial.print("Litros fluyendo     :     ");
       Serial.println(litros);
       Serial.print("litros Objetivo     :     ");
       Serial.println(vasoSel);
     
       if(recipiente != 0 && litros <= vasoSel && permisoVaso == "SI"){  //flujo principal del programa     
          
          activarBomba(recipiente);
          Serial.println("recipiente : "+String(recipiente));  
          Serial.println("litros     : "+String(litros));
          Serial.println("vasoSel    : "+String(vasoSel));
          Serial.println("permisoVaso: "+String(permisoVaso));
          
       }
       else if (litros > vasoSel && permisoVaso == "NO"){ //caso para apagar las bombas
          
          desactivarBomba(a);
          desactivarBomba(b);
          desactivarBomba(c);
          desactivarBomba(d);
          desactivarBomba(e);
                
       } 
        else{                                     //desactiva las bombas si o si
      desactivarBomba(recipiente); 
      }
  
     client.println("HTTP/1.1 200 OK");           // Enviar respuesta HTML al cliente
     client.println("Content-type:text/html");    //conexion con el HTMl
     client.println();                            //conexion con el HTMl
     client.println(html);                        // Enviar el contenido de tu archivo index.h
     client.println();                            //conexion con el HTMl
     client.stop();                               //conexion con el HTMl
  
  }//fin del if del HTML
}//fin del loop
