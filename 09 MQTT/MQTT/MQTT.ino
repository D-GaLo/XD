/*
  Universidad Nacional Autónoma de México
  Facultad de Ciencias
  Licenciatura en Ciencias de la Computación
  Seminario de Ciencias de la Computación A: Introducción al Internet de las Cosas

  Escrito por: M. en I. Valente Vázquez Velázquez
  Última modificación: 1-enero-2026
  https://sites.google.com/ciencias.unam.mx/introduccion-iot-fc/inicio
*/

//Biblioteca para MQTT - Gestor de Biliotecas, by Patrick Lapointe
#include "EspMQTTClient.h"

#define pinSensor 34 //LDR

//Variables de configuración del objeto MQTT cliente
const char* ssid = "Clase_IoT";             //Nombre de red
const char* password = "0123456789";        //Contraseña de red
const char* broker = "test.mosquitto.org";  //Dirección del broker público
//const char* broker = "192.168.XXX.XXX";   //Dirección del broker local
const char* nameClient = "Vazzvel";         //Nombre del dispositivo
const int port = 1883;                      //Puerto

//Tópicos
String topicSubA = "ClaseIoT/Vazzvel/SubA";
String topicSubB = "ClaseIoT/Vazzvel/SubB";
String topicPubA = "ClaseIoT/Vazzvel/PubA";
String topicPubB = "ClaseIoT/Vazzvel/PubB";

unsigned long timePub = 0; //tiempo auxiliar

//Objeto cliente
EspMQTTClient client(ssid, password, broker, nameClient, port);

void setup() {
  Serial.begin(115200);
  pinMode(pinSensor, INPUT);
  
  if (!client.isConnected()){
    Serial.println("Conectado con el broker!");
  }
  else{
    Serial.println("No Conectado, revise su conexión");
  }
  delay(1000);  
}

//Función que se encarga de suscribirse a los tópicos
void onConnectionEstablished(){
  client.subscribe(topicSubA, [](const String & payloadA) {
    Serial.print("El tópico en subA es: ");
    Serial.println(payloadA);
  });

  client.subscribe(topicSubB, [](const String & payloadB) {
    Serial.print("El tópico en subB es: ");
    Serial.println(payloadB);
  });
}

void loop() {
  client.loop(); //Manejador del cliente MQTT

  //Hacer cada segundo:
  if (millis() - timePub > 1000){
    int val = random(0, 25); //valor aleatorio entre 0 y 25
    client.publish(topicPubA, String(val)); //Publica la variable var en tipo String
    Serial.print("El mensaje enviado al tópico PubA, es: ");
    Serial.println(val);

    int sensor = analogRead(pinSensor);
    client.publish(topicPubB, String(sensor)); //Publica la variable var en tipo String
    Serial.print("El mensaje enviado al tópico PubB, es: ");
    Serial.println(sensor);

    timePub = millis();
  }
} 
