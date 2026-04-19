// Se conecta automáticamente a la IP del ESP32
var gateway = `ws://${window.location.hostname}:81/`;
var websocket;

function initWebSocket() {
  console.log('Iniciando conexión WebSocket...');
  websocket = new WebSocket(gateway);
  
  websocket.onopen = onOpen;
  websocket.onclose = onClose;
  websocket.onmessage = onMessage;
}

function onOpen(event) {
  console.log('Conexión abierta');
}

function onClose(event) {
  console.log('Conexión cerrada. Reintentando en 2 segundos...');
  setTimeout(initWebSocket, 2000);
}

function onMessage(event) {
  var msg = event.data;
  console.log("Mensaje recibido: " + msg);

  // Lógica para actualizar los puntos de estado
  if (msg === "L1_STATE:1") document.getElementById('dot1').classList.add('status-on');
  if (msg === "L1_STATE:0") document.getElementById('dot1').classList.remove('status-on');
  if (msg === "L2_STATE:1") document.getElementById('dot2').classList.add('status-on');
  if (msg === "L2_STATE:0") document.getElementById('dot2').classList.remove('status-on');
}

function enviar(msg) {
  if (websocket.readyState === WebSocket.OPEN) {
    websocket.send(msg);
  }
}

// Iniciar al cargar la página
window.onload = initWebSocket;