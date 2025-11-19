#include <WiFi.h>
#include "index.h"
#include "yf201.h"
#include "bombas.h"
#include "bascula.h"
#include "vaso.h"
#include "color.h"
#include "botones.h"
#include "nivel.h"

const char* ssid = "sevenstark";
const char* password = "12345677";

WiFiServer server(80);

// tiempos y control
float vasoSel = 0;
unsigned long tiempoInicio = 0;
bool sirviendo = false;

void setup() {
    Serial.begin(115200);

    setupYF();
    setupBombas();
    setupVaso();
    setupColor();
    setupBotones();
    setupBascula();
    setupNivel();

    WiFi.begin(ssid, password);
    while (WiFi.status() != WL_CONNECTED) {
        delay(300);
        Serial.print(".");
    }
    Serial.print("\nIP: ");
    Serial.println(WiFi.localIP());

    server.begin();
}

// función auxiliar para enviar JSON
void enviarJSON(WiFiClient &client, const String &recipienteSalida, float litros, float boton,int nivelUltra, float pesoBascula, const String &permisoVaso) {
    String json = "{";
    json += "\"recipienteSalida\":\"" + recipienteSalida + "\",";
    json += "\"litros\":" + String(litros) + ",";
    json += "\"vasoSel\":" + String(vasoSel) + ",";
    json += "\"pesoBascula\":" + String(pesoBascula) + ",";
    json += "\"permisoVaso\":\"" + permisoVaso + "\",";
    json += "\"nivelUltra\":\"" + String(nivelUltra) + "\"";
    json += "}";
    //client.println("HTTP/1.1 200 OK");
    //client.println("Content-Type: application/json");
    //client.println("Connection: close");
    //client.println();
    client.print(json);
}

// función auxiliar para enviar HTML
void enviarHTML(WiFiClient &client, const String &recipienteSalida, float litros, float boton, int nivelUltra, float pesoBascula, const String &permisoVaso) {
    String html = pagina;
    html.replace("%recipienteSalida%", recipienteSalida);
    html.replace("%permisoVaso%", permisoVaso);
    html.replace("%litros%", String(litros));
    html.replace("%vasoSel%", String(vasoSel));
    html.replace("%pesoBascula%", String(pesoBascula));
    html.replace("%nivelUltra%", String(nivelUltra));

    //client.println("HTTP/1.1 200 OK");
    //client.println("Content-type:text/html");
    //client.println("Connection: close");
    //client.println();
    client.print(html);
}

void loop() {

    //-----------------------------------------------------------------
    // LECTURA DE SENSORES (SIEMPRE FUNCIONA)
    //-----------------------------------------------------------------
    int recipiente = gaseosa();           // usar int o uint8_t
    float litros = lecturaYF();
    float boton = cantidad();
    float pesoBascula = pesaje();
    String permisoVaso = loopVaso();
    int nivelUltra = loopNivel();
    

    String recipienteSalida;
    if (recipiente == A) recipienteSalida = "A";
    else if (recipiente == B) recipienteSalida = "B";
    else if (recipiente == C) recipienteSalida = "C";
    else if (recipiente == D) recipienteSalida = "D";
    else if (recipiente == E) recipienteSalida = "E";
    else recipienteSalida = "N/A";

    //-----------------------------------------------------------------
    // MANEJO NO BLOQUEANTE DEL CLIENTE (robusto)
    //-----------------------------------------------------------------
    WiFiClient client = server.available();
    if (client) {
        unsigned long start = millis();
        String currentReq = "";
        // leer durante un tiempo corto mientras haya datos
        while (client.connected() && (millis() - start) < 400) {
            while (client.available()) {
                char ch = (char)client.read();
                currentReq += ch;
                start = millis(); // reinicio timeout cuando llega data
                // protección: si currentReq se hace muy grande, romper para evitar OOM
                if (currentReq.length() > 2000) break;
            }
            // si ya recibimos la primera línea (request line), podemos procesar cuando hay \r\n
            if (currentReq.indexOf("\r\n") >= 0) break;
            delay(1);
        }

        if (currentReq.length() == 0) {
            // no llegaron datos en el timeout: cerrar
            client.stop();
            return;
        }

        //Serial.print("REQ: ");
        //Serial.println(currentReq); // ayuda a depurar qué llegó

        // procesar la línea inicial (más robusto)
        // extraer la primera línea
        int lineEnd = currentReq.indexOf("\r\n");
        String firstLine = (lineEnd >= 0) ? currentReq.substring(0, lineEnd) : currentReq;

        //Serial.print("First line: ");
        //Serial.println(firstLine);

        // RUTA /data
        if (firstLine.indexOf("GET /data") == 0) {
            enviarJSON(client, recipienteSalida, litros, vasoSel,nivelUltra, pesoBascula, permisoVaso);
            delay(1);
            client.stop();
        }
        // RUTA raíz (handle root requests)
        else if (firstLine.indexOf("GET / ") == 0 || firstLine.indexOf("GET /HTTP") == 0 || firstLine.indexOf("GET /?") == 0 || firstLine == "GET / HTTP/1.1") {
            enviarHTML(client, recipienteSalida, litros, vasoSel, nivelUltra, pesoBascula, permisoVaso);
            delay(1);
            client.stop();
        } 
        else {
            // petición desconocida: devolver 404 simple para evitar que el navegador espere
            //client.println("HTTP/1.1 404 Not Found");
            //client.println("Connection: close");
            //client.println();
            client.stop();
        }
    }

    //-----------------------------------------------------------------
    // CONTROL DE SERVIDO (tu lógica original)
    //-----------------------------------------------------------------
    if (!sirviendo && boton > 0 && permisoVaso == "SI" && recipiente != 0) {
        vasoSel = boton;
        tiempoInicio = millis();
        sirviendo = true;
        activarSolo(recipiente);
        //Serial.println("DISPENSANDO...");
    }

    if (sirviendo && millis() - tiempoInicio >= vasoSel) {
        activarSolo(0);
        sirviendo = false;
        reiniciarYF();
        //Serial.println("BEBIDA COMPLETA");
    }

    if (!sirviendo) activarSolo(0);
    
    delay(1);// pequeña pausa para no saturar la CPU
}
