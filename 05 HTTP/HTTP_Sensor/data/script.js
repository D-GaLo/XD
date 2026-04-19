var gateway = `ws://${window.location.hostname}:81/`;
var websocket;

window.onload = function() {
  websocket = new WebSocket(gateway);
  websocket.onmessage = function(event) {
    // El ESP32 envía el número directamente como texto plano
    document.getElementById('valor_sensor').innerHTML = event.data;
  };
};