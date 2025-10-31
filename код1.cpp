#include <conio.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <windows.h> 

int main(void) {
    SetConsoleOutputCP(1251);
    SetConsoleCP(1251);

    int n, m = 0;

    printf("введите количество вершин\n");
    scanf_s("%d", &n);

    // Проверка на случай 0 вершин
    if (n <= 0) {
        printf("Количество вершин должно быть положительным числом!\n");
        _getch();
        return 1;
    }

    // Создаем матрицу смежности для генерации графа
    int** G = (int**)malloc(n * sizeof(int*));
    for (int i = 0; i < n; i++) {
        G[i] = (int*)malloc(n * sizeof(int));
    }

    srand(time(NULL));
    for (int i = 0; i < n; i++) {
        for (int j = i; j < n; j++) {
            G[i][j] = G[j][i] = rand() % 2;
            if (G[i][j] == 1) {
                m++; // подсчитываем количество ребер
            }
        }
    }

    printf("Матрица смежности G (%dx%d):\n", n, n);
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            printf("%4d ", G[i][j]);
        }
        printf("\n");
    }

    printf("Количество ребер: %d\n", m);

    // Создаем матрицу инцидентности
    int** I = (int**)malloc(n * sizeof(int*));
    for (int i = 0; i < n; i++) {
        I[i] = (int*)malloc(m * sizeof(int));
        for (int j = 0; j < m; j++) {
            I[i][j] = 0;
        }
    }

    // Заполняем матрицу инцидентности
    int edge_index = 0;
    for (int i = 0; i < n; i++) {
        for (int j = i; j < n; j++) {
            if (G[i][j] == 1) {
                if (i == j) { // петля
                    I[i][edge_index] = 2;
                }
                else { // обычное ребро
                    I[i][edge_index] = 1;
                    I[j][edge_index] = 1;
                }
                edge_index++;
            }
        }
    }

    printf("\nМатрица инцидентности I (%dx%d):\n", n, m);
    printf("   ");
    for (int j = 0; j < m; j++) {
        printf("e%-2d ", j + 1);
    }
    printf("\n");

    for (int i = 0; i < n; i++) {
        printf("v%-2d", i + 1);
        for (int j = 0; j < m; j++) {
            printf("%4d ", I[i][j]);
        }
        printf("\n");
    }

    // Анализ вершин
    int* deg = (int*)malloc(n * sizeof(int));
    int* loop = (int*)malloc(n * sizeof(int));

    for (int i = 0; i < n; i++) {
        deg[i] = 0;
        loop[i] = 0;
    }

    // Вычисляем степени вершин и петли из матрицы инцидентности
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            if (I[i][j] == 1) {
                deg[i]++;
            }
            else if (I[i][j] == 2) {
                deg[i] += 2;
                loop[i] = 1;
            }
        }
    }

    int k1 = 0;
    int k2 = 0;
    int k3 = 0;

    for (int i = 0; i < n; i++) {
        // Частный случай: для одной вершины
        if (n == 1) {
            if (deg[i] == 0) {
                printf("Вершина %d изолированная\n", i);
                k1++;
            }
            else {
                printf("Вершина %d доминирующая\n", i);
                k3++;
            }
        }
            

        else {
            // Обычная логика для n > 1
            if ((deg[i] == 0 && loop[i] == 0) || (deg[i] == 2 && loop[i] == 1)) {
                printf("Вершина %d изолированная\n", i);
                k1++;
            }
            if (deg[i] == 1) {
                printf("Вершина %d концевая\n", i);
                k2++;
            }
            if ((deg[i] - 2 * loop[i]) == n - 1) {
                printf("Вершина %d доминирующая\n", i);
                k3++;
            }
        }
    }

    printf("     Изолированных вершин: %d\n", k1);
    printf("     Концевых вершин: %d\n", k2);
    printf("     Доминирующих вершин: %d\n", k3);

    // Освобождаем память
    for (int i = 0; i < n; i++) {
        free(G[i]);
        free(I[i]);
    }
    free(G);
    free(I);
    free(deg);
    free(loop);

    _getch();
    return 0;
}