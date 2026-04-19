let ledEncendido = false;
    let contador = 0;

    function presionarBoton() {
        contador++;
        ledEncendido = !ledEncendido;
        actualizarPantalla();
    }

    function resetear() {
        contador = 0;
        ledEncendido = false;
        actualizarPantalla();
    }

    function actualizarPantalla() {
        document.getElementById("contador").innerText = contador;
    // document -> ya viene “integrado” en JavaScript cuando se ejecuta en un navegador,
    //           representa la pagina web completa.

        const led = document.getElementById("led");
        if (ledEncendido) {
            led.style.backgroundColor = "green"; // prende
            // .style es propio de js, para poner color directamente 
        } else {
            led.style.backgroundColor = "gray"; // apaga
        }
        
    }

    actualizarPantalla();