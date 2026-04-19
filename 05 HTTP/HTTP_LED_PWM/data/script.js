var gateway = `ws://${window.location.hostname}:81/`;
var websocket;

window.onload = function() {
  websocket = new WebSocket(gateway);
};

function updateSlider(element) {
  var sliderValue = element.value;
  // Enviamos solo el número al ESP32 por el WebSocket
  websocket.send(sliderValue);
  document.getElementById("textSliderValue").innerHTML = sliderValue;
}