#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Binary search function
int binary_search(int arr[], int n, int x) {
    int l = 0, r = n - 1;
    while (l <= r) {
        int m = (l + r) / 2;
        if (arr[m] == x) return 1;
        if (arr[m] > x) r = m - 1;
        else l = m + 1;
    }
    return 0;
}

// Fill sorted array
void fill_array(int arr[], int n) {
    arr[0] = rand() % 10;
    for (int i = 1; i < n; i++) {
        arr[i] = arr[i - 1] + rand() % 10;
    }
}

int main() {
    srand(time(NULL));
    printf("N,AverageTime\n");

    int sizes[] = {100, 500, 1000, 2000, 3000, 4000, 5000};
    int num_sizes = sizeof(sizes) / sizeof(sizes[0]);
    int repetitions = 100000; // repeat many times for averaging

    for (int s = 0; s < num_sizes; s++) {
        int n = sizes[s];
        int *arr = malloc(n * sizeof(int));
        fill_array(arr, n);
        int x = arr[rand() % n]; // pick random element to search

        clock_t start = clock();
        for (int i = 0; i < repetitions; i++) {
            binary_search(arr, n, x);
        }
        clock_t end = clock();

        double avg_time = (double)(end - start) / CLOCKS_PER_SEC / repetitions;
        printf("%d,%e\n", n, avg_time);

        free(arr);
    }
    return 0;
}
