#include <stdio.h>
#include <stdlib.h>
#include <math.h>

int main(void) {
    FILE* inp;
    FILE* outp;
    int M, N, size;
    int prev, cur;
    long long int sum = 0;
    double delta, average;
    int *arr;

    inp = fopen("input.txt", "r");
    if (inp == NULL) return -1;

    if (fscanf(inp, "%d %d %d", &M, &N, &size) != 3 || N == 0 || size < 0) {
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
    average = (double)sum / size;
    delta = average * ((double)M / N);

    prev = arr[0];
    for (int i = 1; i < size - 1; i++) {
        cur = arr[i];
        if (fabs((double)arr[i] - delta) < 1e-9) {
            arr[i] = (int)(floor(((double)prev + (double)arr[i + 1]) / 2.0)); // или без floor, непонятно
        }
        prev = cur;
    }

    outp = fopen("output.txt", "w");
    if (outp == NULL) {
        free(arr);
        return -1;
    }
    for (int i = 0; i < size; i++) {
        fprintf(outp, i + 1 < size ? "%d " : "%d", arr[i]);
    }
    fclose(outp);
    free(arr);

    return 0;
}