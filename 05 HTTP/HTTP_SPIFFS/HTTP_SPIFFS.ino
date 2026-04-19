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
#include <SPIFFS.h>

// Credenciales Red-----------------------------
const char* ssid = "Clase_IoT";
const char* password = "0123456789";

// Objetos Servidor-----------------------------
WebServer server(80);


// --- Función para leer y enviar archivos desde SPIFFS ---
bool handleFileRead(String path) {
  // Redirección por defecto a index.html
  if (path.endsWith("/")) path += "index.html";
  
  // Identificación del Content-Type (MIME Type)
  String contentType = "text/plain";
  
  if (path.endsWith(".html"))      contentType = "text/html";
  else if (path.endsWith(".css"))  contentType = "text/css";
  else if (path.endsWith(".js"))   contentType = "application/javascript";
  // Agregamos soporte para imágenes WebP
  else if (path.endsWith(".webp")) contentType = "image/webp";
  // Agregamos soporte para iconos (opcional pero recomendado)
  else if (path.endsWith(".ico"))  contentType = "image/x-icon";

  // Verificación y envío del archivo
  if (SPIFFS.exists(path)) {
    File file = SPIFFS.open(path, "r");
    server.streamFile(file, contentType);
    file.close();
    return true; // El archivo se encontró y se envió
  }
  
  return false; // El archivo no existe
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
  setup_wifi();

  if (!SPIFFS.begin(true)) {
    Serial.println("Error al montar SPIFFS");
    return;
  }

  // Respuesta 404
  server.onNotFound([]() {
    if (!handleFileRead(server.uri())) {
      server.send(404, "text/plain", "Error 404: Archivo no encontrado");
    }
  });

  // Iniciar servidores
  server.begin();
}

void loop() {
  server.handleClient(); // Atiende peticiones HTTP
}

