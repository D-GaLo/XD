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

//Definir el pin de la fotorresistencia
#define pinLDR 34

//Objeto CTBot de la biblioteca
CTBot myBot;


//Declaración de variables
String ssid = "Clase_IoT";    //SSID de la red WiFi
String pass = "0123456789";   //Contraseña de la red WiFi
String token = "xxxxx";       //Token del bot de Telegram

boolean state = false;
int umbral = 3000;            //Umbral para la alarma
int id = 0;

void setup() {
  //Inicialización de la comunicación serial
  Serial.begin(115200);
  Serial.println("Comenzando TelegramBot...");

  //Declarar el pin como entrada
  pinMode(pinLDR, INPUT);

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

  //Leer el sensor
  int sensor = analogRead(pinLDR);
  Serial.println(sensor);

  //Acciones del bot
  if (myBot.getNewMessage(msg)) {
    //Caso principal: inicio   
    if (msg.text.equalsIgnoreCase("/start")){
      Serial.print("Nueva interacción de: ");
      Serial.println(msg.sender.username);
      myBot.sendMessage(msg.sender.id, "Hola, por favor envía /Dato para monitorear la variable, /Alarma si deseas activar una alarma o /Alto si deseas desactivar esta última");
    }
    //Pedir el dato al bot
    else if (msg.text.equalsIgnoreCase("/Dato")){
      Serial.print("Monitoreo: ");
      Serial.println(sensor);
      String mensaje = (String)"El valor actual es: " + (String)sensor;
      myBot.sendMessage(msg.sender.id, mensaje);
      Serial.println("Dato enviado");
    }
    //Activar la alarma
    else if (msg.text.equalsIgnoreCase("/Alarma")){
      state = true;
      id = msg.sender.id;
      String mensaje = "Alarma activada";
      myBot.sendMessage(msg.sender.id, mensaje);
      Serial.println(mensaje);
    }
    //Desactivar la alarma
    else if (msg.text.equalsIgnoreCase("/Alto")){
      state = false;
      id = msg.sender.id;
      String mensaje = "Alarma desactivada";
      myBot.sendMessage(msg.sender.id, mensaje);
      Serial.println(mensaje);
      id = 0;
    }
    //Contenido del mensaje no válido
    else{
      String mensaje1 = "Mensaje no válido, intenta de nuevo con: /start";
      myBot.sendMessage(msg.sender.id, mensaje1);
      Serial.println(mensaje1);
    }
  }

  //Enviar el mensaje de la alerta, en caso de estar activa
  if ((state == true) && (sensor > umbral)){
    Serial.println(sensor);
    //Serial.println(id);
    String mensaje = "¡¡ALERTA!! El nivel aumentó a: "+(String)sensor;
    myBot.sendMessage(id, mensaje);
  }
  
  delay(50);
}
