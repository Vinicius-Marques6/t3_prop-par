/**
 * Alunos: Tiago Amarilha Rodrigues e Vinícius marques Diniz
 * Implementação baseada no código em: https://www.geeksforgeeks.org/dsa/floyd-warshall-algorithm-dp-16/
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#include <time.h>

#define INF INT_MAX

void fw_sequential(int **dist, int n) {
    for (int k = 0; k < n; k++) {
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                if (dist[i][k] != INF && dist[k][j] != INF &&
                    dist[i][k] + dist[k][j] < dist[i][j]) {
                    dist[i][j] = dist[i][k] + dist[k][j];
                }
            }
        }
    }
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        printf("Uso: %s <nome_do_arquivo>\n", argv[0]);
        return 1;
    }

    char *filename = argv[1];
    FILE *file = fopen(filename, "r");
    if (!file) {
        printf("Erro ao abrir o arquivo\n");
        return 1;
    }

    int n;
    fscanf(file, "%d", &n);

    // Alocação de memória
    int **graph = (int **)malloc(n * sizeof(int *));
    for (int i = 0; i < n; i++) {
        graph[i] = (int *)malloc(n * sizeof(int));
    }

    // Leitura da matriz
    char buffer[10];
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            fscanf(file, "%s", buffer);
            if (strcmp(buffer, "INF") == 0) {
                graph[i][j] = INF;
            } else {
                graph[i][j] = atoi(buffer);
            }
        }
    }
    fclose(file);

    // Alocação e inicialização da matriz de distâncias
    int **dist = (int **)malloc(n * sizeof(int *));
    for (int i = 0; i < n; i++) {
        dist[i] = (int *)malloc(n * sizeof(int));
        for (int j = 0; j < n; j++) {
            dist[i][j] = graph[i][j];
        }
    }

    clock_t start = clock();

    // Execução do algoritmo
    fw_sequential(dist, n);

    clock_t end = clock();
    double time_spent = (double)(end - start) / CLOCKS_PER_SEC;
    
    printf("\nTempo de execução: %f segundos\n", time_spent);

    // Liberação de memória
    for (int i = 0; i < n; i++) {
        free(graph[i]);
        free(dist[i]);
    }
    free(graph);
    free(dist);

    return 0;
}
