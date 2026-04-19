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
 *Ejemplo 04: Se encienden dos leds en función de dos botones
*/

// Definir pines de entrada
#define PinBotton_PullUp 4
#define PinBotton_PullDown 15

// Definir pines de salida
#define PinLed_1 14
#define PinLed_2 27

void setup() {
  // Declarar los pines como salida y entrada, según sea el caso
  pinMode(PinLed_1, OUTPUT);
  pinMode(PinLed_2, OUTPUT);
  pinMode(PinBotton_PullUp, INPUT);
  pinMode(PinBotton_PullDown, INPUT);
}

void loop() {
  // Se asigna el valor de la señal digital de entrada a una variable
  int x = digitalRead(PinBotton_PullUp); 
  int y = digitalRead(PinBotton_PullDown);

  // Se enciende o apaga un led según la señal digital recibida por los botones
  digitalWrite(PinLed_1, x);
  digitalWrite(PinLed_2, y);
}
