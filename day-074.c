// Program 074 — Matrix Multiplication ($O(N^3)$) with Cache-Friendly Loop Ordering

#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define MAX_DIM 20
#define MAX_ELEMENTS (MAX_DIM * MAX_DIM)

/* Function Prototypes */
bool read_flat_matrix(double *mat, size_t rows, size_t cols, char name);
void print_flat_matrix(const char *title, const double *mat, size_t rows, size_t cols);
bool matrix_multiply(const double *restrict A, size_t rowsA, size_t colsA,
                     const double *restrict B, size_t rowsB, size_t colsB,
                     double *restrict C);

int main(void)
{
    size_t rowsA = 0, colsA = 0;
    size_t rowsB = 0, colsB = 0;
    double A[MAX_ELEMENTS] = {0.0};
    double B[MAX_ELEMENTS] = {0.0};
    double C[MAX_ELEMENTS] = {0.0};

    printf("Enter dimensions of Matrix A (rows cols, 1 to %d): ", MAX_DIM);
    if (scanf("%zu %zu", &rowsA, &colsA) != 2 ||
        rowsA == 0 || rowsA > MAX_DIM || colsA == 0 || colsA > MAX_DIM)
    {
        fprintf(stderr, "Error: Dimensions must be between 1 and %d.\n", MAX_DIM);
        return EXIT_FAILURE;
    }

    printf("Enter dimensions of Matrix B (rows cols, 1 to %d): ", MAX_DIM);
    if (scanf("%zu %zu", &rowsB, &colsB) != 2 ||
        rowsB == 0 || rowsB > MAX_DIM || colsB == 0 || colsB > MAX_DIM)
    {
        fprintf(stderr, "Error: Dimensions must be between 1 and %d.\n", MAX_DIM);
        return EXIT_FAILURE;
    }

    /* Early conformability check before reading elements */
    if (colsA != rowsB)
    {
        fprintf(stderr, "Error: Incompatible dimensions (%zux%zu) * (%zux%zu). Inner dimensions (%zu != %zu) must match.\n",
                rowsA, colsA, rowsB, colsB, colsA, rowsB);
        return EXIT_FAILURE;
    }

    if (!read_flat_matrix(A, rowsA, colsA, 'A') || !read_flat_matrix(B, rowsB, colsB, 'B'))
    {
        fprintf(stderr, "Error: Invalid numeric input encountered.\n");
        return EXIT_FAILURE;
    }

    if (!matrix_multiply(A, rowsA, colsA, B, rowsB, colsB, C))
    {
        fprintf(stderr, "Error: Matrix multiplication failed.\n");
        return EXIT_FAILURE;
    }

    print_flat_matrix("Matrix A", A, rowsA, colsA);
    print_flat_matrix("Matrix B", B, rowsB, colsB);
    print_flat_matrix("Product Matrix C = A x B", C, rowsA, colsB);

    printf("\nTelemetry: Result size = %zux%zu | Multiply-Accumulate ops = %zu\n",
           rowsA, colsB, rowsA * colsA * colsB);

    return EXIT_SUCCESS;
}

/* Reads rows x cols floating-point numbers into flat row-major buffer. */
bool read_flat_matrix(double *mat, size_t rows, size_t cols, char name)
{
    printf("\nEnter %zu element(s) for Matrix %c (%zux%zu):\n", rows * cols, name, rows, cols);
    for (size_t i = 0; i < rows; i++)
    {
        for (size_t j = 0; j < cols; j++)
        {
            printf("  %c[%zu][%zu] = ", name, i, j);
            if (scanf("%lf", &mat[i * cols + j]) != 1)
            {
                return false;
            }
        }
    }
    return true;
}

/* Prints a labeled flat row-major matrix. */
void print_flat_matrix(const char *title, const double *mat, size_t rows, size_t cols)
{
    printf("\n--- %s (%zux%zu) ---\n", title, rows, cols);
    for (size_t i = 0; i < rows; i++)
    {
        for (size_t j = 0; j < cols; j++)
        {
            printf("%9.2f ", mat[i * cols + j]);
        }
        printf("\n");
    }
}

/*
 * Multiplies A (rowsA x colsA) by B (rowsB x colsB) into C (rowsA x colsB)
 * using cache-friendly i-k-j stride-1 traversal and restrict aliasing hints.
 */
bool matrix_multiply(const double *restrict A, size_t rowsA, size_t colsA,
                     const double *restrict B, size_t rowsB, size_t colsB,
                     double *restrict C)
{
    if (colsA != rowsB || rowsA == 0 || colsA == 0 || colsB == 0 ||
        A == NULL || B == NULL || C == NULL)
    {
        return false;
    }

    for (size_t i = 0; i < rowsA * colsB; i++)
    {
        C[i] = 0.0;
    }

    for (size_t i = 0; i < rowsA; i++)
    {
        for (size_t k = 0; k < colsA; k++)
        {
            double a_ik = A[i * colsA + k];
            for (size_t j = 0; j < colsB; j++)
            {
                C[i * colsB + j] += a_ik * B[k * colsB + j];
            }
        }
    }

    return true;
}

// Expected output:

/*
Enter dimensions of Matrix A (rows cols, 1 to 20): 2 3
Enter dimensions of Matrix B (rows cols, 1 to 20): 3 2

Enter 6 element(s) for Matrix A (2x3):
  A[0][0] = 1
  A[0][1] = 2
  A[0][2] = 3
  A[1][0] = 4
  A[1][1] = 5
  A[1][2] = 6

Enter 6 element(s) for Matrix B (3x2):
  B[0][0] = 7
  B[0][1] = 8
  B[1][0] = 9
  B[1][1] = 10
  B[2][0] = 11
  B[2][1] = 12

--- Matrix A (2x3) ---
     1.00      2.00      3.00
     4.00      5.00      6.00

--- Matrix B (3x2) ---
     7.00      8.00
     9.00     10.00
    11.00     12.00

--- Product Matrix C = A x B (2x2) ---
    58.00     64.00
   139.00    154.00

Telemetry: Result size = 2x2 | Multiply-Accumulate ops = 12
*/