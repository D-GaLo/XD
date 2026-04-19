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
#include <WebSocketsServer.h>
#include <SPIFFS.h>
#include <DHT.h>

// Credenciales Red-----------------------------
const char* ssid = "Clase_IoT";
const char* password = "0123456789";

// Sensor DHT----------------------------------
#define DHTPIN 32
#define DHTTYPE DHT11
DHT dht(DHTPIN, DHTTYPE);

float temp = 0;
float hum = 0;
unsigned long timeDHT = 0;

// Objetos Servidor-----------------------------
WebServer server(80);
WebSocketsServer webSocket = WebSocketsServer(81);

// --- Función para leer y enviar archivos desde SPIFFS ---
bool handleFileRead(String path) {
  if (path.endsWith("/")) path += "index.html";
  
  String contentType = "text/plain";
  if (path.endsWith(".html")) contentType = "text/html";
  else if (path.endsWith(".css"))  contentType = "text/css";
  else if (path.endsWith(".js"))   contentType = "application/javascript";

  if (SPIFFS.exists(path)) {
    File file = SPIFFS.open(path, "r");
    server.streamFile(file, contentType);
    file.close();
    return true;
  }
  return false;
}

// --- Manejador WebSocket (Por si quieres enviar comandos) ---
void onWebSocketEvent(uint8_t num, WStype_t type, uint8_t * payload, size_t length) {
  if(type == WStype_CONNECTED) {
    Serial.printf("[%u] Dashboard conectado\n", num);
  }
}

void setup_wifi() {
  WiFi.mode(WIFI_STA);
  WiFi.begin(ssid, password);
  Serial.print("Conectando a WiFi");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\nConectado. IP: " + WiFi.localIP().toString());
}

void setup() {
  Serial.begin(115200);
  dht.begin();
  
  setup_wifi();

  if (!SPIFFS.begin(true)) {
    Serial.println("Error al montar SPIFFS");
    return;
  }

  // Rutas del servidor
  server.onNotFound([]() {
    if (!handleFileRead(server.uri())) {
      server.send(404, "text/plain", "Archivo no encontrado");
    }
  });

  server.begin();
  webSocket.begin();
  webSocket.onEvent(onWebSocketEvent);
}

void loop() {
  server.handleClient();
  webSocket.loop();

  // Lectura del sensor cada 2 segundos
  if (millis() - timeDHT > 2000) {
    timeDHT = millis();
    hum = dht.readHumidity();
    temp = dht.readTemperature();

    if (isnan(hum) || isnan(temp)) {
      Serial.println("Error leyendo el DHT11");
      return;
    }

    // Enviamos los datos en formato JSON por WebSocket para el Dashboard
    // Ejemplo: {"t":25.5, "h":60.2}
    String json = "{\"t\":" + String(temp) + ", \"h\":" + String(hum) + "}";
    webSocket.broadcastTXT(json);
    
    Serial.printf("Temp: %.1f °C, Hum: %.1f %%\n", temp, hum);
  }
}
