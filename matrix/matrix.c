
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <time.h>

#define NUM_THREADS 10
#define MAX 20

int matA[MAX][MAX];
int matB[MAX][MAX];

int matSumResult[MAX][MAX];
int matDiffResult[MAX][MAX];
int matProductResult[MAX][MAX];

// Fill a matrix with random values.
void fillMatrix(int matrix[MAX][MAX]) {
    for (int i = 0; i < MAX; i++) {
        for (int j = 0; j < MAX; j++) {
            matrix[i][j] = rand() % 10 + 1;
        }
    }
}

// Print a matrix.
void printMatrix(int matrix[MAX][MAX]) {
    for (int i = 0; i < MAX; i++) {
        for (int j = 0; j < MAX; j++) {
            printf("%5d", matrix[i][j]);
        }
        printf("\n");
    }
    printf("\n");
}

// Compute matrix addition.
void* computeSum(void* args) {
    int thread_id = *(int*)args;

    int start = thread_id * MAX / NUM_THREADS;
    int end = (thread_id + 1) * MAX / NUM_THREADS;

    for (int i = start; i < end; i++) {
        for (int j = 0; j < MAX; j++) {
            matSumResult[i][j] =
                matA[i][j] + matB[i][j];
        }
    }

    return NULL;
}

// Compute matrix subtraction.
void* computeDiff(void* args) {
    int thread_id = *(int*)args;

    int start = thread_id * MAX / NUM_THREADS;
    int end = (thread_id + 1) * MAX / NUM_THREADS;

    for (int i = start; i < end; i++) {
        for (int j = 0; j < MAX; j++) {
            matDiffResult[i][j] =
                matA[i][j] - matB[i][j];
        }
    }

    return NULL;
}

// Compute matrix multiplication.
void* computeProduct(void* args) {
    int thread_id = *(int*)args;

    int start = thread_id * MAX / NUM_THREADS;
    int end = (thread_id + 1) * MAX / NUM_THREADS;

    for (int i = start; i < end; i++) {
        for (int j = 0; j < MAX; j++) {

            int sum = 0;

            for (int k = 0; k < MAX; k++) {
                sum += matA[i][k] * matB[k][j];
            }

            matProductResult[i][j] = sum;
        }
    }

    return NULL;
}

// Each thread performs all three operations
// on its assigned two rows.
void* computeAll(void* args) {
    computeSum(args);
    computeDiff(args);
    computeProduct(args);

    return NULL;
}

int main(void) {

    srand(time(0));  // Do Not Remove.

    // 0. Matrix size is fixed at 20 using MAX.

    // 1. Fill both matrices with random values.
    fillMatrix(matA);
    fillMatrix(matB);

    // 2. Print the initial matrices.
    printf("Matrix A:\n");
    printMatrix(matA);

    printf("Matrix B:\n");
    printMatrix(matB);

    // 3. Create pthread objects and thread IDs.
    pthread_t threads[NUM_THREADS];
    int thread_ids[NUM_THREADS];

    // 4. Create exactly 10 worker threads.
    for (int i = 0; i < NUM_THREADS; i++) {

        thread_ids[i] = i;

        if (pthread_create(&threads[i], NULL,
                           computeAll,
                           &thread_ids[i]) != 0) {

            fprintf(stderr,
                    "Failed to create thread %d\n", i);

            for (int j = 0; j < i; j++) {
                pthread_join(threads[j], NULL);
            }

            return EXIT_FAILURE;
        }
    }

    // 5. Wait for all threads to finish.
    for (int i = 0; i < NUM_THREADS; i++) {

        if (pthread_join(threads[i], NULL) != 0) {
            fprintf(stderr,
                    "Failed to join thread %d\n", i);

            return EXIT_FAILURE;
        }
    }

    // 6. Print the results.
    printf("Results:\n");

    printf("Sum:\n");
    printMatrix(matSumResult);

    printf("Difference:\n");
    printMatrix(matDiffResult);

    printf("Product:\n");
    printMatrix(matProductResult);

    return 0;
}
