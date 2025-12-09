#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

// --- CONFIGURACIÓN DEL ESCENARIO DE PRUEBA ---
#define NUM_ITEMS 10       // Cantidad de paquetes (n)
#define CAPACIDAD_MAX 100.0 // Capacidad del camión (W) 
#define NUM_PARTICULAS 20  // Tamaño del enjambre
#define MAX_ITERACIONES 50 // Iteraciones del algoritmo

// Coeficientes PSO
#define W_INERCIA 0.7
#define C1 2.0 // Cognitivo
#define C2 2.0 // Social

// Estructura de un Paquete
typedef struct {
    int id;
    double peso;      // w_j 
    double prioridad; // p_j
} Item;

// Estructura de una Partícula
typedef struct {
    int posicion[NUM_ITEMS];     // 0 o 1 (Binario)
    double velocidad[NUM_ITEMS]; // Real
    double best_pos[NUM_ITEMS];  // Mejor posición personal (pbest)
    double best_fitness;         // Mejor valor alcanzado
    double current_fitness;
} Particula;

// Datos de prueba (Hardcoded para facilitar la demo)
Item items[NUM_ITEMS] = {
    {1, 10, 5}, {2, 20, 10}, {3, 30, 20}, {4, 15, 8}, {5, 25, 15},
    {6, 10, 5}, {7, 5, 12},  {8, 40, 25}, {9, 12, 7}, {10, 8, 4}
};

double gbest_fitness = -1.0;
int gbest_pos[NUM_ITEMS];

// --- FUNCIONES AUXILIARES ---

// Función Sigmoide para Binarización
// Esta función transforma la velocidad continua a probabilidad [0, 1]
double sigmoide(double v) {
    return 1.0 / (1.0 + exp(-v));
}

// Generar random entre 0 y 1
double rand_01() {
    return (double)rand() / (double)RAND_MAX;
}

// Calcular Fitness (Suma de prioridades respetando peso)
double evaluar_fitness(int posicion[]) {
    double peso_total = 0;
    double prioridad_total = 0;

    for (int i = 0; i < NUM_ITEMS; i++) {
        if (posicion[i] == 1) {
            peso_total += items[i].peso;
            prioridad_total += items[i].prioridad;
        }
    }

    // Penalización: Si excede la capacidad, la solución no vale nada (0)
    if (peso_total > CAPACIDAD_MAX) {
        return 0.0; // Solución inválida
    }
    
    return prioridad_total;
}

int main() {
    srand(time(NULL));
    Particula enjambre[NUM_PARTICULAS];

    // 1. Inicialización
    printf("Iniciando PSO para optimizacion logistica...\n");
    printf("Capacidad Camion: %.2f\n", CAPACIDAD_MAX);
    
    for (int i = 0; i < NUM_PARTICULAS; i++) {
        for (int j = 0; j < NUM_ITEMS; j++) {
            enjambre[i].velocidad[j] = 0; 
            // Inicialización aleatoria binaria
            enjambre[i].posicion[j] = (rand() % 2);
            enjambre[i].best_pos[j] = enjambre[i].posicion[j];
        }
        enjambre[i].current_fitness = evaluar_fitness(enjambre[i].posicion);
        enjambre[i].best_fitness = enjambre[i].current_fitness;

        // Actualizar Global Best
        if (enjambre[i].current_fitness > gbest_fitness) {
            gbest_fitness = enjambre[i].current_fitness;
            for(int k=0; k<NUM_ITEMS; k++) gbest_pos[k] = enjambre[i].posicion[k];
        }
    }

    // 2. Bucle Principal (Iteraciones)
    printf("\n--- Comienzo de Iteraciones ---\n");
    for (int t = 0; t < MAX_ITERACIONES; t++) {
        
        for (int i = 0; i < NUM_PARTICULAS; i++) {
            for (int j = 0; j < NUM_ITEMS; j++) {
                // A. Actualizar Velocidad (Ecuación estándar PSO)
                double r1 = rand_01();
                double r2 = rand_01();
                
                enjambre[i].velocidad[j] = W_INERCIA * enjambre[i].velocidad[j] 
                                         + C1 * r1 * (enjambre[i].best_pos[j] - enjambre[i].posicion[j])
                                         + C2 * r2 * (gbest_pos[j] - enjambre[i].posicion[j]);

                // B. Binarización (Sigmoide + Regla de decisión)
                double prob = sigmoide(enjambre[i].velocidad[j]);
                if (rand_01() < prob) {
                    enjambre[i].posicion[j] = 1;
                } else {
                    enjambre[i].posicion[j] = 0;
                }
            }

            // C. Evaluar nueva posición
            enjambre[i].current_fitness = evaluar_fitness(enjambre[i].posicion);

            // D. Actualizar PBest
            if (enjambre[i].current_fitness > enjambre[i].best_fitness) {
                enjambre[i].best_fitness = enjambre[i].current_fitness;
                for(int k=0; k<NUM_ITEMS; k++) enjambre[i].best_pos[k] = enjambre[i].posicion[k];
            }

            // E. Actualizar GBest
            if (enjambre[i].current_fitness > gbest_fitness) {
                gbest_fitness = enjambre[i].current_fitness;
                for(int k=0; k<NUM_ITEMS; k++) gbest_pos[k] = enjambre[i].posicion[k];
            }
        }
        // Imprimir convergencia para el gráfico
        if (t % 5 == 0 || t == MAX_ITERACIONES - 1)
            printf("Iteracion %d: Mejor Prioridad Global = %.2f\n", t, gbest_fitness);
    }

    // 3. Mostrar Resultados Finales
    printf("\n--- RESULTADO FINAL ---\n");
    printf("Prioridad Total Maxima: %.2f\n", gbest_fitness);
    printf("Paquetes seleccionados (ID): ");
    
    double peso_final = 0;
    for (int j = 0; j < NUM_ITEMS; j++) {
        if (gbest_pos[j] == 1) {
            printf("%d ", items[j].id);
            peso_final += items[j].peso;
        }
    }
    printf("\nPeso Total: %.2f / %.2f\n", peso_final, CAPACIDAD_MAX);

    return 0;
}