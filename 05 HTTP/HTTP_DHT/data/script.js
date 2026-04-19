var gateway = `ws://${window.location.hostname}:81/`;
var websocket;

window.onload = function() {
  websocket = new WebSocket(gateway);
  websocket.onmessage = function(event) {
    var data = JSON.parse(event.data);
    document.getElementById('temp_val').innerHTML = data.t.toFixed(1);
    document.getElementById('hum_val').innerHTML = data.h.toFixed(1);
  };
};