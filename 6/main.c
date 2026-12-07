#include <stdio.h>
#include <stdlib.h>
#include <math.h>

int replace_num(int *begin, int *end, int number) {
    if (begin == NULL || end == NULL || begin > end) return -1;
    if (begin == end) return 1;

    for (size_t ptr = 0; begin + ptr <= end; ptr++) {
        *(begin + ptr) = number;
    }
    return 1;
}

int main(void) {
    FILE* inp;
    FILE* outp;
    int M, size, begin, end;
    long long int sum = 0;
    int average;
    int *arr;

    inp = fopen("input.txt", "r");
    if (inp == NULL) return -1;

    if (fscanf(inp, "%d %d", &M, &size) != 2 || size < 0 || M <= 0 || M > 31) {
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
        if (fscanf(inp, "%d", &arr[i]) != 1 || arr[i] < 0) {
            fclose(inp);
            free(arr);
            return -1;
        }
    }
    fclose(inp);

    for (int i = 0; i < size - 1; i++) {
        int parity_i = (((unsigned int)arr[i] >> M) & 1) == 0;
        int parity_next = (((unsigned int)arr[i + 1] >> M) & 1) == 0;

        if (parity_i && parity_next && (long long int)arr[i] * 2 == arr[i + 1]) {
            begin = i;
            while (i < size - 1 && (long long int)arr[i] * 2 == arr[i + 1] && (((unsigned int)arr[i + 1] >> M) & 1) == 0) {
                i++;
            }
            end = i;
            sum = 0;
            for (int j = begin; j <= end; j++) {
                sum += arr[j];
            }
            average = floor((double)sum / (end - begin + 1));
            if (replace_num(&arr[begin], &arr[end], average) != 1) {
                free(arr);
                return -1;
            }
        }
    }

    outp = fopen("output.txt", "w");
    if (outp == NULL) {
        free(arr);
        return -1;
    }
    for (int i = 0; i < size; i++) {
        fprintf(outp, (i + 1 < size) ? "%d " : "%d", arr[i]);
    }

    free(arr);
    fclose(outp);
    return 0;
}
