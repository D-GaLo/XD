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
 *¡¡¡Código válido para versiones esp32 > 3.0(del gestor de tarjetas)!!!
*/

//Definir pines
#define pinPWM 25

//Defino variables PWM
#define frequencyPWM  1000  //Frecuencia en Hz
#define resolutionPWM 8     //Bits de resolución

void setup() {
  pinMode(pinPWM, OUTPUT); //Declarar pin como salida
  ledcAttach(pinPWM, frequencyPWM, resolutionPWM); //Configuración del PWM
}

void loop() {
  //Escribo un contínuo incremental
  for(int i = 0; i <= 255; i++){
    ledcWrite(pinPWM, i); //se escribe el canal, no el pin
    delay(10);
  }
  //Escribo un contínuo decremental
  for(int i = 255; i >= 0; i--){
    ledcWrite(pinPWM, i); //se escribe el canal, no el pin
    delay(10);
  }
}
