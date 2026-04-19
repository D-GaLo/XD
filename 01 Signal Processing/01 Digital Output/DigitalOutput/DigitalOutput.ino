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
 *Ejemplo 01: Se alterna el parpadedo de dos leds
*/

// Defino pines (usando macros)
// #define palabra_reservada número_pin
#define LED1 14
#define LED2 27

// Función setup: se escribe lo que solo se ejecuta una vez
void setup() {
  // Declaro los pines como salida (OUTPUT)
  // pinMode(pin, entrada/salida);
  pinMode(LED1, OUTPUT);
  pinMode(LED2, OUTPUT);
}

// Función loo: se escribe lo que se quiere ejecutar continuamente (while(True))
void loop() {
  // Enciendo dos leds durante 200 ms
  // digitalWrite(pin, estado);
  digitalWrite(LED1, 1);
  digitalWrite(LED2, 0);
  delay(200);

  //Apago dos leds durante 200 ms
  digitalWrite(LED1, LOW);
  digitalWrite(LED2, HIGH);
  delay(200);
}
