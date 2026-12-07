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

int main(void) {
    FILE* inp;
    FILE* outp;
    int M, size;
    int *arr;
    unsigned int u_val;

    inp = fopen("input.txt", "r");
    if (inp == NULL) return -1;

    if (fscanf(inp, "%d %d", &M, &size) != 2 || size < 0 || M < 0 || M > 30) {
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
        u_val = (unsigned int)arr[i];
        if (((u_val >> M) & 1) == ((u_val >> (M + 1)) & 1)) {
            arr[i] = num_of_unit(arr[i]);
        }
    }
    fclose(inp);

    outp = fopen("output.txt", "w");
    if (outp == NULL) {
        free(arr);
        return -1;
    }
    for(int i = 0; i < size; i++) {
        fprintf(outp, (i + 1 < size) ? "%d " : "%d", arr[i]);
    }
    
    free(arr);
    fclose(outp);
    return 0;
}
