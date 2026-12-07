#include <stdio.h>
#include <stdlib.h>
#include <math.h>

int bubble_sort(int *arr, int size) {
    int temp, swapped;

    if (arr == NULL || size < 0) return -1;
    if (size <= 1) return 1;

    for (int i = 0; i < size - 1; i++) {
        swapped = 0;
        for (int j = 0; j < size - i - 1; j++) {
            if (arr[j] > arr[j + 1]) {
                swapped = 1;
                temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
        if (!swapped) break;
    }
    return 1;
}

int main(void) {
    FILE *inp;
    FILE *outp;
    int M, N, size;
    int sub_size = 0;
    int sub_idx = 0;
    long long sum = 0;
    double delta, average;
    int *arr;
    int *sub_arr;
    int *idx_arr;

    inp = fopen("input.txt", "r");
    if (inp == NULL) return -1;

    if (fscanf(inp, "%d %d %d", &M, &N, &size) != 3 || N == 0 || size <= 0) {
        fclose(inp);
        return -1;
    }
    if (size == 0) {
        fclose(inp);
        outp = fopen("output.txt", "w");
        if (outp == NULL) return -1;
        fclose(outp);
        return 0;
    }

    arr = (int *)malloc(size * sizeof(int));
    if (arr == NULL) {
        fclose(inp);
        return -1;
    }

    for (int i = 0; i < size; i++) {
        if (fscanf(inp, "%d", &arr[i]) != 1) {
            fclose(inp);
            free(arr);
            return -1;
        }
        sum += arr[i];
    }
    fclose(inp);

    delta = (double)M / N;
    average = (double)sum / size;

    for (int i = 0; i < size; i++) {
        if (fabs(arr[i] - average) <= delta) {
            sub_size++;
        }
    }

    if (sub_size > 0) {
        sub_arr = (int *)malloc(sub_size * sizeof(int));
        if (sub_arr == NULL) {
            free(arr);
            return -1;
        }
        idx_arr = (int *)malloc(sub_size * sizeof(int));
        if (idx_arr == NULL) {
            free(arr);
            free(sub_arr);
            return -1;
        }

        sub_idx = 0;
        for (int i = 0; i < size; i++) {
            if (fabs(arr[i] - average) <= delta) {
                idx_arr[sub_idx] = i;
                sub_arr[sub_idx] = arr[i];
                sub_idx++;
            }
        }

        if (bubble_sort(sub_arr, sub_size) != 1) {
            free(arr);
            free(sub_arr);
            free(idx_arr);
            return -1;
        }

        for (int i = 0; i < sub_size; i++) {
            arr[idx_arr[i]] = sub_arr[i];
        }

        free(sub_arr);
        free(idx_arr);
    }

    outp = fopen("output.txt", "w");
    if (outp == NULL) {
        free(arr);
        return -1;
    }

    for (int i = 0; i < size; i++) {
        fprintf(outp, (i + 1 < size) ? "%d " : "%d", arr[i]);
    }

    fclose(outp);
    free(arr);
    return 0;
}
