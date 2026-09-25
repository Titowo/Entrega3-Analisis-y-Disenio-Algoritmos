# Optimización de Mochila con PSO

Sistema de optimización que utiliza **Particle Swarm Optimization (PSO)** para resolver el problema clásico de la mochila, maximizando la prioridad total de los paquetes seleccionados sin exceder la capacidad del camión.

## 📝 Descripción

El proyecto implementa un algoritmo swarm-based para encontrar la combinación óptima de paquetes dentro de restricciones de peso. Cada paquete tiene un peso y una prioridad, y el objetivo es seleccionar la combinación que maximice la prioridad total manteniendo el peso por debajo del límite del camión.

### Algoritmo PSO
- **Enjambre**: 20 partículas iterando por 50 ciclos
- **Espacio de búsqueda binario**: Cada partícula representa una solución candidata con selección (1) o no selección (0) de cada paquete
- **Función sigmoide**: Para convertir velocidad continua en probabilidad de binarización
- **Fitness function**: Suma de prioridades con penalización si se excede la capacidad

## 📁 Estructura de Archivos

```
bsop-mochila-uni/
├── bpso_mochila.c     # Código fuente principal en C
└── main.exe           # Ejecutable compilado
```

### `bpso_mochila.c`
- Configuración de parámetros del escenario (10 artículos, capacidad 100)
- Estructuras de datos: `Item` (paquete) y `Particula` (solución candidata)
- Funciones auxiliares: sigmoide, generación de random, evaluación de fitness
- Bucle principal de iteraciones PSO (actualizar velocidad, binarización, pbest/gbest)
- Output: paquetes seleccionados, prioridad máxima y peso total

## ▶️ Ejecución

### Compilar desde código fuente
```bash
gcc bpso_mochila.c -o main.exe -lm
./main.exe
```

### Ejecutar directamente
```bash
./main.exe
```

**Salida esperada:**
```
Iniciando PSO para optimizacion logistica...
Capacidad Camion: 100.00

--- Comienzo de Iteraciones ---
Iteracion 0: Mejor Prioridad Global = ...
Iteracion 5: Mejor Prioridad Global = ...
...
Iteracion 50: Mejor Prioridad Global = ...

--- RESULTADO FINAL ---
Prioridad Total Maxima: XX.XX
Paquetes seleccionados (ID): X X X X X
Peso Total: XX.XX / 100.00
```

## 🛠️ Habilidades y Tecnologías Demostradas

| Habilidad | Nivel |
|-----------|-------|
| Programación en lenguaje C | Avanzado |
| Implementación de algoritmos de optimización (PSO) | Intermedio |
| Estructuras de datos y punteros | Avanzado |
| Generación de números aleatorios y estadística | Intermedio |
| Resolución de problemas de optimización combinatoria | Intermedio |
| Compilación y ejecución en entornos CLI | Básico |

## 🎯 Parámetros del Proyecto

| Parámetro | Valor | Descripción |
|-----------|-------|-------------|
| `NUM_ITEMS` | 10 | Cantidad de paquetes (n) |
| `CAPACIDAD_MAX` | 100.0 | Capacidad máxima del camión (W) |
| `NUM_PARTICULAS` | 20 | Tamaño del enjambre |
| `MAX_ITERACIONES` | 50 | Número de iteraciones del algoritmo |
| `W_INERCIA` | 0.7 | Coeficiente de inercia |
| `C1, C2` | 2.0 | Coeficientes cognitivo y social |

## 🚀 Posibles Mejoras Futuras

- ✅ Interfaz de línea de comandos para parámetros personalizados
- ✅ Soporte para archivos de entrada con diferentes escenarios
- ✅ Visualización gráfica de la convergencia del algoritmo
- ✅ Implementación de variantes de PSO (inercia adaptativa, vecindad topológica)
- ✅ Comparación con otros algoritmos evolutivos (GA, Differential Evolution)

## 📚 Referencias

- Original algorithm: Particle Swarm Optimization (Kennedy & Eberhart, 1995)
- Knapsack problem: Optimization combinatorial clásica
- Función sigmoide: Transformación probabilística para binarización

---

**Hecho usando C y algoritmos de optimización**