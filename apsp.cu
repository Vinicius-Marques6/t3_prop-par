/**
 * Alunos: Tiago Amarilha Rodrigues e Vinícius marques Diniz
 * Implementação baseada no código em: https://www.geeksforgeeks.org/dsa/floyd-warshall-algorithm-dp-16/
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#include <cuda_runtime.h>

#define INF INT_MAX
#define BLOCK_SIZE 16

__global__ void fw_kernel(int *dist, int n, int k) {
    __shared__ int tile_row_k[BLOCK_SIZE];
    __shared__ int tile_col_k[BLOCK_SIZE];

    int block_row = blockIdx.y;
    int block_col = blockIdx.x;
    int thread_row = threadIdx.y;
    int thread_col = threadIdx.x;

    if (thread_row == 0) {
        int j_local = block_col * BLOCK_SIZE + thread_col;
        if (j_local < n) {
            tile_row_k[thread_col] = dist[k * n + j_local];
        } else {
            tile_row_k[thread_col] = INF;
        }
    }

    if (thread_col == 0) {
        int i_local = block_row * BLOCK_SIZE + thread_row;
        if (i_local < n) {
            tile_col_k[thread_row] = dist[i_local * n + k];
        } else {
            tile_col_k[thread_row] = INF;
        }
    }
    
    __syncthreads();

    int i = block_row * BLOCK_SIZE + thread_row;
    int j = block_col * BLOCK_SIZE + thread_col;
    
    if (i < n && j < n) {
        int ik_dist = tile_col_k[thread_row];
        int kj_dist = tile_row_k[thread_col];
        
        if (ik_dist != INF && kj_dist != INF) {
            int new_dist = ik_dist + kj_dist;
            if (dist[i * n + j] > new_dist) {
                dist[i * n + j] = new_dist;
            }
        }
    }
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        printf("Uso: %s <nome_do_arquivo>\n", argv[0]);
        return 1;
    }

    FILE *file = fopen(argv[1], "r");
    if (!file) {
        printf("Erro ao abrir o arquivo\n");
        return 1;
    }

    int n;
    fscanf(file, "%d", &n);

    size_t size = n * n * sizeof(int);
    int *h_dist = (int *)malloc(size);

    char buffer[10];
    for (int i = 0; i < n * n; i++) {
        fscanf(file, "%s", buffer);
        if (strcmp(buffer, "INF") == 0) {
            h_dist[i] = INF;
        } else {
            h_dist[i] = atoi(buffer);
        }
    }
    fclose(file);

    int *d_dist;
    cudaMalloc((void **)&d_dist, size);
    cudaMemcpy(d_dist, h_dist, size, cudaMemcpyHostToDevice);

    dim3 threadsPerBlock(BLOCK_SIZE, BLOCK_SIZE);
    dim3 numBlocks((n + threadsPerBlock.x - 1) / threadsPerBlock.x, (n + threadsPerBlock.y - 1) / threadsPerBlock.y);

    cudaEvent_t start, stop;
    cudaEventCreate(&start);
    cudaEventCreate(&stop);

    cudaEventRecord(start);

    for (int k = 0; k < n; k++) {
        fw_kernel<<<numBlocks, threadsPerBlock>>>(d_dist, n, k);
    }

    cudaEventRecord(stop);
    cudaEventSynchronize(stop);

    float milliseconds = 0;
    cudaEventElapsedTime(&milliseconds, start, stop);
    printf("\nTempo de execução (GPU): %f segundos\n", milliseconds / 1000.0f);

    cudaMemcpy(h_dist, d_dist, size, cudaMemcpyDeviceToHost);
    
    free(h_dist);
    cudaFree(d_dist);
    cudaEventDestroy(start);
    cudaEventDestroy(stop);

    return 0;
}