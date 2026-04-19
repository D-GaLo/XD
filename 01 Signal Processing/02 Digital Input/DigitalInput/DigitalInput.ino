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
 *Ejemplo 03: Se reciben dos señales digitales
*/

// Definir pines
#define PinBotton_PullUp 4
#define PinBotton_PullDown 15

void setup() {
  // Declrar pines como entrada
  pinMode(PinBotton_PullUp, INPUT);
  pinMode(PinBotton_PullDown, INPUT);
}

void loop() {
  // Se recibe una señal digital en cada pin
  digitalRead(PinBotton_PullUp);
  digitalRead(PinBotton_PullDown);
}
