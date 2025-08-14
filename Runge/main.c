#include <stdio.h>
#include <math.h>
#include <stdlib.h>

const double a = 0.4;
const double b = 1.5;

double f(double x) {
    return pow(x, 4) / (0.5 * pow(x,2) + x + 6); 
}

// double f(double x) { 
//     return exp(-x*x);
// }

int main() {
    int n0, deg;
    printf("Введите n: ");
    scanf("%d", &n0);

    double eps;
    printf("Введите степень x для 1-e(x): ");
    scanf("%d", &deg);
    eps = 1/pow(10, deg);
        
    double x;
    int n = n0, k;
    double delta = 1;
    double I[2];

    for (k = 0; delta > eps; n *= 2, k ^= 1) {
        double h = (b - a) / n;
        double s = 0.0;
        I[k] = 0;

        s += (f(a) + f(b));
        for (int i = 1; i < n; i++) {
            x = a + i *h;
            s += 2*f(x);
        }
        
        I[k] = s * h/2;

        if (n > n0) 
            delta = fabs(I[k] - I[k ^ 1]) / 3.0;
        #if 0
        printf("n=%d i=%d sq=%.12f delta=%.12f\n", n, k, I[k], delta);
        #endif
    }
    printf("Результат: %.12f; Рунге: EPS %e, n = %d\n", I[k], eps,
        n / 2);

    return 0;
}