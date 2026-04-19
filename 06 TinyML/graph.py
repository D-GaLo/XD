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
condiciones de un invernadero, y crea un gráfico de dispersión 
(scatter plot) para visualizar cómo se distribuyen los datos de 
temperatura y humedad, y cómo se clasifican en las categorías de
estado (peligro, óptimo, advertencia).
"""

# Bibliotecas necesarias
import pandas as pd
import matplotlib.pyplot as plt
import seaborn as sns

# 1. CARGAR DATOS
# Lee el archivo generado por data_random.py, que contiene las columnas 'temperatura', 'humedad' y 'estado'
try:
    df = pd.read_csv('datos_invernadero.csv')
    print(f"Archivo cargado con éxito: {len(df)} filas encontradas.")
except FileNotFoundError:
    print("Error: No encuentro el archivo 'datos_invernadero.csv'.")
    print("Asegúrate de que esté en la misma carpeta que este script.")
    exit()

# 2. PREPARAR GRÁFICO
plt.figure(figsize=(10, 8))
sns.set_style("whitegrid")

# Crear etiquetas legibles para la leyenda (en lugar de 0, 1, 2)
label_map = {
    1: 'Zona Óptima',
    2: 'Advertencia',
    0: 'Peligro'
}
# Creamos una columna temporal con los nombres
df['Estado_Label'] = df['estado'].map(label_map)

# Colores personalizados
colores = {
    'Zona Óptima': '#2ecc71',      # Verde
    'Advertencia': '#f39c12',   # Naranja
    'Peligro': '#e74c3c' # Rojo
}

# 3. DIBUJAR PUNTOS (Scatter Plot)
sns.scatterplot(
    data=df,
    x='temperatura',
    y='humedad',
    hue='Estado_Label',
    palette=colores,
    alpha=0.6,
    s=30
)

# 4. (OPCIONAL) DIBUJAR LÍMITES IDEALES
# Esto dibuja los círculos teóricos sobre los datos reales para comparar
circle_happy = plt.Circle((20, 65), 10, color='green', fill=False, linestyle='--', linewidth=2)
circle_warn = plt.Circle((20, 65), 30, color='orange', fill=False, linestyle='--', linewidth=2)
plt.gca().add_patch(circle_happy)
plt.gca().add_patch(circle_warn)

# 5. ETIQUETAS Y GUARDAR
plt.title('Análisis de Datos: Invernadero', fontsize=16)
plt.xlabel('Temperatura (°C)')
plt.ylabel('Humedad (%)')
plt.xlim(0, 100)
plt.ylim(0, 100)
plt.legend(title='Estado detectado', loc='upper right')

plt.tight_layout()
plt.savefig('graph.png')
plt.show()