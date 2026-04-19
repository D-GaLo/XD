/*
  Universidad Nacional Autónoma de México
  Facultad de Ciencias
  Licenciatura en Ciencias de la Computación
  Seminario de Ciencias de la Computación A: Introducción al Internet de las Cosas

  Escrito por: M. en I. Valente Vázquez Velázquez
  Última modificación: 1-enero-2026
  https://sites.google.com/ciencias.unam.mx/introduccion-iot-fc/inicio
*/

// Bibliotecas necesarias
#include <WiFi.h>
#include <WiFiClientSecure.h>
#include <UniversalTelegramBot.h>
#include <ArduinoJson.h> // Necesaria para UniversalTelegramBot

// Definir pines
#define pinLDR 34
#define pinLED 14

// Configuración de red y Bot
//const char* ssid = "Clase_IoT";
//const char* pass = "0123456789";
//const char* telegramToken = "XXX";

// Instancias y objetos
WiFiClientSecure client;
UniversalTelegramBot bot(telegramToken, client);

// Variables de control de tiempo
int botRequestDelay = 1000; // Tiempo de espera entre peticiones (1 segundo)
unsigned long lastTimeBotRan;

// Manejador de mensajes
void handleNewMessages(int numNewMessages) {
  // Extracción de metadatos del mensaje recibido
  for (int i = 0; i < numNewMessages; i++) {
    String chat_id = String(bot.messages[i].chat_id);
    String text = bot.messages[i].text;
    String from_name = bot.messages[i].from_name;

    // Lógica de comandos
    // Acción del comando start
    if (text == "/start") {
      String welcome = "Hola " + from_name + ".\n";
      welcome += "Usa /ON para encender el led.\n";
      welcome += "Usa /OFF para apagar el led.\n";
      welcome += "Usa /Dato para leer el sensor.\n";
      bot.sendMessage(chat_id, welcome, "");
    }

    // Acción del comando ON
    if (text == "/ON") {
      digitalWrite(pinLED, HIGH);
      bot.sendMessage(chat_id, "Led encendido", "");
      Serial.println("Led ON");
    }

    // Acción del comando OFF
    if (text == "/OFF") {
      digitalWrite(pinLED, LOW);
      bot.sendMessage(chat_id, "Led apagado", "");
      Serial.println("Led OFF");
    }

    // Acción del comando Dato
    if (text == "/Dato") {
      int sensorValue = analogRead(pinLDR);
      String message = "El valor actual es: " + String(sensorValue);
      bot.sendMessage(chat_id, message, "");
      Serial.println("Dato enviado: " + String(sensorValue));
    }
  }
}

// Conexión WiFi--------------------------------
void setup_wifi() {
  WiFi.mode(WIFI_STA);
  WiFi.begin(ssid, pass);

  // Necesario para no validar el certificado SSL y evitar errores de conexión
  client.setInsecure(); 
  
  Serial.print("Conectando a: ");
  Serial.println(ssid);

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("\nWiFi conectado");
  Serial.print("IP: ");
  Serial.println(WiFi.localIP());
}


void setup() {
  // Configuración de pines y conexión serial
  Serial.begin(115200);
  pinMode(pinLDR, INPUT);
  pinMode(pinLED, OUTPUT);
  digitalWrite(pinLED, LOW);

  // Inicializar conexión WiFi
  setup_wifi();
}

void loop() {
  if (millis() > lastTimeBotRan + botRequestDelay) {
    // Consulta a los servidores de Telegram por nuevos mensajes
    int numNewMessages = bot.getUpdates(bot.last_message_received + 1);

    while (numNewMessages) {
      Serial.println("Mensaje recibido");
      handleNewMessages(numNewMessages);
      numNewMessages = bot.getUpdates(bot.last_message_received + 1);
    }
    lastTimeBotRan = millis();
  }
}
