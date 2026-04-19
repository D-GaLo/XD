let persona = { //objeto "persona" -> coleccion de datos
            nombre: "Ximena",
            edad: 23,
            novio: "?????",
            // función dentro del objeto para cambiar el novio
            cambiar: function(nuevoNovio) {
                this.novio = nuevoNovio;
                mostrarInfo();
            }
        };

        function mostrarInfo() {
            document.getElementById("info").innerText =
                `Nombre: ${persona.nombre}\nEdad: ${persona.edad}\nNovio: ${persona.novio}`;
        }  // Las comillas invertidas ` permiten escribir texto multilínea y 
           // mezclar variables dentro del texto sin tener que usar + ni concatenar.
           // los ${...} permiten escribir tal cual el atributo del objeto (en este caso persona)

        function cambiarNovio() {
            const nuevo = document.getElementById("nuevoNovio").value;
            if (nuevo.trim() !== "") {
                persona.cambiar(nuevo);
                document.getElementById("nuevoNovio").value = "";
                // limpiamos entrada para la próxima vez
            }
        }

        mostrarInfo(); // se ejecuta automáticamente cuando el archivo JS se carga.