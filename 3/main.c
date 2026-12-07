#include <stdio.h>
#include <stdlib.h>

int is_in_segment(int number, int inf, int sup) {
    return number <= sup && number >= inf;
}

int num_of_inversions(int *begin, int *end, int M, int N) {
    int coef;
    int count = 0;
    if (begin == NULL || end == NULL || begin > end || N == 0) return -1;
    if (begin == end) return 0;
    coef = M / N;
    for (int ptr = 1; begin + ptr < end; ptr++) {
        if (is_in_segment(*(begin + ptr), M, N) && ((*(begin + ptr)) < (long long int)coef * (*begin))) count++;
    }
    return count;
}

int main(void) {
    FILE* inp;
    FILE* outp;
    int M, N, size;
    int sub_size = 0;
    int sub_reck = 0;
    int *arr;
    int *sub_arr;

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
        if (is_in_segment(arr[i], M, N)) {
            sub_size++;
        }
    }
    fclose(inp);
    if (sub_size > 0) {
        sub_arr = (int *)malloc(sub_size * sizeof(int));
        if (sub_arr == NULL) {
            free(arr);
            return -1;
        }
        for (int i = 0; i < size; i++) {
            if (is_in_segment(arr[i], M , N) && sub_reck < sub_size) {
                sub_arr[sub_reck] = arr[i];
                sub_reck++;
            }
        }
        sub_reck = 0;
        for (int i = 0; i < sub_size; i++) {
            sub_arr[i] = num_of_inversions(&sub_arr[i], &sub_arr[sub_size], M, N);
            if (sub_arr[i] == -1) {
                free(arr);
                free(sub_arr);
                return -1;
            }
        }
        for (int i = 0; i < size; i++) {
            if (is_in_segment(arr[i], M, N) && sub_reck < sub_size) {
                arr[i] = sub_arr[sub_reck];
                sub_reck++;
            }
        }
        free(sub_arr);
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
