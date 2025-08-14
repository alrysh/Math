#include <iostream>
#include <cmath>

using namespace std;

const int MAX = 100;

double A[MAX][MAX];
double b[MAX];
double x[MAX];

int main() {
    double matrix[][];

    if (matrix_is_determinant(&matrix)) {
        gaus(A);

    }
    return 0;
}