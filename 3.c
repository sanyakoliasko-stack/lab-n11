#include <stdio.h>
#include <stdlib.h>
#include <time.h>

double* analyze_matrix(int** matrix, int n) {
    // Виділяємо пам'ять для результату (4 числа)
    double* result = (double*)malloc(4 * sizeof(double));
    if (result == NULL) return NULL;

    // Ініціалізація нулями
    for (int i = 0; i < 4; i++) result[i] = 0;

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            // Верхня трикутна матриця (i < j)
            if (i < j && matrix[i][j] < 0) {
                result[0] += matrix[i][j]; // Сума
                result[1]++;               // Кількість
            }
            // Нижня трикутна матриця (i > j)
            else if (i > j && matrix[i][j] < 0) {
                result[2] += matrix[i][j]; // Сума
                result[3]++;               // Кількість
            }
        }
    }
    return result;
}

int main() {
    int n, i, j;
    srand(time(NULL));

    printf("=== Аналіз трикутних частин динамічної матриці ===\n");
    printf("Введіть розмір квадратної матриці (n x n): ");
    if (scanf("%d", &n) != 1 || n <= 0) {
        printf("Помилка вводу!\n");
        return 1;
    }

    // --- 1. Виділення пам'яті для матриці ---
    int** A = (int**)malloc(n * sizeof(int*));
    for (i = 0; i < n; i++) {
        A[i] = (int*)malloc(n * sizeof(int));
    }

    // --- 2. Заповнення та виведення матриці ---
    printf("\nПочаткова матриця:\n");
    for (i = 0; i < n; i++) {
        for (j = 0; j < n; j++) {
            A[i][j] = rand() % 101 - 50; // Діапазон [-50; 50]
            printf("%4d ", A[i][j]);
        }
        printf("\n");
    }

    // --- 3. Виклик функції аналізу ---
    double* stats = analyze_matrix(A, n);

    if (stats != NULL) {
        printf("\n--- РЕЗУЛЬТАТИ АНАЛІЗУ ---\n");
        printf("ВЕРХНЯ ТРИКУТНА (над діагоналлю):\n");
        printf("  - Сума від'ємних: %.0f\n", stats[0]);
        printf("  - Кількість:      %.0f\n", stats[1]);
        
        printf("НИЖНЯ ТРИКУТНА (під діагоналлю):\n");
        printf("  - Сума від'ємних: %.0f\n", stats[2]);
        printf("  - Кількість:      %.0f\n", stats[3]);

        // Звільняємо масив результатів
        free(stats);
    }

    // --- 4. Звільнення пам'яті матриці ---
    for (i = 0; i < n; i++) {
        free(A[i]);
    }
    free(A);

    printf("\nПрограму завершено. Натисніть Enter...");
    while (getchar() != '\n'); getchar();

    return 0;
}