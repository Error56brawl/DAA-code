#include <iostream>
using namespace std;

#define MAX 100

// Matrix addition
void add(int A[MAX][MAX], int B[MAX][MAX],
         int C[MAX][MAX], int n) {

    for(int i = 0; i < n; i++) {
        for(int j = 0; j < n; j++) {
            C[i][j] = A[i][j] + B[i][j];
        }
    }
}

// Matrix subtraction
void subtract(int A[MAX][MAX], int B[MAX][MAX],
              int C[MAX][MAX], int n) {

    for(int i = 0; i < n; i++) {
        for(int j = 0; j < n; j++) {
            C[i][j] = A[i][j] - B[i][j];
        }
    }
}

// Strassen's Matrix Multiplication
void strassen(int A[MAX][MAX], int B[MAX][MAX],
              int C[MAX][MAX], int n) {

    // Base case
    if(n == 1) {
        C[0][0] = A[0][0] * B[0][0];
        return;
    }

    int k = n / 2;

    // Submatrices of A
    int A11[MAX][MAX], A12[MAX][MAX];
    int A21[MAX][MAX], A22[MAX][MAX];

    // Submatrices of B
    int B11[MAX][MAX], B12[MAX][MAX];
    int B21[MAX][MAX], B22[MAX][MAX];

    // Temporary matrices
    int temp1[MAX][MAX];
    int temp2[MAX][MAX];

    // Seven products
    int M1[MAX][MAX], M2[MAX][MAX];
    int M3[MAX][MAX], M4[MAX][MAX];
    int M5[MAX][MAX], M6[MAX][MAX];
    int M7[MAX][MAX];

    // Result submatrices
    int C11[MAX][MAX], C12[MAX][MAX];
    int C21[MAX][MAX], C22[MAX][MAX];

    // Divide A and B into 4 parts
    for(int i = 0; i < k; i++) {
        for(int j = 0; j < k; j++) {

            A11[i][j] = A[i][j];
            A12[i][j] = A[i][j + k];

            A21[i][j] = A[i + k][j];
            A22[i][j] = A[i + k][j + k];

            B11[i][j] = B[i][j];
            B12[i][j] = B[i][j + k];

            B21[i][j] = B[i + k][j];
            B22[i][j] = B[i + k][j + k];
        }
    }


    add(A11, A22, temp1, k);
    add(B11, B22, temp2, k);

    strassen(temp1, temp2, M1, k);

    add(A21, A22, temp1, k);

    strassen(temp1, B11, M2, k);


    subtract(B12, B22, temp1, k);

    strassen(A11, temp1, M3, k);


    subtract(B21, B11, temp1, k);

    strassen(A22, temp1, M4, k);


    add(A11, A12, temp1, k);

    strassen(temp1, B22, M5, k);



    subtract(A21, A11, temp1, k);
    add(B11, B12, temp2, k);

    strassen(temp1, temp2, M6, k);


    subtract(A12, A22, temp1, k);
    add(B21, B22, temp2, k);

    strassen(temp1, temp2, M7, k);


    add(M1, M4, temp1, k);
    subtract(temp1, M5, temp2, k);
    add(temp2, M7, C11, k);


   

    add(M3, M5, C12, k);


  

    add(M2, M4, C21, k);



    subtract(M1, M2, temp1, k);
    add(temp1, M3, temp2, k);
    add(temp2, M6, C22, k);




    for(int i = 0; i < k; i++) {
        for(int j = 0; j < k; j++) {

            C[i][j] = C11[i][j];

            C[i][j + k] = C12[i][j];

            C[i + k][j] = C21[i][j];

            C[i + k][j + k] = C22[i][j];
        }
    }
}


int main() {

    int A[MAX][MAX];
    int B[MAX][MAX];
    int C[MAX][MAX] = {0};

    int n;

    cout << "Enter size of matrix: ";
    cin >> n;

    cout << "Enter matrix A:\n";

    for(int i = 0; i < n; i++) {
        for(int j = 0; j < n; j++) {
            cin >> A[i][j];
        }
    }

    cout << "Enter matrix B:\n";

    for(int i = 0; i < n; i++) {
        for(int j = 0; j < n; j++) {
            cin >> B[i][j];
        }
    }

    strassen(A, B, C, n);

    cout << "\nResult:\n";

    for(int i = 0; i < n; i++) {
        for(int j = 0; j < n; j++) {
            cout << C[i][j] << " ";
        }
        cout << endl;
    }

    return 0;
}