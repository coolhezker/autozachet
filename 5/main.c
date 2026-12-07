#include <stdio.h>
#include <stdlib.h>

int num_of_unit(int number) {
    unsigned int u_number = (unsigned int)number;
    int count = 0;
    for (size_t i = 0; i < sizeof(unsigned int) * 8; i++) {
        if ((u_number >> i) & 1) count++;
    }
    return count;
}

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
    int M, size, begin, end, term;
    int count_wtf = 0;
    long long int sum = 0;
    unsigned int u_val;
    double average;
    int *arr;

    inp = fopen("input.txt", "r");
    if (inp == NULL) return -1;

    if (fscanf(inp, "%d %d", &M, &size) != 2 || size < 0) {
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

    for (int i = 0; i < size; i++) {
        if (M >= 0 && llabs((long long)arr[i] * size - sum) <= (long long)M * size)
            count_wtf++;
    }

    for (int i = 0; i < size - 1; i++) {
        int parity_i = (num_of_unit(arr[i]) & 1) == (M & 1);
        int parity_next = (num_of_unit(arr[i + 1]) & 1) == (M & 1);

        if (parity_i && parity_next && (double)arr[i] > (double)arr[i + 1] / 2.0) {
            begin = i;
            while (i < size - 1 && ((num_of_unit(arr[i + 1]) & 1) == (M & 1)) && (double)arr[i] > (double)arr[i + 1] / 2.0) {
                i++;
            }
            end = i;
            if (replace_num(&arr[begin], &arr[end], count_wtf) != 1) {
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
