"""
Universidad Nacional Autónoma de México
Facultad de Ciencias
Licenciatura en Ciencias de la Computación
Seminario de Ciencias de la Computación A: Introducción al Internet de las Cosas

Escrito por: M. en I. Valente Vázquez Velázquez
Última modificación: 15-marzo-2026
https://sites.google.com/ciencias.unam.mx/introduccion-iot-fc/inicio

Descripción:
Este programa genera un conjunto de datos aleatorios para simular 
las condiciones de un invernadero, con variables de temperatura 
y humedad, y clasifica el estado del invernadero en tres categorías:
- Clase 0: Peligro (condiciones muy alejadas del óptimo)
- Clase 1: Estado óptimo (condiciones cercanas al óptimo)
- Clase 2: Advertencia (condiciones intermedias)  
"""

import pandas as pd
import numpy as np

# Configuración
CANTIDAD_DATOS = 2000
ARCHIVO_SALIDA = 'datos_invernadero.csv'

# Generar datos aleatorios entre 0 y 100
temperatura = np.random.uniform(0, 100, CANTIDAD_DATOS) 
humedad = np.random.uniform(0, 100, CANTIDAD_DATOS)
estados = []

for t, h in zip(temperatura, humedad):
    # Valores óptimos para temperatura y humedad
    tio = 15
    tfo = 25
    hio = 50
    hfo = 80

    # Centroides de los valores óptimos
    tc = (tio + tfo) / 2
    hc = (hio + hfo) / 2

    # Calcular la distancia al punto óptimo
    distancia = np.sqrt((t - tc)**2 + (h - hc)**2)
    
    # Asignar clase según la distancia al punto óptimo
    if distancia < 10:
        estados.append(1) # Clase 1: Estado óptimo
    elif distancia < 30:
        estados.append(2) # Clase 2: Advertencia
    else:
        estados.append(0) # Clase 0: Peligro

# Crear el DataFrame
df = pd.DataFrame({
    'temperatura': temperatura,
    'humedad': humedad,
    'estado': estados
})

# Redondear decimales para que se vea más limpio en el CSV
df = df.round(1)

# Guardar CSV
df.to_csv(ARCHIVO_SALIDA, index=False)

print(f"Archivo '{ARCHIVO_SALIDA}' generado con {CANTIDAD_DATOS} muestras.")