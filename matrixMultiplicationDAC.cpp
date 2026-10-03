#include <iostream>
using namespace std;

void add(int A[100][100], int B[100][100],
         int C[100][100], int n) {

    for(int i = 0; i < n; i++) {
        for(int j = 0; j < n; j++) {
            C[i][j] = A[i][j] + B[i][j];
        }
    }
}

void DAC(int A[100][100], int B[100][100],
         int C[100][100], int n) {

    // Base case
    if(n == 1) {
        C[0][0] = A[0][0] * B[0][0];
        return;
    }

    int k = n / 2;

    // Submatrices
    int A11[100][100], A12[100][100];
    int A21[100][100], A22[100][100];

    int B11[100][100], B12[100][100];
    int B21[100][100], B22[100][100];

    // Products
    int P1[100][100], P2[100][100];
    int P3[100][100], P4[100][100];
    int P5[100][100], P6[100][100];
    int P7[100][100], P8[100][100];

    // Result submatrices
    int C11[100][100], C12[100][100];
    int C21[100][100], C22[100][100];

    // Divide matrices into 4 submatrices
    for(int i = 0; i < k; i++) {
        for(int j = 0; j < k; j++) {

            A11[i][j] = A[i][j];
            A12[i][j] = A[i][j+k];
            A21[i][j] = A[i+k][j];
            A22[i][j] = A[i+k][j+k];

            B11[i][j] = B[i][j];
            B12[i][j] = B[i][j+k];
            B21[i][j] = B[i+k][j];
            B22[i][j] = B[i+k][j+k];
        }
    }

    // 8 recursive multiplications

    DAC(A11, B11, P1, k);
    DAC(A12, B21, P2, k);

    DAC(A11, B12, P3, k);
    DAC(A12, B22, P4, k);

    DAC(A21, B11, P5, k);
    DAC(A22, B21, P6, k);

    DAC(A21, B12, P7, k);
    DAC(A22, B22, P8, k);

    // Combine the products
    add(P1, P2, C11, k);
    add(P3, P4, C12, k);
    add(P5, P6, C21, k);
    add(P7, P8, C22, k);

    // Combine four result blocks into C
    for(int i = 0; i < k; i++) {
        for(int j = 0; j < k; j++) {

            C[i][j] = C11[i][j];
            C[i][j+k] = C12[i][j];

            C[i+k][j] = C21[i][j];
            C[i+k][j+k] = C22[i][j];
        }
    }
}

int main() {

    int A[100][100];
    int B[100][100];
    int C[100][100] = {0};

    int n;

    cout << "Enter size of matrix: " << endl;
    cin >> n;

    cout << "Enter matrix A: " << endl;

    for(int i = 0; i < n; i++) {
        for(int j = 0; j < n; j++) {
            cin >> A[i][j];
        }
    }

    cout << "Enter matrix B: " << endl;

    for(int i = 0; i < n; i++) {
        for(int j = 0; j < n; j++) {
            cin >> B[i][j];
        }
    }

    DAC(A, B, C, n);

    cout << "Result: " << endl;

    for(int i = 0; i < n; i++) {
        for(int j = 0; j < n; j++) {
            cout << C[i][j] << " ";
        }
        cout << endl;
    }

    return 0;
}