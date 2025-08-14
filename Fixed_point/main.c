#include <stdio.h>
#include <math.h>
#include <stdlib.h>

#define N 3              
#define EPSILON 1e-6     // точность

// double B[N][N] = {
//     {0, 0.5, 0.5},
//     {0.3, 0, 0.4},
//     {0.2, 0.3, 0}
// };
//double c[N] = {1.0, 2.0, 3.0};

double A[N][N] = {
    {5.0, -1.0, 3.0},
    {1.0, -4.0, 2.0},
    {2.0, -1.0, 5.0}
};

double b[N] = {5.0, 20.0, 10.0};
double B[N][N];
double c[N];

void transform_system() {
    for (int i = 0; i < N; i++) {
        c[i] = b[i] / A[i][i];
        for (int j = 0; j < N; j++) {
            if (i == j)
                B[i][j] = 0;
            else
                B[i][j] = -A[i][j] / A[i][i];
        }
    }
}

void validity() {
    int errors = 0;

    for (int i = 0; i < N; i++) {
        double row_sum = 0.0;

        for (int j = 0; j < N; j++) {
            if (j != i) {
                row_sum += fabs(A[i][j]);
            }
        }

        if (fabs(A[i][i]) <= row_sum) {
            errors++;
        }
    }

    if (errors)
        printf("Метод простых итераций не применим\n");
    else
        printf("Метод простых итераций применим\n");
}

int simple_iter(double x[], double x_new[]) {
    int iterations = 0;
    double delta;

    do {
        delta = 0.0;

        for (int i = 0; i < N; i++) {
            x_new[i] = c[i];
            for (int j = 0; j < N; j++) {
                x_new[i] += B[i][j] * x[j];
            }

            double denom = fabs(x_new[i]);
            if (denom < 1e-12) denom = 1e-12;

            double local_delta = fabs(x_new[i] - x[i]) / denom;
            if (local_delta > delta)
                delta = local_delta;
        }

        for (int i = 0; i < N; i++) {
            x[i] = x_new[i];
        }

        iterations++;
    } while (delta > EPSILON);

    return iterations;
}

void print_vector(double *x) {
    for (int i = 0; i < N; i++) {
        printf("x(%d) = %.6f\n", i, x[i]);
    }
    printf("\n");
}

int main() {
    transform_system();
    validity();

    double x[N] = {0};
    double x_new[N];

    int count_iter = simple_iter(x, x_new);

    printf("Всего %d итераций:\n", count_iter);
    print_vector(x);

    return 0;
}
