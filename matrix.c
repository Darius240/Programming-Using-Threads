#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <time.h>

#define MAX 20
#define NUM_THREADS 10

int matA[MAX][MAX];
int matB[MAX][MAX];

int matSumResult[MAX][MAX];
int matDiffResult[MAX][MAX];
int matProductResult[MAX][MAX];

typedef struct {
    int startRow;
    int endRow;
} thread_block_t;

void fillMatrix(int matrix[MAX][MAX]) {
    for (int i = 0; i < MAX; i++) {
        for (int j = 0; j < MAX; j++) {
            matrix[i][j] = rand() % 10 + 1;
        }
    }
}

void printMatrix(int matrix[MAX][MAX]) {
    for (int i = 0; i < MAX; i++) {
        for (int j = 0; j < MAX; j++) {
            printf("%5d", matrix[i][j]);
        }
        printf("\n");
    }
    printf("\n");
}

// Thread worker that handles a *block* of rows.
// This keeps the assignment requirement: 10 threads total.
void* computeBlock(void* args) {
    thread_block_t* block = (thread_block_t*) args;

    for (int r = block->startRow; r <= block->endRow; r++) {
        for (int c = 0; c < MAX; c++) {

            // SUM
            matSumResult[r][c] = matA[r][c] + matB[r][c];

            // DIFF
            matDiffResult[r][c] = matA[r][c] - matB[r][c];

            // PRODUCT
            int total = 0;
            for (int k = 0; k < MAX; k++) {
                total += matA[r][k] * matB[k][c];
            }
            matProductResult[r][c] = total;
        }
    }

    free(block);
    return NULL;
}

int main() {

    srand(time(NULL));

    // Fill both matrices
    fillMatrix(matA);
    fillMatrix(matB);

    printf("Matrix A:\n");
    printMatrix(matA);
    printf("Matrix B:\n");
    printMatrix(matB);

    pthread_t threads[NUM_THREADS];
    int rowsPerThread = MAX / NUM_THREADS;

    // Spawn 10 threads
    for (int i = 0; i < NUM_THREADS; i++) {
        thread_block_t* block = malloc(sizeof(thread_block_t));
        block->startRow = i * rowsPerThread;
        block->endRow = block->startRow + rowsPerThread - 1;

        int rc = pthread_create(&threads[i], NULL, computeBlock, block);
        if (rc != 0) {
            printf("Error: pthread_create failed with code %d\n", rc);
            exit(1);
        }
    }

    // Join all threads
    for (int i = 0; i < NUM_THREADS; i++) {
        int rc = pthread_join(threads[i], NULL);
        if (rc != 0) {
            printf("Error: pthread_join failed with code %d\n", rc);
            exit(1);
        }
    }

    // Print results
    printf("Results:\n");

    printf("Sum:\n");
    printMatrix(matSumResult);

    printf("Difference:\n");
    printMatrix(matDiffResult);

    printf("Product:\n");
    printMatrix(matProductResult);

    return 0;
}
