/*
 *Universidad Nacional Autónoma de México
 *Facultad de Ciencias
 *Licenciatura en Ciencias de la Computación
 *Seminario de Ciencias de la Computación A: Introducción al Internet de las Cosas
 *
 *Escrito por: M. en I. Valente Vázquez Velázquez
 *Última modificación: 1-agosto-2026
 *https://sites.google.com/ciencias.unam.mx/introduccion-iot-fc/inicio
 *
 *¡¡¡Código válido para versiones esp32 > 3.0(del gestor de tarjetas)!!!
 *
 *Conectar con cable PinPWM a PinADC
*/

//Definir pines
#define pinPWM 25
#define pinADC 12

//Defino variables PWM
#define frequencyPWM  1000  //Frecuencia en Hz
#define resolutionPWM 8     //Bits de resolución

void setup() {
  Serial.begin(115200); //Inicializar comunicación serial
  pinMode(pinADC, INPUT); //Declarar pin como entrada
  pinMode(pinPWM, OUTPUT); //Declarar pin como salida
  
  ledcAttach(pinPWM, frequencyPWM, resolutionPWM); //Configuración del PWM
}

void loop() {
  //Escribo un contínuo incremental de valore y los leo con el ADC
  for(int i = 0; i <= 255; i++){
    ledcWrite(pinPWM, i);
    float v = analogRead(pinADC); 
    Serial.println(v);
    delayMicroseconds(10000);
  }
  //Escribo un contínuo decremental de valore y los leo con el ADC
  for(int i = 255; i >= 0; i--){
    ledcWrite(pinPWM, i);
    float v = analogRead(pinADC); 
    Serial.println(v);
    delayMicroseconds(10000);
  }
}
