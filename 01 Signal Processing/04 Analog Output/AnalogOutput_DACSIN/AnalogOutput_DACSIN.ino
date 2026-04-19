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
 *Se debe conectar un cable entre el PinADC y el PinDAC.
*/

//Definir pines
#define pinDAC 26
#define pinADC 13

void setup() {
  Serial.begin(115200); //Inicializar comunicación serial
  pinMode(pinDAC, OUTPUT); //Declaro pin como salida
  pinMode(pinADC, INPUT); //Declaro pin como entrada
}

void loop() {
  //Escribo un contínuo senoidal de valores y los leo con el ADC
  for (int i = 0; i < 360; i++) {
    float seno = sin(i * M_PI / 180); //Modificar el seno
    dacWrite(pinDAC, seno);
    Serial.println(analogRead(pinADC));
    delayMicroseconds(5000);
  }
}
