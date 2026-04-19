/*
 *Universidad Nacional Autónoma de México
 *Facultad de Ciencias
 *Licenciatura en Ciencias de la Computación
 *Seminario de Ciencias de la Computación A: Introducción al Internet de las Cosas
 *
 *Escrito por: M. en I. Valente Vázquez Velázquez
 *Última modificación: 1-enero-2026
 *https://sites.google.com/ciencias.unam.mx/introduccion-iot-fc/inicio
 *
 *Ejemplo 05: Se imprime el valor de los botones en el Monitor Serial
*/

// Definir pines de entrada
#define PinBotton_PullUp 4
#define PinBotton_PullDown 15

void setup() {
  // Se inicializa la comunicación serial con la computadora a 115200 baudios
  // Baudio: unidades de señal (símbolos) por segundo
  Serial.begin(115200);

  // Declarar pines como entrada
  pinMode(PinBotton_PullUp, INPUT);
  pinMode(PinBotton_PullDown, INPUT);
}

void loop() {
  // Asignar el valor de la señal digital de entrada a una variable
  int in_up = digitalRead(PinBotton_PullUp);
  int in_down = digitalRead(PinBotton_PullDown);
  
  // Envíar por comunicación serial a la computadora los valores de la señal recibida
  // Comunmente se conoce como: imprimir el valor
  Serial.print(in_up);
  Serial.print(", ");
  Serial.println(in_down);
}
