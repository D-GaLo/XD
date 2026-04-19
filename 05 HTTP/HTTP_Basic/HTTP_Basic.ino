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
#include <WiFi.h>
#include <WebServer.h>

//Credenciales Red-----------------------------
const char* ssid = "Clase_IoT";
const char* password = "0123456789";

//Objeto WebServer, puerto 80-------------
WebServer server(80);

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

  // Servidor HTTP enviando solo TEXTO PLANO
  server.on("/", HTTP_GET, []() {
    server.send(200, "text/plain", "Servidor ESP32");
  });

  server.on("/paginaA", HTTP_GET, []() {
    server.send(200, "text/plain", "Esta es la Pagina A en texto plano");
  });

  //Comenzar el servidor-----------------------
  server.begin();
}

void loop() {
  //Manejador del servidor---------------------
  server.handleClient();
}
