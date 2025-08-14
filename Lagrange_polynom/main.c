#include <stdio.h>
#include <math.h>
#include <stdlib.h>
         
#define EPS 1e-6

double Lagrange_polynom(double x, double* x_arr, double* y_arr, int num) {
    double Lx = 0.0;

    for (int i = 0; i < num; i++) {
        double P = 1.0;

        //for each point
        for (int j = 0; j < num; j++) {
            if (i != j) {
                P *= (x - x_arr[j]) / (x_arr[i] - x_arr[j]);
            }
        }

        Lx += y_arr[i] * P;
    }

    return Lx;
}

int main() {
    FILE* file = fopen("in.txt", "r");
    
    int h = 2;
    int n = 0;

    double temp;
    while (fscanf(file, "%lf", &temp) == 1) {
        n++;
    }
    rewind(file);

    n = n / 2;

    double* x_arr = malloc(n * sizeof(double));
    double* y_arr = malloc(n * sizeof(double));

    for (int i = 0; i < n; i++) {
        fscanf(file, "%lf", &x_arr[i]);
    }
    for (int i = 0; i < n; i++) {
        fscanf(file, "%lf", &y_arr[i]);
    }
    fclose(file);

    // printf("%d\n", n);
    // for (int i = 0; i < n; i++) {
    //     printf("%f ", x_arr[i]);
    // }

    double x = 1;
    printf("Введите число: ");
    scanf("%lf", &x);

    double result = Lagrange_polynom(x, x_arr, y_arr, n);

    printf("P(%f) = %f\n", x, result); 
    return 0;
}