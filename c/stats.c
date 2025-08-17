
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>

int cmp_int(const void *a, const void *b) {
    int x = *(const int*)a;
    int y = *(const int*)b;
    return (x > y) - (x < y);
}

double mean(const int *arr, int n) {
    long long sum = 0;
    for (int i = 0; i < n; ++i) sum += arr[i];
    return (double)sum / (double)n;
}

double median(int *arr, int n) {
    qsort(arr, n, sizeof(int), cmp_int);
    if (n % 2 == 1) {
        return (double)arr[n/2];
    } else {
        return (arr[n/2 - 1] + arr[n/2]) / 2.0;
    }
}

int collect_modes_from_sorted(const int *sorted, int n, int **modes_out) {
    if (n == 0) { *modes_out = NULL; return 0; }

    int maxCount = 1;
    int curCount = 1;

    for (int i = 1; i < n; ++i) {
        if (sorted[i] == sorted[i-1]) {
            curCount++;
        } else {
            if (curCount > maxCount) maxCount = curCount;
            curCount = 1;
        }
    }
    if (curCount > maxCount) maxCount = curCount;

    int *modes = (int*)malloc(sizeof(int)*n);
    if (!modes) { perror("malloc"); exit(1); }
    int m = 0;
    curCount = 1;
    for (int i = 1; i < n; ++i) {
        if (sorted[i] == sorted[i-1]) {
            curCount++;
        } else {
            if (curCount == maxCount) {
                modes[m++] = sorted[i-1];
            }
            curCount = 1;
        }
    }
    if (curCount == maxCount) {
        modes[m++] = sorted[n-1];
    }

    *modes_out = modes;
    return m;
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <int1> <int2> ...\n", argv[0]);
        return 1;
    }

    int n = argc - 1;
    int *data = (int*)malloc(sizeof(int)*n);
    int *copy_for_median = (int*)malloc(sizeof(int)*n);
    int *copy_for_mode = (int*)malloc(sizeof(int)*n);
    if (!data || !copy_for_median || !copy_for_mode) {
        perror("malloc");
        return 1;
    }

    for (int i = 0; i < n; ++i) {
        char *endptr = NULL;
        errno = 0;
        long val = strtol(argv[i+1], &endptr, 10);
        if (errno != 0 || *endptr != '\0') {
            fprintf(stderr, "Invalid integer: %s\n", argv[i+1]);
            free(data); free(copy_for_median); free(copy_for_mode);
            return 1;
        }
        data[i] = (int)val;
        copy_for_median[i] = data[i];
        copy_for_mode[i] = data[i];
    }

    printf("Count: %d\n", n);
    printf("Input: ");
    for (int i = 0; i < n; ++i) {
        printf("%d%s", data[i], (i+1<n) ? " " : "");
    }
    printf("\n");

    double mean_val = mean(data, n);
    double median_val = median(copy_for_median, n);

    qsort(copy_for_mode, n, sizeof(int), cmp_int);
    int *modes = NULL;
    int modes_count = collect_modes_from_sorted(copy_for_mode, n, &modes);

    printf("Mean: %.2f\n", mean_val);
    printf("Median: %.2f\n", median_val);
    printf("Mode(s): ");
    for (int i = 0; i < modes_count; ++i) {
        printf("%d%s", modes[i], (i+1<modes_count) ? " " : "");
    }
    printf("\n");

    free(data);
    free(copy_for_median);
    free(copy_for_mode);
    free(modes);
    return 0;
}
