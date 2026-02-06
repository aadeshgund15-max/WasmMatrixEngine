#include <emscripten/emscripten.h>
#include <stdlib.h>

// 1. Addition: Performs R = A + B
EMSCRIPTEN_KEEPALIVE
void addMatrices(int r, int c, int* A, int* B, int* R) {
    for (int i = 0; i < r * c; i++) {
        R[i] = A[i] + B[i];
    }
}

// 2. Subtraction: Performs R = A - B
EMSCRIPTEN_KEEPALIVE
void subMatrices(int r, int c, int* A, int* B, int* R) {
    for (int i = 0; i < r * c; i++) {
        R[i] = A[i] - B[i];
    }
}

// 3. Multiplication: Performs R = A * B
// r1: Rows of A, c1: Cols of A (must match Rows of B), c2: Cols of B
EMSCRIPTEN_KEEPALIVE
void mulMatrices(int r1, int c1, int c2, int* A, int* B, int* R) {
    for (int i = 0; i < r1; i++) {
        for (int j = 0; j < c2; j++) {
            int resIdx = i * c2 + j;
            R[resIdx] = 0; // Initialize result cell
            for (int k = 0; k < c1; k++) {
                // R[i][j] += A[i][k] * B[k][j]
                R[resIdx] += A[i * c1 + k] * B[k * c2 + j];
            }
        }
    }
}