/*
 *Universidad Nacional Autónoma de México
 *Facultad de Ciencias
 *Licenciatura en Ciencias de la Computación
 *Seminario de Ciencias de la Computación A: Introducción al Internet de las Cosas
 *
 *Escrito por: M. en I. Valente Vázquez Velázquez
 *Última modificación: 15-marzo-2026
 *https://sites.google.com/ciencias.unam.mx/introduccion-iot-fc/inicio
*/

// --- BIBLIOTECAS ---
#include "plant_model.h"      // Modelo exportado (usualmente un array de C con los pesos)
#include <tflm_esp32.h>       // Backend de TensorFlow Lite optimizado para ESP32
#include <eloquent_tinyml.h>  // Capa de abstracción (Wrapper) para simplificar el uso de TFLM
#include "DHT.h"              // Driver para la lectura de sensores de temperatura/humedad

// --- CONFIGURACIÓN DE HARDWARE Y MEMORIA ---
#define DHTPIN 32             // Pin GPIO donde está conectado el sensor
#define DHTTYPE DHT11         // Modelo del sensor (DHT11, DHT22, etc.)

// Definición de Operaciones (Ops): Cantidad de tipos de capas distintas en el modelo.
// Se recomienda un margen superior al conteo real (Dense, Softmax, Relu = 3, NUM_OPS = 5).
#define NUM_OPS 5

// Tensor Arena: Espacio en RAM estática para almacenar tensores intermedios durante la inferencia.
// Un modelo pequeño suele requerir entre 2KB y 4KB.
#define ARENA_SIZE 4096

// --- INSTANCIACIÓN DE OBJETOS ---
// Definimos una arquitectura secuencial con los parámetros de memoria establecidos
Eloquent::TF::Sequential<NUM_OPS, ARENA_SIZE> tf;
DHT dht(DHTPIN, DHTTYPE);

void setup() {
  Serial.begin(115200);
  dht.begin(); 

  // 1. Definir dimensiones de los Tensores de entrada y salida
  tf.setNumInputs(2);   // Feature vector: [Temperatura, Humedad]
  tf.setNumOutputs(3);  // Vector de probabilidad: [Peligro, Óptimo, Advertencia]

  // 2. Registro de Kernels (Operaciones necesarias para la inferencia)
  // Nota: 'Dense' en Keras equivale a 'FullyConnected' en la implementación de microcontroladores.
  tf.resolver.AddFullyConnected(); 
  tf.resolver.AddSoftmax();
  tf.resolver.AddRelu();

  // 3. Inicialización del modelo con el array de datos 'plant_model'
  while (!tf.begin(plant_model).isOk()) {
    Serial.println("Fallo en inicialización de Tensores:");
    Serial.println(tf.exception.toString());
    delay(1000);
  }
  Serial.println("Inferencia lista: Modelo cargado correctamente.");
}

void loop() {
  // --- ADQUISICIÓN DE DATOS ---
  float t_real = dht.readTemperature();
  float h_real = dht.readHumidity();

  if (isnan(t_real) || isnan(h_real)) {
    Serial.println("Error Crítico: Sensor DHT11 no responde.");
    delay(2000);
    return;
  }

  // --- NORMALIZACIÓN / ESCALAMIENTO ---
  // El modelo fue entrenado con datos normalizados (Min-Max Scaling 0-1).
  // Mapeamos el rango 0-100 a 0.0-1.0 para mantener la distribución estadística.
  float input_t = t_real / 100.0;
  float input_h = h_real / 100.0;

  // --- INFERENCIA ---
  float input_data[2] = { input_t, input_h };
  
  if (!tf.predict(input_data).isOk()) {
    Serial.println("Error en Inferencia:");
    Serial.println(tf.exception.toString());
    return;
  }

  // --- POST-PROCESAMIENTO ---
  // El wrapper devuelve directamente el índice del valor máximo (Argmax) en 'classification'.
  int estado = tf.classification;

  Serial.print("Muestras -> T: "); Serial.print(t_real); 
  Serial.print("°C | H: "); Serial.print(h_real); Serial.println("%");
  
  Serial.print("Clasificación de Red Neuronal: ");
  switch (estado) {
    case 1:  Serial.println("[ESTADO ÓPTIMO]"); break;
    case 2:  Serial.println("[ADVERTENCIA]"); break;
    default: Serial.println("[PELIGRO CRÍTICO]"); break;
  }

  delay(2000); // Frecuencia de muestreo (0.5 Hz)
}
