#include <stdio.h>
#include <math.h>
#include <stdlib.h>
         
#define EPS 1e-6

double func(double x) {
    return 1 - x*log(x) + 0.3*sqrt(x); //ln(x)
}

double find_b(double a) {
    double b = a;
    double step = 0.001;

    while (func(b) > 0) {
        b += step;
    }
    return b;
}

// Разностный метод Ньютона
double Newton_diff(double a, double b) {
    double x0, x1, x2, dx;

    x0 = a;
    x1 = b;

    dx = (func(x1) - func(x0))/(x1 - x0);
    x2 = x1 - func(x1)/dx;

    if (func(a) * func(x2) < 0) {
        x0 = a;
    } else if (func(b) * func(x2) > 0) {
        x0 = b;
    }

    x1 = x2;

    do {
        dx = (func(x1) - func(x0))/(x1 - x0);
        x2 = x1 - func(x1)/dx;

        x0 = x1;
        x1 = x2;

    } while (fabs(x1 - x0) >= EPS);
    
    return x2;
}

int main() {
    double x2;

    double a = 1.0;  // 1 - 1*0 + 0,3
    double b = find_b(a);

    printf("Начальное приближение: a = %f, b = %f, f(b) = %f\n", a, b, func(b));

    x2 = Newton_diff(a, b);

    printf("Корень функции: %f\n", x2);
    printf("Тест: f(%.6f) = %.6f\n", x2, func(x2));

    return 0;
}