#include <stdio.h>
#include <stdlib.h>

// Helper function for qsort
int compare(const void *a, const void *b) {
    return (*(int*)a - *(int*)b);
}

double calc_mean(int *arr, int n) {
    double sum = 0;
    for(int i = 0; i < n; i++) {
        sum += arr[i];
    }
    return sum / n;
}

double calc_median(int *arr, int n) {
    // Sorting directly modifies the array, standard in procedural C
    qsort(arr, n, sizeof(int), compare);
    if (n % 2 != 0) return (double)arr[n/2];
    return (double)(arr[(n-1)/2] + arr[n/2]) / 2.0;
}

int calc_mode(int *arr, int n) {
    qsort(arr, n, sizeof(int), compare);
    int max_count = 1, res = arr[0], count = 1;
    for (int i = 1; i < n; i++) {
        if (arr[i] == arr[i - 1]) count++;
        else {
            if (count > max_count) {
                max_count = count;
                res = arr[i - 1];
            }
            count = 1;
        }
    }
    if (count > max_count) res = arr[n - 1];
    return res;
}

int main() {
    int n = 8;
    // Manual memory management via malloc
    int *data = (int *)malloc(n * sizeof(int));
    if (data == NULL) {
        printf("Memory allocation failed\n");
        return 1;
    }

    int initial_data[] = {4, 1, 2, 2, 3, 5, 2, 4};
    for(int i = 0; i < n; i++) data[i] = initial_data[i];

    printf("Data: ");
    for(int i = 0; i < n; i++) printf("%d ", data[i]);
    printf("\nMean: %.2f\n", calc_mean(data, n));
    printf("Median: %.2f\n", calc_median(data, n));
    printf("Mode: %d\n", calc_mode(data, n));

    // Manual memory cleanup
    free(data);
    return 0;
}
