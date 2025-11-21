/**
 * Alunos: Tiago Amarilha Rodrigues e Vinícius marques Diniz
 */
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define INF 999999999

int random_n() {
    return (rand() % 1000) + 1;
}

int main(int argc, char *argv[]) {
    if (argc != 3) {
        printf("Uso: %s <num_vertices> <densidade_arestas>\n", argv[0]);
        return 1;
    }

    int vertices = atoi(argv[1]);
    double densidade = atof(argv[2]);

    if (densidade < 0 || densidade > 1) {
        printf("A densidade deve ser um valor entre 0 e 1.\n");
        return 1;
    }

    int edges = (int)(densidade * vertices * (vertices - 1));

    int **mat = malloc(vertices * sizeof(int *));
    for (int i = 0; i < vertices; i++) {
        mat[i] = malloc(vertices * sizeof(int));
        for (int j = 0; j < vertices; j++)
            mat[i][j] = INF;
        mat[i][i] = 0;
    }

    srand(time(NULL));

    int count = 0;
    while (count < edges) {
        int u = rand() % vertices;
        int v = rand() % vertices;

        if (u != v && mat[u][v] == INF) {
            mat[u][v] = random_n();
            count++;
        }
    }

    char filename[256];
    snprintf(filename, sizeof(filename), "%s_%s.txt", argv[1], argv[2]);

    FILE *f = fopen(filename, "w");
    if (!f) {
        printf("Erro ao criar %s\n", filename);
        return 1;
    }

    fprintf(f, "%d\n", vertices);

    for (int i = 0; i < vertices; i++) {
        for (int j = 0; j < vertices; j++) {
            if (mat[i][j] == INF)
                fprintf(f, "INF ");
            else
                fprintf(f, "%d ", mat[i][j]);
        }
        fprintf(f, "\n");
    }

    fclose(f);

    for (int i = 0; i < vertices; i++)
        free(mat[i]);
    free(mat);

    printf("Grafo salvo em %s\n", filename);

    return 0;
}
