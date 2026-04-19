/*
  Universidad Nacional Autónoma de México
  Facultad de Ciencias
  Licenciatura en Ciencias de la Computación
  Seminario de Ciencias de la Computación A: Introducción al Internet de las Cosas

  Escrito por: M. en I. Valente Vázquez Velázquez
  Última modificación: 1-enero-2026
  https://sites.google.com/ciencias.unam.mx/introduccion-iot-fc/inicio
*/

// Bibliotecas ----------------------------------
#include <WiFi.h>
#include <WebServer.h>
#include <WebSocketsServer.h> // de Markus Sattler
#include <SPIFFS.h>
#include <Update.h>

#define led 25

// Credenciales Red -----------------------------
const char* ssid = "Clase_IoT";
const char* password = "0123456789";

// Objetos Servidor -----------------------------
WebServer server(80);
WebSocketsServer webSocket = WebSocketsServer(81);

// Conexión WiFi --------------------------------
void setup_wifi() {
  delay(10);
  Serial.println();
  Serial.print("Conectando a: ");
  Serial.println(ssid);

  WiFi.begin(ssid, password);

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("\nWiFi conectado");
  Serial.print("Dirección IP: ");
  Serial.println(WiFi.localIP());
}

// Manejador de eventos WebSocket ---------------
void webSocketEvent(uint8_t num, WStype_t type, uint8_t * payload, size_t length) {
  switch(type) {
    case WStype_DISCONNECTED:
      Serial.printf("[%u] Desconectado!\n", num);
      break;
    case WStype_CONNECTED:
      Serial.printf("[%u] Conectado desde IP: %s\n", num, webSocket.remoteIP(num).toString().c_str());
      break;
    case WStype_TEXT:
      Serial.printf("[%u] Mensaje recibido: %s\n", num, payload);
      break;
  }
}

void setup(void) {
  Serial.begin(115200);
  pinMode(led, OUTPUT);
  digitalWrite(led, LOW);

  setup_wifi();

  if (!SPIFFS.begin(true)) {
    Serial.println("Error al leer SPIFFS");
    return;
  }

  // Rutas del Servidor (Síncrono) ----------------
  server.on("/", HTTP_GET, []() {
    File file = SPIFFS.open("/loginIndex.html", "r");
    server.streamFile(file, "text/html");
    file.close();
  });

  server.on("/serverIndex", HTTP_GET, []() {
    File file = SPIFFS.open("/serverIndex.html", "r");
    server.streamFile(file, "text/html");
    file.close();
  });

  server.on("/style.css", HTTP_GET, []() {
    File file = SPIFFS.open("/style.css", "r");
    server.streamFile(file, "text/css");
    file.close();
  });

  // Manejo de actualización OTA (Upload) ---------
  server.on("/update", HTTP_POST, []() {
    server.sendHeader("Connection", "close");
    server.send(200, "text/plain", (Update.hasError()) ? "FAIL" : "OK");
    ESP.restart();
  }, []() {
    HTTPUpload& upload = server.upload();
    if (upload.status == UPLOAD_FILE_START) {
      Serial.printf("Update Start: %s\n", upload.filename.c_str());
      if (!Update.begin(UPDATE_SIZE_UNKNOWN)) {
        Update.printError(Serial);
      }
    } else if (upload.status == UPLOAD_FILE_WRITE) {
      if (Update.write(upload.buf, upload.currentSize) != upload.currentSize) {
        Update.printError(Serial);
      }
    } else if (upload.status == UPLOAD_FILE_END) {
      if (Update.end(true)) {
        Serial.printf("Update Success: %uB\n", upload.totalSize);
      } else {
        Update.printError(Serial);
      }
    }
  });

  // Iniciar servicios ----------------------------
  webSocket.begin();
  webSocket.onEvent(webSocketEvent);
  server.begin();
  Serial.println("Servidor HTTP y WebSocket iniciados");
}

void loop(void) {
  // Vital para que el servidor responda
  server.handleClient();
  webSocket.loop();

  // Blink no bloqueante para el LED
  static unsigned long lastBlink = 0;
  if (millis() - lastBlink > 1000) {
    digitalWrite(led, !digitalRead(led));
    lastBlink = millis();
  }
}
