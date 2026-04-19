function cambiarColor() {
    // Obtener el elemento de texto por su ID
    var texto = document.getElementById("miTexto");

    // Generar un color aleatorio en formato hexadecimal
    var colorHexadecimal = '#' + Math.floor(Math.random()*16777215).toString(16);

    // Aplicar el nuevo color al texto
    texto.style.color = colorHexadecimal;
}
