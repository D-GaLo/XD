/*
  Universidad Nacional Autónoma de México
  Facultad de Ciencias
  Licenciatura en Ciencias de la Computación
  Seminario de Ciencias de la Computación A: Introducción al Internet de las Cosas

  Escrito por: M. en I. Valente Vázquez Velázquez
  Última modificación: 1-enero-2026
  https://sites.google.com/ciencias.unam.mx/introduccion-iot-fc/inicio
*/

//Bibliotecas----------------------------------
#include "WiFi.h"
#include <WebServer.h>

//Credenciales Red-----------------------------
const char* ssid = "Clase_IoT";
const char* password = "0123456789";

//Objeto WebServer, puerto 80-------------
WebServer server(80);

//Código HTML----------------------------------
const char index_html[] PROGMEM = R"rawliteral(
<!DOCTYPE HTML><html>
  <head>
    <meta charset="UTF-8" name="viewport" content="width=device-width, initial-scale=1">
    <title>Clase IoT</title>
    <style>
      html {
        font-family: Arial;
        display: inline-block;
        margin: 0px auto;
        text-align: center;
      }
      h2 { font-size: 4.0rem;
           color: #059e8a;
           }
      p { font-size: 2.5rem; }
    </style>  
    </head>
  <body>
    <h2>ESP32 IoT</h2>
    <p>Este es un ejemplo de texto en HTML con un poco de formato</p>
    <p>Tiene buena pinta</p>
    <p><a href="/paginaA">Web A</a></p>
  </body>
</html>)rawliteral";

const char paginaA[] PROGMEM = R"rawliteral(
<!DOCTYPE HTML><html>
  <head>
    <meta charset="UTF-8" name="viewport" content="width=device-width, initial-scale=1">
    <title>Clase IoT</title>
    <style>
      html {
        font-family: Arial;
        display: inline-block;
        margin: 0px auto;
        text-align: center;
      }
      h2 { font-size: 6.0rem;
           color: #030e8a;
           }
      p { font-size: 3rem; }
    </style> 
  </head>
  <body>
    <h2>Web A</h2>
    <p>¿Vamos bien?</p>
    <p>¿Alguna pregunta?</p>
    <p><a href="/">Index</a></p>
  </body>
</html>)rawliteral";

//Conexión WiFi--------------------------------
void setup_wifi() {
  Serial.print("Conectando a: ");
  Serial.println(ssid);

  WiFi.begin(ssid, password);

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("");
  Serial.println("WiFi conectado");
  Serial.print("Dirección IP: ");
  Serial.println(WiFi.localIP());
  delay(2000);
}

void setup() {
  Serial.begin(115200);
  setup_wifi();

  //GET HTML-----------------------------------
  /*
     Elementos de la función server.on:
      server.on(Ruta, Método, [](){
        server.send(Status Code, tipo, mensaje);
      });
  */
  server.on("/", HTTP_GET, []() {
    server.send(200, "text/html", index_html);
  });

  server.on("/paginaA", HTTP_GET, []() {
    server.send(200, "text/html", paginaA);
  });

  // Función para error 404 en WebServer.h
  server.onNotFound([]() {
    server.send(404, "text/plain", "Error 404: No hay nada.");
  });

  //Comenzar el servidor-----------------------
  server.begin();
}

void loop() {
  //Manejador del servidor-----------------------
  server.handleClient();
}
