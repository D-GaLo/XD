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
#include <WebSocketsServer.h>  //by Markus Sattler

// Credenciales Red-----------------------------
const char* ssid = "Clase_IoT";
const char* password = "0123456789";

// Pines de los LEDs----------------------------
const int led1 = 27;
const int led2 = 14;

// Objetos--------------------------------------
WebServer server(80);
WebSocketsServer webSocket = WebSocketsServer(81);

// HTML con botones (Texto plano estructurado)---
const char index_html[] PROGMEM = R"rawliteral(
<!DOCTYPE html><html>
<head><meta name="viewport" content="width=device-width, initial-scale=1">
<style>
  .btn { padding: 20px; font-size: 20px; margin: 10px; cursor: pointer; border-radius: 8px; border: none; }
  .on { background-color: #4CAF50; color: white; }
  .off { background-color: #f44336; color: white; }
</style></head>
<body>
  <h1>Control de LEDs ESP32</h1>
  <p>LED 1: <button class="btn on" onclick="enviar('L1_ON')">Encender</button> <button class="btn off" onclick="enviar('L1_OFF')">Apagar</button></p>
  <p>LED 2: <button class="btn on" onclick="enviar('L2_ON')">Encender</button> <button class="btn off" onclick="enviar('L2_OFF')">Apagar</button></p>
  <script>
    var ws = new WebSocket('ws://' + location.hostname + ':81/');
    function enviar(msg) { ws.send(msg); }
  </script>
</body></html>
)rawliteral";

// Manejador de mensajes del WebSocket --------------
void onWebSocketEvent(uint8_t num, WStype_t type, uint8_t * payload, size_t length) {
  if(type == WStype_TEXT) {
    String msg = (char*)payload;
    Serial.printf("Comando recibido: %s\n", msg.c_str());

    if(msg == "L1_ON") digitalWrite(led1, HIGH);
    else if(msg == "L1_OFF") digitalWrite(led1, LOW);
    else if(msg == "L2_ON") digitalWrite(led2, HIGH);
    else if(msg == "L2_OFF") digitalWrite(led2, LOW);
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

  server.on("/", []() { server.send(200, "text/html", index_html); });
  server.begin();

  webSocket.begin();
  webSocket.onEvent(onWebSocketEvent);
}

void loop() {
  server.handleClient();
  webSocket.loop();
}
