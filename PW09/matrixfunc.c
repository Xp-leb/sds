#include "matrixfunc.h"

int sum_all(int *matptr, size_t rows, size_t cols)
{
    size_t i, j;
    int sum = 0;

    if (matptr == 0 || rows == 0 || cols == 0)
        return -1;

    for (i = 0; i < rows; i++) {
        for (j = 0; j < cols; j++) {
            sum = sum + *(matptr + i * cols + j);
        }
    }

    return sum;
}

int sum_in_range(int *matptr, size_t rows, size_t cols, int k, int m)
{
    size_t i, j;
    int sum = 0;
    int value;

    if (matptr == 0 || rows == 0 || cols == 0)
        return -1;
    if (k > m)
        return -1; 

    for (i = 0; i < rows; i++) {
        for (j = 0; j < cols; j++) {
            value = *(matptr + i * cols + j);
            if (value >= k && value <= m) {
                sum = sum + value;
            }
        }
    }

    return sum;
}

int sum_secondary_diag(int *matptr, size_t rows, size_t cols)
{
    size_t i;
    size_t diag_len;
    int sum = 0;

    if (matptr == 0 || rows == 0 || cols == 0)
        return -1;

    diag_len = rows;
    if (cols < diag_len)
        diag_len = cols;

    for (i = 0; i < diag_len; i++) {
        sum = sum + *(matptr + i * cols + (cols - 1 - i));
    }

    return sum;
}