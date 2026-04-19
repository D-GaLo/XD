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
#define LED 26

BluetoothSerial BT; // Objeto Bluetooth de nombre "BT"

void setup() {
  //Inicializar la comunicación serial
  Serial.begin(115200);

  //Inicializar los leds como salida y en estado off
  pinMode (LED, OUTPUT);
  digitalWrite(LED, LOW);

  //Inicializar el Bluetooth en modo esclavo
  BT.begin("ESP32_Slave");//Cambiar ESP32_Slave por otro nombre.
  Serial.println("El dispositivo Bluetooth está listo para emparejarse");
}

void loop() {
  //Verificar si hay datos por recibir vía bluetooth
  if (BT.available()) {
    
    // Lee los datos recibidos e imprime
    int payload = BT.read(); 
    Serial.print("Recibido: ");
    Serial.println(payload);

    //Encender el LED
    if (payload == 1){
      digitalWrite(LED, HIGH);
    }

    //Apaga el LED
    if (payload == 0){
      digitalWrite(LED, LOW);
    }
  }
}
