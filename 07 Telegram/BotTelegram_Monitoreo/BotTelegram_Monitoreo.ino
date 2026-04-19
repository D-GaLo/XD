/*
  Universidad Nacional Autónoma de México
  Facultad de Ciencias
  Licenciatura en Ciencias de la Computación
  Seminario de Ciencias de la Computación A: Introducción al Internet de las Cosas

  Escrito por: M. en I. Valente Vázquez Velázquez
  Última modificación: 1-enero-2026
  https://sites.google.com/ciencias.unam.mx/introduccion-iot-fc/inicio
*/

//Biblioteca para el bot de Telegram
#include "CTBot.h"

//Definir pines
#define pinLDR 34
#define pinLED 14

//Objeto CTBot de la biblioteca
CTBot myBot;


//Declaración de variables
String ssid = "Clase_IoT";    //SSID de la red WiFi
String pass = "0123456789";   //Contraseña de la red WiFi
String token = "xxxxx";       //Token del bot de Telegram


void setup() {
  //Inicialización de la comunicación serial
  Serial.begin(115200);
  Serial.print("Comenzando TelegramBot...  ");

  //Declarar pines
  pinMode(pinLDR, INPUT);
  pinMode(pinLED, OUTPUT);
  digitalWrite(pinLED, LOW);

  //Inicializar la conexión Wifi y la conexión con Telegram
  myBot.wifiConnect(ssid, pass);
  myBot.setTelegramToken(token);
  delay(2000);

  //Confirmar el estado de la conexión
  if (myBot.testConnection())
    Serial.println("Conectado con Bot");
  else
    Serial.println("Error en la conexión");
}

void loop(){
  //Manejador de los mensajes de telegram
  TBMessage msg;

  //Acciones del bot
  if (myBot.getNewMessage(msg)) {
    //Caso principal: inicio 
    if (msg.text.equalsIgnoreCase("/start")){
      Serial.print("Nueva interacción de: ");
      Serial.println(msg.sender.username);
      myBot.sendMessage(msg.sender.id, "Hola, por favor envía /Dato para monitorear la variable, /ON para endender un LED o /OFF para apagarlo.");
    } 
    //Pedir el dato al bot
    else if (msg.text.equalsIgnoreCase("/Dato")){
      Serial.print("Monitoreo: ");
      int sensor1 = analogRead(pinLDR);
      Serial.println(sensor1);
      String mensaje1 = (String)"El valor actual es: " + (String)sensor1;
      myBot.sendMessage(msg.sender.id, mensaje1);
      Serial.println("Dato enviado");
    }
    //Encender el LED
    else if (msg.text.equalsIgnoreCase("/ON")){
      digitalWrite(pinLED, HIGH);
      Serial.println("Led ON");
      String mensaje1 = "Led encendido";
      myBot.sendMessage(msg.sender.id, mensaje1);
    }
    //Apagar el LED
    else if (msg.text.equalsIgnoreCase("/OFF")){
      digitalWrite(pinLED, LOW);
      Serial.println("Led OFF");
      String mensaje1 = "Led apagado";
      myBot.sendMessage(msg.sender.id, mensaje1);
    }
    //Contenido del mensaje no válido
    else {
      myBot.sendMessage(msg.sender.id, "Mensaje no válido, intenta de nuevo con: /start");
    }
  }  
  delay(50);
}
