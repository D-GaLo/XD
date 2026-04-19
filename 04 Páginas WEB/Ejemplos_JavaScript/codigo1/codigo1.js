let contador = 0;

    function actualizarPantalla() {
      document.getElementById("numero").innerText = contador;
    }
    /*
    $(console navegador): console.dir(document) 
    url: https://developer.mozilla.org/es/docs/Web/API/Document
    -----------------------------------------------------------
      document -> ya viene “integrado” en JavaScript cuando se ejecuta en un navegador,
                  representa la pagina web completa.
      .getElementById("numero") -> selecciona el <p> que tiene id="numero"
      .innerText -> le manda JS reemplazar el texto de ese <p> con el valor de contador
    */

    function sumar() {
      contador++;
      actualizarPantalla();
    }

    function restar() {
      contador--;
      actualizarPantalla();
    }