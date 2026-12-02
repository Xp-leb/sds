#include <stdio.h>
#include "matrixfunc.h"

#define MAX_ROWS 20
#define MAX_COLS 20

void print_menu(void)
{
    printf("\n--- МЕНЮ ---\n");
    printf("a  Задать размер матрицы (строки, столбцы)\n");
    printf("b  Заполнить матрицу\n");
    printf("c  Представление матрицы (значения, адреса)\n");
    printf("d  Сумма всех элементов матрицы\n");
    printf("e  Сумма элементов в диапазоне k..m\n");
    printf("f  Сумма элементов побочной диагонали\n");
    printf("g  Выход\n");
    printf("Выберите пункт: ");
}

int main(void)
{
    int mat[MAX_ROWS][MAX_COLS];
    int *p; 
    
    size_t rows = 0;
    size_t cols = 0;
    int size_set = 0;
    int filled = 0;
    int running = 1;
    char line[128];
    size_t i, j;

    while (running == 1) {
        print_menu();

        if (fgets(line, sizeof(line), stdin) == 0) {
            printf("\nEOF. Завершение работы.\n");
            running = 0;
            continue;
        }
        if (line[0] == '\n')
            continue;

        switch (line[0]) {
        case 'a': {
            int r, c;

            printf("Введите количество строк (1..%d): ", MAX_ROWS);
            if (fgets(line, sizeof(line), stdin) == 0) {
                printf("\nEOF. Завершение работы.\n");
                running = 0;
                break;
            }
            if (sscanf(line, "%d", &r) != 1 || r <= 0 || r > MAX_ROWS) {
                printf("Ошибка: строк должно быть от 1 до %d.\n", MAX_ROWS);
                break;
            }

            printf("Введите количество столбцов (1..%d): ", MAX_COLS);
            if (fgets(line, sizeof(line), stdin) == 0) {
                printf("\nEOF. Завершение работы.\n");
                running = 0;
                break;
            }
            if (sscanf(line, "%d", &c) != 1 || c <= 0 || c > MAX_COLS) {
                printf("Ошибка: столбцов должно быть от 1 до %d.\n", MAX_COLS);
                break;
            }

            rows = (size_t)r;
            cols = (size_t)c;
            size_set = 1;
            filled = 0;
            printf("Размер матрицы: %zu x %zu\n", rows, cols);
            break;
        }
        case 'b': {
            if (size_set == 0) {
                printf("Сначала задайте размер (пункт a).\n");
                break;
            }

            printf("Введите %zu x %zu = %zu целых чисел:\n", rows, cols, rows * cols);

            p = &mat[0][0]; 

            for (i = 0; i < rows; i++) {
                j = 0;
                while (j < cols) {
                    int v;
                    printf("Элемент [%zu][%zu]: ", i, j);
                    if (fgets(line, sizeof(line), stdin) == 0) {
                        printf("\nEOF. Завершение работы.\n");
                        running = 0;
                        break;
                    }
                    if (sscanf(line, "%d", &v) != 1) {
                        printf("Ошибка: это не число. Повторите.\n");
                        continue;
                    }

                    *(p + i * MAX_COLS + j) = v;
                    j++;
                }
                if (running == 0)
                    break;
            }

            if (running == 0)
                break;

            filled = 1;
            printf("Матрица заполнена.\n");
            break;
        }
        case 'c': {
            if (filled == 0) {
                printf("Матрица ещё не заполнена (пункт b).\n");
                break;
            }

            p = &mat[0][0];

            printf("%-10s", "");
            for (j = 0; j < cols; j++)
                printf("j=%-9zu", j);
            printf("\n");

            for (i = 0; i < rows; i++) {
                printf("i=%-8zu", i);
                for (j = 0; j < cols; j++) {
                    printf("%-10d", *(p + i * MAX_COLS + j));
                }
                printf("\n");
            }

            printf("\nАдреса элементов:\n");
            for (i = 0; i < rows; i++) {
                for (j = 0; j < cols; j++) {
                    printf("[%zu][%zu] = %p\n", i, j, (void *)(p + i * MAX_COLS + j));
                }
            }
            break;
        }
        case 'd': {
            int s;
            if (filled == 0) {
                printf("Матрица ещё не заполнена (пункт b).\n");
                break;
            }
            s = sum_all(&mat[0][0], rows, cols);
            printf("Сумма всех элементов: %d\n", s);
            break;
        }
        case 'e': {
            int k, m, s;
            if (filled == 0) {
                printf("Матрица ещё не заполнена (пункт b).\n");
                break;
            }

            printf("Введите k: ");
            if (fgets(line, sizeof(line), stdin) == 0) {
                printf("\nEOF. Завершение работы.\n");
                running = 0;
                break;
            }
            if (sscanf(line, "%d", &k) != 1) {
                printf("Ошибка: k должно быть числом.\n");
                break;
            }

            printf("Введите m: ");
            if (fgets(line, sizeof(line), stdin) == 0) {
                printf("\nEOF. Завершение работы.\n");
                running = 0;
                break;
            }
            if (sscanf(line, "%d", &m) != 1) {
                printf("Ошибка: m должно быть числом.\n");
                break;
            }

            if (k > m) {
                printf("Ошибка: k должно быть не больше m.\n");
                break;
            }

            s = sum_in_range(&mat[0][0], rows, cols, k, m);
            printf("Сумма элементов в диапазоне [%d, %d]: %d\n", k, m, s);
            break;
        }
        case 'f': {
            int s;
            if (filled == 0) {
                printf("Матрица ещё не заполнена (пункт b).\n");
                break;
            }
            s = sum_secondary_diag(&mat[0][0], rows, cols);
            printf("Сумма элементов побочной диагонали: %d\n", s);
            break;
        }
        case 'g':
            printf("Выход.\n");
            running = 0;
            break;
        default:
            printf("Неизвестный пункт меню.\n");
            break;
        }
    }

    return 0;
}