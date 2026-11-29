// Program 072 — Matrix Addition, Subtraction, and Scalar Multiplication

#include <stdio.h>
#include <stdlib.h>

#define MAX_DIM 20

/* Function Prototypes */
int read_matrix(int mat[][MAX_DIM], int rows, int cols, char name);
void print_matrix_ll(const char *title, const long long mat[][MAX_DIM], int rows, int cols);
void matrix_add(const int a[][MAX_DIM], const int b[][MAX_DIM],
                long long out[][MAX_DIM], int rows, int cols);
void matrix_subtract(const int a[][MAX_DIM], const int b[][MAX_DIM],
                     long long out[][MAX_DIM], int rows, int cols);
void matrix_scalar_multiply(const int a[][MAX_DIM], int scalar,
                            long long out[][MAX_DIM], int rows, int cols);

int main(void)
{
    int rows = 0, cols = 0, scalar = 0;
    int mat_a[MAX_DIM][MAX_DIM] = {{0}};
    int mat_b[MAX_DIM][MAX_DIM] = {{0}};
    long long sum[MAX_DIM][MAX_DIM] = {{0}};
    long long diff[MAX_DIM][MAX_DIM] = {{0}};
    long long scaled_a[MAX_DIM][MAX_DIM] = {{0}};

    printf("Enter shared matrix dimensions (rows cols, 1 to %d): ", MAX_DIM);
    if (scanf("%d %d", &rows, &cols) != 2 ||
        rows < 1 || rows > MAX_DIM || cols < 1 || cols > MAX_DIM)
    {
        fprintf(stderr, "Error: Dimensions must be integers between 1 and %d.\n", MAX_DIM);
        return EXIT_FAILURE;
    }

    if (!read_matrix(mat_a, rows, cols, 'A') || !read_matrix(mat_b, rows, cols, 'B'))
    {
        fprintf(stderr, "Error: Invalid integer input encountered while reading matrices.\n");
        return EXIT_FAILURE;
    }

    printf("\nEnter integer scalar multiplier for Matrix A: ");
    if (scanf("%d", &scalar) != 1)
    {
        fprintf(stderr, "Error: Invalid scalar integer.\n");
        return EXIT_FAILURE;
    }

    matrix_add(mat_a, mat_b, sum, rows, cols);
    matrix_subtract(mat_a, mat_b, diff, rows, cols);
    matrix_scalar_multiply(mat_a, scalar, scaled_a, rows, cols);

    print_matrix_ll("Matrix Addition (A + B)", sum, rows, cols);
    print_matrix_ll("Matrix Subtraction (A - B)", diff, rows, cols);

    char label[64];
    snprintf(label, sizeof(label), "Scalar Multiplication (%d * A)", scalar);
    print_matrix_ll(label, scaled_a, rows, cols);

    return EXIT_SUCCESS;
}

/* Reads rows x cols integers into mat. Returns 1 on success, 0 on failure. */
int read_matrix(int mat[][MAX_DIM], int rows, int cols, char name)
{
    printf("\nEnter elements of Matrix %c (%d x %d):\n", name, rows, cols);
    for (int i = 0; i < rows; i++)
    {
        for (int j = 0; j < cols; j++)
        {
            printf("  %c[%d][%d] = ", name, i, j);
            if (scanf("%d", &mat[i][j]) != 1)
            {
                return 0;
            }
        }
    }
    return 1;
}

/* Prints a labeled 64-bit matrix with aligned columns. */
void print_matrix_ll(const char *title, const long long mat[][MAX_DIM], int rows, int cols)
{
    printf("\n--- %s ---\n", title);
    for (int i = 0; i < rows; i++)
    {
        for (int j = 0; j < cols; j++)
        {
            printf("%8lld ", mat[i][j]);
        }
        printf("\n");
    }
}

/* Computes out = A + B in O(rows * cols) time. */
void matrix_add(const int a[][MAX_DIM], const int b[][MAX_DIM],
                long long out[][MAX_DIM], int rows, int cols)
{
    for (int i = 0; i < rows; i++)
    {
        for (int j = 0; j < cols; j++)
        {
            out[i][j] = (long long)a[i][j] + b[i][j];
        }
    }
}

/* Computes out = A - B in O(rows * cols) time. */
void matrix_subtract(const int a[][MAX_DIM], const int b[][MAX_DIM],
                     long long out[][MAX_DIM], int rows, int cols)
{
    for (int i = 0; i < rows; i++)
    {
        for (int j = 0; j < cols; j++)
        {
            out[i][j] = (long long)a[i][j] - b[i][j];
        }
    }
}

/* Computes out = scalar * A in O(rows * cols) time. */
void matrix_scalar_multiply(const int a[][MAX_DIM], int scalar,
                            long long out[][MAX_DIM], int rows, int cols)
{
    for (int i = 0; i < rows; i++)
    {
        for (int j = 0; j < cols; j++)
        {
            out[i][j] = (long long)scalar * a[i][j];
        }
    }
}

// Expected output:

/*
Enter shared matrix dimensions (rows cols, 1 to 20): 2 2

Enter elements of Matrix A (2 x 2):
  A[0][0] = 5
  A[0][1] = 8
  A[1][0] = 3
  A[1][1] = 2

Enter elements of Matrix B (2 x 2):
  B[0][0] = 1
  B[0][1] = 4
  B[1][0] = 7
  B[1][1] = 6

Enter integer scalar multiplier for Matrix A: 3

--- Matrix Addition (A + B) ---
       6       12
      10        8

--- Matrix Subtraction (A - B) ---
       4        4
      -4       -4

--- Scalar Multiplication (3 * A) ---
      15       24
       9        6
*/