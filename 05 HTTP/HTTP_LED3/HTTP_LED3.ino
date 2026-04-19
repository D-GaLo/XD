/*
  Universidad Nacional Autónoma de México
  Facultad de Ciencias
  Licenciatura en Ciencias de la Computación
  Seminario de Ciencias de la Computación A: Introducción al Internet de las Cosas

  Escrito por: M. en I. Valente Vázquez Velázquez
  Última modificación: 1-enero-2026
  https://sites.google.com/ciencias.unam.mx/introduccion-iot-fc/inicio
*/

// Bibliotecas----------------------------------
#include <WiFi.h>
#include <WebServer.h>
#include <WebSocketsServer.h>  //by Markus Sattler
#include "SPIFFS.h"

// Credenciales Red-----------------------------
const char* ssid = "Clase_IoT";
const char* password = "0123456789";

// Pines de los LEDs----------------------------
const int led1 = 27;
const int led2 = 14;

// Objetos--------------------------------------
WebServer server(80);
WebSocketsServer webSocket = WebSocketsServer(81);

// --- Función para leer y enviar archivos desde SPIFFS ---
bool handleFileRead(String path) {
  // Si piden la raíz, servimos el index.html
  if (path.endsWith("/")) path += "index.html";

  String contentType = "text/plain";
  if (path.endsWith(".html")) contentType = "text/html";
  else if (path.endsWith(".css")) contentType = "text/css";
  else if (path.endsWith(".js")) contentType = "application/javascript";

  if (SPIFFS.exists(path)) {
    File file = SPIFFS.open(path, "r");
    server.streamFile(file, contentType);
    file.close();
    return true;
  }
  return false;
}

// Manejador de mensajes del WebSocket --------------
void onWebSocketEvent(uint8_t num, WStype_t type, uint8_t * payload, size_t length) {
  if (type == WStype_TEXT) {
    String msg = (char*)payload;
    if (msg == "L1_ON") {
      digitalWrite(led1, HIGH);
      webSocket.broadcastTXT("L1_STATE:1");
    }
    else if (msg == "L1_OFF") {
      digitalWrite(led1, LOW);
      webSocket.broadcastTXT("L1_STATE:0");
    }
    else if (msg == "L2_ON") {
      digitalWrite(led2, HIGH);
      webSocket.broadcastTXT("L2_STATE:1");
    }
    else if (msg == "L2_OFF") {
      digitalWrite(led2, LOW);
      webSocket.broadcastTXT("L2_STATE:0");
    }
  }
}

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
  pinMode(led1, OUTPUT);
  pinMode(led2, OUTPUT);

  setup_wifi();

  // Inicializar SPIFFS
  if (!SPIFFS.begin(true)) {
    Serial.println("Error al montar SPIFFS");
    return;
  }

  // Configuración del servidor
  // En lugar de server.on manual, usamos el manejador de archivos para todo
  server.onNotFound([]() {
    if (!handleFileRead(server.uri())) {
      server.send(404, "text/plain", "Archivo no encontrado en SPIFFS");
    }
  });

  server.begin();
  webSocket.begin();
  webSocket.onEvent(onWebSocketEvent);
}

void loop() {
  server.handleClient();
  webSocket.loop();
}

