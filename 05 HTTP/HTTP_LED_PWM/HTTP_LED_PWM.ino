/*
 *Universidad Nacional Autónoma de México
 *Facultad de Ciencias
 *Licenciatura en Ciencias de la Computación
 *Seminario de Ciencias de la Computación A: Introducción al Internet de las Cosas
 *
 *Escrito por: M. en I. Valente Vázquez Velázquez
 *Última modificación: 1-enero-2026
 *https://sites.google.com/ciencias.unam.mx/introduccion-iot-fc/inicio
*/

// Bibliotecas----------------------------------
#include <WiFi.h>
#include <WebServer.h>
#include <WebSocketsServer.h> // by Markus Sattler
#include <SPIFFS.h>

// Credenciales Red-----------------------------
const char* ssid = "Clase_IoT";
const char* password = "0123456789";

// LED GPIO y PWM------------------------------
const int ledPin = 25;
const int freq = 1000;
const int resolution = 8;
int sliderValue = 0;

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

// --- Manejador WebSocket (Recibir valor del slider) ---
void onWebSocketEvent(uint8_t num, WStype_t type, uint8_t * payload, size_t length) {
  if(type == WStype_TEXT) {
    String msg = (char*)payload;
    
    // Si el mensaje es el valor del slider (ej. "128")
    sliderValue = msg.toInt();
    ledcWrite(ledPin, sliderValue); // Cambia el brillo del LED
    Serial.println("Brillo LED: " + String(sliderValue));
  }
}

// Conexión WiFi--------------------------------
void setup_wifi() {
  WiFi.mode(WIFI_STA);
  WiFi.begin(ssid, password);
  Serial.print("Conectando a: ");
  Serial.println(ssid);

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("\nWiFi conectado");
  Serial.print("IP: ");
  Serial.println(WiFi.localIP());
}

void setup() {
  Serial.begin(115200);
  
  // Configurar PWM para el LED (Core 3.x)
  ledcAttach(ledPin, freq, resolution);
  ledcWrite(ledPin, 0);

  setup_wifi();

  if (!SPIFFS.begin(true)) {
    Serial.println("Error al montar SPIFFS");
    return;
  }

  // Manejador automático de archivos en SPIFFS
  server.onNotFound([]() {
    if (!handleFileRead(server.uri())) {
      server.send(404, "text/plain", "Archivo no encontrado");
    }
  });

  // Iniciar servidores
  server.begin();
  webSocket.begin();
  webSocket.onEvent(onWebSocketEvent);
}

void loop() {
  server.handleClient(); // Atiende peticiones HTTP para cargar la web
  webSocket.loop();      // Atiende mensajes del slider en tiempo real
}
