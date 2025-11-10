#include <WiFi.h>
#include "index.h"  

int x = 0;
int y = 100;

const char* ssid = "DULCE_MARIA";       // Configuración Wi-Fi
const char* password = "Dulce1234";

WiFiServer server(80);      // Crear servidor web

void setup() {
  Serial.begin(115200);
  
  WiFi.begin(ssid, password);                 // Conexión Wi-Fi
  while (WiFi.status() != WL_CONNECTED) {
    delay(1000);
    Serial.print(".");
  }

  Serial.println("");
  Serial.println("✅Conectado a WiFi");
  Serial.print("IP del servidor: ");
  Serial.println(WiFi.localIP());

  server.begin();
}

void loop() {
  WiFiClient client = server.available();

  if (client) {
    String request = client.readStringUntil('\r');
    client.flush();

    x++;
    y--;
    
    // se crea la página HTML dinámica
    String html = pagina;                        // Copiamos el HTML base
    html.replace("%X_VALUE%", String(x));       // Reemplazar el marcador con el valor actual
    html.replace("%Y_VALUE%", String(y));

    
    client.println("HTTP/1.1 200 OK");          // Enviar respuesta HTML al cliente
    client.println("Content-type:text/html");
    client.println();

    
    client.println(html);                  // Enviar el contenido de tu archivo index.h

    client.println();
    client.stop();
  }
}
