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
 *
 *Conectar PinPWM a PinADCPWM y PinADC a PinADCDAC
*/

#define pinPWM 26
#define pinDAC 25
#define pinADCPWM 13
#define pinADCDAC 12

//Definir variables para PWM
#define frequencyPWM     1000  //Frecuencia en Hz
#define resolutionPWM    8     //Bits de resolución, hasta 8

//Declaración de variables
const int timedelay = 10000; //delay microseconds
bool state = true; //Variable de estado

void setup() {
  //Incializo comunicación serial
  Serial.begin(115200);

  //Declaro pines de entrada y salida
  pinMode(pinPWM, OUTPUT);
  pinMode(pinDAC, OUTPUT);
  pinMode(pinADCPWM, INPUT);
  pinMode(pinADCDAC, INPUT);

  //Configuración del PWM
  ledcAttach(pinPWM, frequencyPWM, resolutionPWM); //Configuración del PWM
}

void loop() {
  //If con operadores ternarios
  int val = state ? 255 : 0;

  //Recorrido ascendente y descendente en un solo for usando valor absoluto
  for (int i = 0; i < 256; i++) {
    dacWrite(pinDAC, abs(val - i));
    ledcWrite(pinPWM, abs(val - i));
    Serial.print("PWM:");
    Serial.print(analogRead(pinADCPWM));
    Serial.print(",");
    Serial.print("DAC:");
    Serial.println(analogRead(pinADCDAC));
    delayMicroseconds(timedelay);
  }
  
  //Cambio de estado
  state = !state;
}
