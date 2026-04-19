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
<!DOCTYPE html>
<html lang="es">
<head>
  <meta charset="UTF-8">
  <meta name="viewport" content="width=device-width, initial-scale=1.0">
  <title>Control Interactivo ESP32</title>
  <style>
    body { font-family: sans-serif; background-color: #f0f2f5; display: flex; justify-content: center; align-items: center; height: 100vh; margin: 0; }
    .card { background: white; padding: 2rem; border-radius: 12px; box-shadow: 0 4px 20px rgba(0,0,0,0.1); text-align: center; width: 320px; }
    .status-dot { height: 12px; width: 12px; border-radius: 50%; display: inline-block; background-color: #bbb; margin-left: 10px; }
    .status-on { background-color: #2ecc71; box-shadow: 0 0 8px #2ecc71; }
    .control-group { margin: 20px 0; padding-bottom: 15px; border-bottom: 1px solid #eee; }
    .btn { padding: 10px 18px; font-size: 14px; margin: 5px; cursor: pointer; border-radius: 5px; border: none; font-weight: bold; transition: 0.2s; }
    .on { background-color: #2ecc71; color: white; }
    .off { background-color: #e74c3c; color: white; }
    .btn:active { transform: scale(0.95); }
  </style>
</head>
<body>

  <div class="card">
    <h2>Panel de Control</h2>
    
    <div class="control-group">
      <p>LED PRINCIPAL <span id="dot1" class="status-dot"></span></p>
      <button class="btn on" onclick="enviar('L1_ON')">ON</button>
      <button class="btn off" onclick="enviar('L1_OFF')">OFF</button>
    </div>

    <div class="control-group">
      <p>LED AUXILIAR <span id="dot2" class="status-dot"></span></p>
      <button class="btn on" onclick="enviar('L2_ON')">ON</button>
      <button class="btn off" onclick="enviar('L2_OFF')">OFF</button>
    </div>
  </div>

  <script>
    var ws = new WebSocket('ws://' + location.hostname + ':81/');

    ws.onmessage = function(event) {
      var msg = event.data;
      // Actualiza visualmente los puntos según el estado real
      if (msg === "L1_STATE:1") document.getElementById('dot1').classList.add('status-on');
      if (msg === "L1_STATE:0") document.getElementById('dot1').classList.remove('status-on');
      if (msg === "L2_STATE:1") document.getElementById('dot2').classList.add('status-on');
      if (msg === "L2_STATE:0") document.getElementById('dot2').classList.remove('status-on');
    };

    function enviar(msg) { ws.send(msg); }
  </script>
</body>
</html>
)rawliteral";

// Manejador de mensajes del WebSocket --------------
void onWebSocketEvent(uint8_t num, WStype_t type, uint8_t * payload, size_t length) {
  if(type == WStype_TEXT) {
    String msg = (char*)payload;
    
    if(msg == "L1_ON") {
      digitalWrite(led1, HIGH);
      webSocket.broadcastTXT("L1_STATE:1"); // Notifica a todos: LED 1 Encendido
    }
    else if(msg == "L1_OFF") {
      digitalWrite(led1, LOW);
      webSocket.broadcastTXT("L1_STATE:0"); // Notifica a todos: LED 1 Apagado
    }
    else if(msg == "L2_ON") {
      digitalWrite(led2, HIGH);
      webSocket.broadcastTXT("L2_STATE:1");
    }
    else if(msg == "L2_OFF") {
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

  server.on("/", []() { server.send(200, "text/html", index_html); });
  server.begin();

  webSocket.begin();
  webSocket.onEvent(onWebSocketEvent);
}

void loop() {
  server.handleClient();
  webSocket.loop();
}
