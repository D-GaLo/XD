/*
 *Universidad Nacional Autónoma de México
 *Facultad de Ciencias
 *Licenciatura en Ciencias de la Computación
 *Seminario de Ciencias de la Computación A: Introducción al Internet de las Cosas
 *
 *Escrito por: M. en I. Valente Vázquez Velázquez
 *Última modificación: 25-agosto-2025
 *https://sites.google.com/ciencias.unam.mx/introduccion-iot-fc/inicio
*/

//Incluir biblioteca de bluetooth
#include "BluetoothSerial.h"

//Verifica las configuraciones necesarias para Bluetooth
#if !defined(CONFIG_BT_ENABLED) || !defined(CONFIG_BLUEDROID_ENABLED)
#error Bluetooth is not enabled! Please run `make menuconfig` to and enable it
#endif

//Definir pines de conexión
#define ledConnection 2
#define led 14
#define sw1 15
#define sw2 4

BluetoothSerial BT; // Objeto Bluetooth de nombre "BT"

//Variable con el nombre del cliente (dispositivo esclavo a conectarse)
String clientName = "ESP32_Slave"; 
bool connected;

//Variables para los botones
long timeCounterSW1 = 0;
long timeCounterSW2 = 0;
const int timeThreshold = 250;

void setup() {
  //Inicializar la comunicación serial
  Serial.begin(115200); 

  //Inicializar los leds como salida y en estado off
  pinMode(led, OUTPUT);
  digitalWrite(led, LOW);
  pinMode(ledConnection, OUTPUT);
  digitalWrite(ledConnection, LOW);

  //Inicializar el Bluetooth en modo maestro y la conexión con el dispositivo esclavo
  BT.begin("ESP32_Master", true);
  Serial.println("El dispositivo Bluetooth está en modo maestro.\n Conectando con el dispositivo esclavo ...");
  connected = BT.connect(clientName);

  //Verificar la conexión
  if (connected) {
    Serial.println("¡Conectado exitosamente!");
    for(int i = 0; i < 5; i++) {
      digitalWrite(ledConnection, i%2);
      delay(250);
    }
  } 
  else {
    while (!BT.connected(10000)) {
      Serial.println("No se pudo conectar. \n Asegúrese de que el dispositivo remoto esté disponible y dentro del alcance, \n luego reinicie el dispositivo.");
    }
  }
}

void loop() {
  //Encender el led del dispositivo esclavo
  if (digitalRead(sw1) == HIGH) {
    if (millis() > timeCounterSW1 + timeThreshold) {
      BT.write(1);
      timeCounterSW1 = millis();
    }
  }

  //Apagar el led del dispositivo esclavo
  if (digitalRead(sw2) == LOW) {
    if (millis() > timeCounterSW2 + timeThreshold) {
      BT.write(0);
      timeCounterSW2 = millis();
    }
  }
}
