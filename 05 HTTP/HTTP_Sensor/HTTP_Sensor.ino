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

// SENSOR GPIO (LDR)---------------------------
const int sensorPin = 34;
float sensorVal = 0;
unsigned long timeSensor = 0;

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

// --- Manejador WebSocket (Eventos de conexión) ---
void onWebSocketEvent(uint8_t num, WStype_t type, uint8_t * payload, size_t length) {
  if(type == WStype_CONNECTED) {
    Serial.printf("[%u] Cliente conectado al Dashboard\n", num);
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
  pinMode(sensorPin, INPUT);
  
  // Inicialización de sistemas
  setup_wifi();

  if (!SPIFFS.begin(true)) {
    Serial.println("Error al montar SPIFFS");
    return;
  }

  // Configuración de rutas (Manejador automático de archivos)
  server.onNotFound([]() {
    if (!handleFileRead(server.uri())) {
      server.send(404, "text/plain", "Error 404: Archivo no encontrado");
    }
  });

  // Iniciar servidores
  server.begin();
  webSocket.begin();
  webSocket.onEvent(onWebSocketEvent);
}

void loop() {
  server.handleClient(); // Atiende peticiones HTTP
  webSocket.loop();      // Mantiene el túnel WebSocket activo

  // Lectura y envío del sensor cada 1 segundo
  if (millis() - timeSensor > 1000) {
    timeSensor = millis();
    
    // Lectura del sensor LDR (conversión a voltaje)
    sensorVal = analogRead(sensorPin) * (3.3 / 4096.0);
    
    // Enviamos el valor como texto plano a todos los clientes conectados
    String valStr = String(sensorVal, 2); // 2 decimales
    webSocket.broadcastTXT(valStr);
    
    Serial.println("LDR Voltaje: " + valStr);
  }
}
