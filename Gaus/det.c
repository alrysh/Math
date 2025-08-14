#include <stdio.h>
#include <stdlib.h>
#include <math.h> 

const int MAX_N = 100;


int max_row(double** matrix, int n) {
    int max_row;
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            if (matrix[i][j+1] > matrix[i][j])
            max_row = i;
        }
    }

    return max_row;
}

int max_row_in_col(double** matrix, int n, int column) {
    int max_row = 0;
    for (int i = 1; i < n; i++) {
        if (matrix[i][column] > matrix[max_row][column]) {
            max_row = i;
        }
    }
    return max_row;
}

double det(double** m, int n) {
    if (n == 1) {
        return m[0][0];
    }

    if (n == 2) {
        return m[0][0] * m[1][1] - m[0][1] * m[1][0];
    }

    double determinant = 0.0;

    for (int k = 0; k < n; k++) {
        
        // (n-1)x(n-1) мини матрица
        double** small_m = malloc((n - 1) * sizeof(double*));

        for (int i = 0; i < n - 1; i++) {
            small_m[i] = malloc((n - 1) * sizeof(double));
        }

        for (int i = 1; i < n; i++) { // с 1
            int colIndex = 0;
            for (int j = 0; j < n; j++) {
                if (j == k) continue;
                small_m[i - 1][colIndex] = m[i][j];
                colIndex++;
            }
        }

        double cofactor = m[0][k] * det(small_m, n - 1) * ((k % 2 == 0) ? 1 : -1);
        determinant += cofactor;

        for (int i = 0; i < n - 1; i++) {
            free(small_m[i]);
        }
        free(small_m);
    }

    return determinant;
}

void gauss(double **m, int n) {
    for (int i = 0; i < n; i++) {
        int max_row = i;
        for (int k = i + 1; k < n; k++) {
            if (fabs(m[k][i]) > fabs(m[max_row][i])) {
                max_row = k;
            }
        }
        
        // Перестановка строк
        if (max_row != i) {
            double *temp = m[i];
            m[i] = m[max_row];
            m[max_row] = temp;
        }

        if (fabs(m[i][i]) < 1e-10) {
            fprintf(stderr, "Error: matrix is degenerate (zero pivot on row %d)\n", i);
            exit(1);
        }

        double pivot = m[i][i];
        for (int j = i; j <= n; j++) {  // Обрабатываем и правую часть
            m[i][j] /= pivot;
        }

        for (int k = i + 1; k < n; k++) {
            double factor = m[k][i];
            for (int j = i; j <= n; j++) {
                m[k][j] -= m[i][j] * factor;
            }
        }
    }

    double x[MAX_N];
    for (int i = n - 1; i >= 0; i--) {
        x[i] = m[i][n];  // Берём элемент из последнего столбца
        for (int j = i + 1; j < n; j++) {
            x[i] -= m[i][j] * x[j];
        }
        x[i] /= m[i][i];
    }

    printf("Решение:\n");
    for (int i = 0; i < n; i++) {
        printf("x[%d] = %f\n", i, x[i]);
    }
}


int main() {
    FILE* file = fopen("matrix.txt", "r");
    if (file == NULL) {
        perror("Error opening file");
        return 1;
    }

    int n = 0;
    char buffer[512];
    while (fgets(buffer, sizeof(buffer), file)) {
        n++;
    }
    rewind(file);

    int m = n + 1;

    double** matrix = malloc(m * sizeof(double*));
    for (int i = 0; i < m; i++) {
        matrix[i] = malloc(m * sizeof(double));
    }

    for (int i = 0; i < n; i++)
        for (int j = 0; j < m; j++)
            fscanf(file, "%lf", &matrix[i][j]);

    fclose(file);

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            printf("%f ", matrix[i][j]);
        }
        printf("\n");
    }

    double** det_matrix = malloc(n * sizeof(double*));
    for (int i = 0; i < n; i++) {
        det_matrix[i] = malloc(n * sizeof(double));
    }

    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            det_matrix[i][j] = matrix[i][j];

    // for (int i = 0; i < n; i++) {
    //     for (int j = 0; j < n; j++) {
    //         printf("%f ", det_matrix[i][j]);
    //     }
    //     printf("\n");
    // }

    // if (det(matrix, n) == 0) {
    //     printf("Error: degenerative matrix\n");
    // } 
    
    // printf("Determinant: %f\n", det(det_matrix, n));

    if (det(det_matrix, n) != 0) {
        printf("Determinant: %f\n", det(det_matrix, n));
        gauss(matrix, n);
    } else
        printf("Determinant = 0, Matrix is determinate");

        
    for (int i = 0; i < n; i++) {
        free(det_matrix[i]);
    }
    free(det_matrix);

    for (int i = 0; i < n; i++) {
        free(matrix[i]);
    }
    free(matrix);

    return 0;
}