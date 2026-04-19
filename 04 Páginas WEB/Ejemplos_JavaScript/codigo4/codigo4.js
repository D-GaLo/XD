// Referencias a los elementos del DOM ((Document Object Model o Modelo de Objetos del Documento)
// https://developer.mozilla.org/es/docs/Web/API/Document
const led = document.getElementById("led");
const estado = document.getElementById("estado");

// Variable que guarda el estado del LED
let encendido = false;

// Funciones para manipular la clase y el texto
function encenderLED() {
    encendido = true;
    led.classList.add("encendido"); // Añade la clase CSS, "ponle este color"
    estado.innerText = "Encendido"; //cambia el edo.
}

function apagarLED() {
    encendido = false;
    led.classList.remove("encendido"); // Quita la clase CSS, "ponle ahora este color"
    estado.innerText = "Apagado"; //cambia el edo.
}

function alternarLED() {
    encendido = !encendido;
    led.classList.toggle("encendido"); // se alterna la clase CSS, pone el color contrario.
    estado.innerText = encendido ? "Encendido" : "Apagado";
}


// metodos como .classList.add(), classList.toggle(), etc... 
// https://developer.mozilla.org/es/docs/Web/API/Element/classList
// son métodos que se usa con clases de elementos HTML