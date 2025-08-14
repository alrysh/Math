#include <iostream>
#include <cmath>

using namespace std;

const int MAX_N = 100; // Максимальный размер матрицы

double A[MAX_N][MAX_N];
double b[MAX_N];
double x[MAX_N];

void gaussianElimination(int n) {
    for (int i = 0; i < n; i++) {
        int maxRow = i;
        for (int k = i + 1; k < n; k++) {
            if (abs(A[k][i]) > abs(A[maxRow][i])) {
                maxRow = k;
            }
        }
        
        if (abs(A[maxRow][i]) < 1e-9) {
            cout << "Матрица вырожденная, система не имеет единственного решения." << endl;
            return;
        }
        
        for (int j = 0; j < n; j++) {
            swap(A[i][j], A[maxRow][j]);
        }
        swap(b[i], b[maxRow]);
        
        for (int k = i + 1; k < n; k++) {
            double factor = A[k][i] / A[i][i];
            for (int j = i; j < n; j++) {
                A[k][j] -= factor * A[i][j];
            }
            b[k] -= factor * b[i];
        }
    }
    
    for (int i = n - 1; i >= 0; i--) {
        x[i] = b[i];
        for (int j = i + 1; j < n; j++) {
            x[i] -= A[i][j] * x[j];
        }
        x[i] /= A[i][i];
    }
    
    cout << "Решение системы:" << endl;
    for (int i = 0; i < n; i++) {
        cout << x[i] << " ";
    }
    cout << endl;
}

int main() {
    int n;
    cout << "Введите размерность системы: ";
    cin >> n;
    
    cout << "Введите коэффициенты матрицы A:" << endl;
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            cin >> A[i][j];
        }
    }
    
    cout << "Введите вектор правой части b:" << endl;
    for (int i = 0; i < n; i++) {
        cin >> b[i];
    }
    
    gaussianElimination(n);
    
    return 0;
}
