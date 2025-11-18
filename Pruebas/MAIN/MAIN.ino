//********RECORDAR BORRAR TODAS LAS DEPURACIONES EN PRODUCCION PARA LIBERAR ESPACIO ***********
//*ACTIVAR PARA TRANSMITIR A LA PAGINA WEB --> #include <WiFi.h>
//*ACTIVAR PARA TRANSMITIR A LA PAGINA WEB --> #include "index.h" 
#include "yf201.h"
#include "bombas.h"
#include "bascula.h"
#include "vaso.h"
#include "color.h"
#include "botones.h"

//*ACTIVAR PARA TRANSMITIR A LA PAGINA WEB --> const char* ssid = "sevenstark";       // variables para crear el servidor
//*ACTIVAR PARA TRANSMITIR A LA PAGINA WEB --> const char* password = "12345677";     // variables para crear el servidor
//*ACTIVAR PARA TRANSMITIR A LA PAGINA WEB --> WiFiServer server(80);                  // variables para crear el servidor

float vasoSel = 0;           //este guarda la la seleccion del vaso


void setup() {
  Serial.begin(115200);
  setupYF();                //llamada del "setup" del sensor YF
  setupBombas();            //llamada del "setup" de las bombas
  setupVaso();              //llamada del "setup" que detecta si hay vaso o no
  setupColor();             //llamada del "setup" que detecta que color se escogio
  setupBotones();           //llamada del "setup" que detecta que cantidad se escogio
  setupBascula();           //llamada del "setup" que detecta el peso de la bascula
  
//*ACTIVAR PARA TRANSMITIR A LA PAGINA WEB -->  WiFi.begin(ssid, password);                 // Conexión Wi-Fi
//*ACTIVAR PARA TRANSMITIR A LA PAGINA WEB -->  while (WiFi.status() != WL_CONNECTED) {     // Conexión Wi-Fi
//*ACTIVAR PARA TRANSMITIR A LA PAGINA WEB -->    delay(1000);                              // Conexión Wi-Fi
//*ACTIVAR PARA TRANSMITIR A LA PAGINA WEB -->    Serial.print(".");                        // Conexión Wi-Fi
//*ACTIVAR PARA TRANSMITIR A LA PAGINA WEB --> }
//*ACTIVAR PARA TRANSMITIR A LA PAGINA WEB -->  Serial.println("");                         // Conexión Wi-Fi
//*ACTIVAR PARA TRANSMITIR A LA PAGINA WEB -->  Serial.println("✅Conectado a WiFi");         // Conexión Wi-Fi
//*ACTIVAR PARA TRANSMITIR A LA PAGINA WEB -->  Serial.print("IP del servidor: ");          // Conexión Wi-Fi
//*ACTIVAR PARA TRANSMITIR A LA PAGINA WEB -->  Serial.println(WiFi.localIP());             // Conexión Wi-Fi
//*ACTIVAR PARA TRANSMITIR A LA PAGINA WEB -->  server.begin();                             // Conexión Wi-Fi
}

void loop(){
//*ACTIVAR PARA TRANSMITIR A LA PAGINA WEB -->   WiFiClient client = server.available();      //conexion con el HTMl 

   char recipiente = gaseosa();
   float litros = lecturaYF();
   float boton = cantidad();
   float pesoBascula = pesaje();
   String permisoVaso = loopVaso();

//*ACTIVAR PARA TRANSMITIR A LA PAGINA WEB -->  if (client) {                                       //conexion con el HTMl           
//*ACTIVAR PARA TRANSMITIR A LA PAGINA WEB -->      String request = client.readStringUntil('\r');  //conexion con el HTMl
//*ACTIVAR PARA TRANSMITIR A LA PAGINA WEB -->      client.flush();                                 //conexion con el HTMl
//*ACTIVAR PARA TRANSMITIR A LA PAGINA WEB -->      String html = pagina;                           //conexion con el HTMl
      
      
//*ACTIVAR PARA TRANSMITIR A LA PAGINA WEB -->      html.replace("%recipiente%", String(recipiente));       // Reemplazar el marcador con el valor actual
//*ACTIVAR PARA TRANSMITIR A LA PAGINA WEB -->      html.replace("%permisoVaso%", String(permisoVaso));       // Reemplazar el marcador con el valor actual
//*ACTIVAR PARA TRANSMITIR A LA PAGINA WEB -->      html.replace("%litros%", String(litros));       // Reemplazar el marcador con el valor actual
//*ACTIVAR PARA TRANSMITIR A LA PAGINA WEB -->      html.replace("%boton%", String(boton));
//*ACTIVAR PARA TRANSMITIR A LA PAGINA WEB -->      html.replace("%pesoBascula%", String(pesoBascula));       // Reemplazar el marcador con el valor actual
//*ACTIVAR PARA TRANSMITIR A LA PAGINA WEB -->      html.replace("%permiso%", String(permisoVaso));       // Reemplazar el marcador con el valor actual
      
      
       if (boton > 0){      //determina si se selecciono o no un vaso y usa la bandera para no dejar escoger otro mientras esta dispensandose
          vasoSel = boton;
          reiniciarYF();    // creo que esta funcion me esta dando problema por que reinicia los valores desde el comienzo          
       } 
     
       if(recipiente != 0 && litros <= vasoSel && permisoVaso == "SI"){  //flujo principal del programa     
           
            activarSolo(recipiente);      
                    
       }
       else if (litros > vasoSel && permisoVaso == "NO"){ //caso para apagar las bombas
          activarSolo(0);                
       } 
       else{                                     //desactiva las bombas si o si
          activarSolo(0);
      }
  
//*ACTIVAR PARA TRANSMITIR A LA PAGINA WEB -->     client.println("HTTP/1.1 200 OK");           // Enviar respuesta HTML al cliente
//*ACTIVAR PARA TRANSMITIR A LA PAGINA WEB -->     client.println("Content-type:text/html");    //conexion con el HTMl
//*ACTIVAR PARA TRANSMITIR A LA PAGINA WEB -->     client.println();                            //conexion con el HTMl
//*ACTIVAR PARA TRANSMITIR A LA PAGINA WEB -->     client.println(html);                        // Enviar el contenido de tu archivo index.h
//*ACTIVAR PARA TRANSMITIR A LA PAGINA WEB -->     client.println();                            //conexion con el HTMl
//*ACTIVAR PARA TRANSMITIR A LA PAGINA WEB -->     client.stop();                               //conexion con el HTMl
  
//*ACTIVAR PARA TRANSMITIR A LA PAGINA WEB -->  }//fin del if del HTML

}//fin del loop
