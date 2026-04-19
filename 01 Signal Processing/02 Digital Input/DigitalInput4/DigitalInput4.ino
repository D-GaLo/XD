/*
  Universidad Nacional Autónoma de México
  Facultad de Ciencias
  Licenciatura en Ciencias de la Computación
  Seminario de Ciencias de la Computación A: Introducción al Internet de las Cosas

  Escrito por: M. en I. Valente Vázquez Velázquez
  Última modificación: 1-enero-2026
  https://sites.google.com/ciencias.unam.mx/introduccion-iot-fc/inicio

  Elemplo 06: Establacer un umbral de operación al presionar los botones,
  es decir, evitar dobles pulsasiones
*/

// Definir el pin a utilizar
#define PinBotton_PullUp 4

// Declarar las variables globales
int count = 0;                    // Contador de pulsaciones
long timeCounter = 0;             // Variable auxiliar para "contar el tiempo"
const int timeThreshold = 200;    // Umbral para evitar doble pusación

void setup() {
  //Inicializzar la comunicación serial
  Serial.begin(115200);

  //Configurar el pin como entrada
  pinMode(PinBotton_PullUp, INPUT);
}

void loop() {
  //Asignar el valor de la señal digital de entrada a una variable
  int in_up = digitalRead(PinBotton_PullUp);

  //Si existe un cambio en la señal de default (de alto a bajo, en este caso)
  //entonces se aplica un contador positivo. Se compara el tiempo de ejecución 
  //contra la suma del último valor de ejecución más un umbral, esto para
  //evitar dobles pulsasiones
  if (in_up == LOW) {
    if (millis() > timeCounter + timeThreshold) {
      count++;
      Serial.println(count);
      timeCounter = millis();
    }
  }
}
