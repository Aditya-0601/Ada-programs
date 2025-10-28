#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Function to multiply two square matrices of size n
void multiply_matrices(int n) {
    int padded_n = (n % 2 == 0) ? n : n + 1;
    int **A, **B, **C;
    int i, j, k;

    A = (int **)malloc(padded_n * sizeof(int *));
    B = (int **)malloc(padded_n * sizeof(int *));
    C = (int **)malloc(padded_n * sizeof(int *));
    for (i = 0; i < padded_n; i++) {
        A[i] = (int *)calloc(padded_n, sizeof(int));
        B[i] = (int *)calloc(padded_n, sizeof(int));
        C[i] = (int *)calloc(padded_n, sizeof(int));
    }

    for (i = 0; i < n; i++)
        for (j = 0; j < n; j++) {
            A[i][j] = rand() % 10;
            B[i][j] = rand() % 10;
        }

    clock_t start = clock();
    for (i = 0; i < padded_n; i++)
        for (j = 0; j < padded_n; j++)
            for (k = 0; k < padded_n; k++)
                C[i][j] += A[i][k] * B[k][j];
    clock_t end = clock();

    double time_taken = ((double)(end - start)) / CLOCKS_PER_SEC;
    printf("Original size: %dx%d, Used size: %dx%d, Time taken: %f seconds\n",
           n, n, padded_n, padded_n, time_taken);

    for (i = 0; i < padded_n; i++) {
        free(A[i]);
        free(B[i]);
        free(C[i]);
    }
    free(A);
    free(B);
    free(C);
}

int main() {
    srand(time(NULL));
    int sizes[] = {101, 200, 305, 400, 509};
    int num_sizes = sizeof(sizes) / sizeof(sizes[0]);
    for (int i = 0; i < num_sizes; i++) {
        multiply_matrices(sizes[i]);
    }
    return 0;
}
