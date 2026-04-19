"""
Universidad Nacional Autónoma de México
Facultad de Ciencias
Licenciatura en Ciencias de la Computación
Seminario de Ciencias de la Computación A: Introducción al Internet de las Cosas

Escrito por: M. en I. Valente Vázquez Velázquez
Última modificación: 15-marzo-2026
https://sites.google.com/ciencias.unam.mx/introduccion-iot-fc/inicio

Descripción:
Este programa carga un conjunto de datos previamente generado sobre las
condiciones de un invernadero, y entrena un modelo de aprendizaje automático
para clasificar las condiciones en categorías de estado (peligro, óptimo, advertencia).
Luego, convierte el modelo entrenado a formato TensorFlow Lite y lo guarda en un archivo .h
para su uso en un microcontrolador ESP32. Además, se generan y guardan gráficas de 
precisión y pérdida durante el entrenamiento.
"""

# 0. IMPORTAR BIBLIOTECAS
import tensorflow as tf
import pandas as pd
import matplotlib.pyplot as plt

# 1. CARGAR DATOS DESDE CSV
# Asegúrate de que 'datos_invernadero.csv' esté en la misma carpeta que este script
df = pd.read_csv('datos_invernadero.csv')
print("Datos cargados exitosamente:")
print(df.head()) # Ver las primeras filas de datos

# Separar entradas (X) y salidas (y)
# X = Temperatura y Humedad
inputs = df[['temperatura', 'humedad']].values

# y = La etiqueta correcta (0, 1 o 2) que ya viene en el CSV
outputs = df['estado'].values

# 2. PREPROCESAMIENTO
# Normalizar entradas (de 0-100 a 0-1)
# IMPORTANTE: Solo hacemos esto UNA vez. Asegura que los datos estén en el rango esperado por el modelo.
inputs = inputs / 100.0

# 3. CREAR EL MODELO
# El modelo es una red neuronal secuencial con:
# - Capa oculta 1: 16 neuronas, función de activación ReLU
# - Capa oculta 2: 16 neuronas, función de activación ReLU
# - Capa de salida: 3 neuronas (una por clase), función de activación Softmax
model = tf.keras.Sequential([
    tf.keras.layers.Dense(16, activation='relu', input_shape=(2,)), 
    tf.keras.layers.Dense(16, activation='relu'), 
    tf.keras.layers.Dense(3, activation='softmax') 
])

# Compilar el modelo con optimizador Adam y función de pérdida de entropía cruzada.
# 'sparse_categorical_crossentropy' se usa cuando las etiquetas (y) son enteros (0, 1, 2).
model.compile(optimizer='adam', loss='sparse_categorical_crossentropy', metrics=['accuracy'])

# 4. ENTRENAR
print("Iniciando entrenamiento...")
# Capturamos el historial del entrenamiento para graficar después
history = model.fit(inputs, outputs, epochs=100)

# --- NUEVA SECCIÓN: GUARDAR GRÁFICAS ---
print("\nGuardando gráficas de entrenamiento...")

# Gráfica 1: Accuracy (Precisión) vs Epochs
plt.figure(figsize=(10, 5)) # Crear una figura
plt.plot(history.history['accuracy'], label='Precisión (Accuracy)')
plt.title('Precisión de Entrenamiento vs Épocas')
plt.ylabel('Precisión')
plt.xlabel('Época')
plt.legend(loc="lower right")
plt.grid(True)
plt.savefig('grafica_accuracy.png') # Guardar la figura como imagen
print("- Gráfica de Accuracy guardada como 'grafica_accuracy.png'")
plt.close() # Cerrar la figura para liberar memoria

# Gráfica 2: Loss (Pérdida) vs Epochs
plt.figure(figsize=(10, 5)) # Crear otra figura
plt.plot(history.history['loss'], label='Pérdida (Loss)')
plt.title('Pérdida de Entrenamiento vs Épocas')
plt.ylabel('Pérdida')
plt.xlabel('Época')
plt.legend(loc="upper right")
plt.grid(True)
plt.savefig('grafica_loss.png') # Guardar la figura como imagen
print("- Gráfica de Loss guardada como 'grafica_loss.png'")
plt.close() # Cerrar la figura

# 5. CONVERTIR A HEX (Para ESP32)
# Convertir el modelo entrenado a formato TensorFlow Lite
converter = tf.lite.TFLiteConverter.from_keras_model(model)
tflite_model = converter.convert()

# 6. FUNCIÓN PARA IMPRIMIR EL MODELO PARA ESP32 (Formato array C .h)
def hex_to_c_array(hex_data, var_name):
    c_str = ''
    c_str += 'const unsigned char ' + var_name + '[] = {\n'
    for i, val in enumerate(hex_data):
        c_str += '0x{:02x}, '.format(val)
        if (i + 1) % 12 == 0: c_str += '\n'
    c_str += '\n};\n'
    c_str += 'const unsigned int ' + var_name + '_len = ' + str(len(hex_data)) + ';\n'
    return c_str

# --- NUEVA SECCIÓN: GUARDAR MODELO EN ARCHIVO .TXT ---
print("\nGenerando archivo con el modelo para ESP32...")
c_model = hex_to_c_array(tflite_model, "plant_model")

# Nombre del archivo de destino
filename = 'plant_model.h'

# Guardar el contenido en el archivo de texto
with open(filename, 'w') as f:
    f.write(c_model)

print("- Archivo de modelo guardado exitosamente como '{}'".format(filename))
print("Puedes copiar el contenido de este archivo directamente a tu archivo plant_model.h en Arduino.")