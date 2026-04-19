/*
 *Universidad Nacional Autónoma de México
 *Facultad de Ciencias
 *Licenciatura en Ciencias de la Computación
 *Seminario de Ciencias de la Computación A: Introducción al Internet de las Cosas
 *
 *Escrito por: M. en I. Valente Vázquez Velázquez
 *Última modificación: 1-enero-2026
 *https://sites.google.com/ciencias.unam.mx/introduccion-iot-fc/inicio
*/

//Defino el pin DAC
#define pinDAC 26

void setup() {
  //Declaro el pin como salida
  pinMode(pinDAC, OUTPUT);
}

void loop() {
  //Encender PinDAC de manera gradual 
  for(int i = 0; i < 256; i++){
    dacWrite(pinDAC, i);
    delay(10);
  }
  //Apagar PinDAC de manera gradual
  for(int i = 255; i > -1; i--){
    dacWrite(pinDAC, i);
    delay(10);
  }
}
