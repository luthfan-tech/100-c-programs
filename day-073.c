// Program 073 — Matrix Transpose and Symmetry Analysis

#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define MAX_DIM 20

/* Function Prototypes */
int read_matrix(int mat[][MAX_DIM], int rows, int cols);
void print_matrix(const char *title, const int mat[][MAX_DIM], int rows, int cols);
void transpose_rectangular(const int src[][MAX_DIM], int dst[][MAX_DIM], int rows, int cols);
void transpose_square_inplace(int mat[][MAX_DIM], int n);
bool is_symmetric(const int mat[][MAX_DIM], int n);
bool is_skew_symmetric(const int mat[][MAX_DIM], int n);

int main(void)
{
    int rows = 0, cols = 0;
    int matrix[MAX_DIM][MAX_DIM] = {{0}};

    printf("Enter rows and columns (1 to %d): ", MAX_DIM);
    if (scanf("%d %d", &rows, &cols) != 2 ||
        rows < 1 || rows > MAX_DIM || cols < 1 || cols > MAX_DIM)
    {
        fprintf(stderr, "Error: Dimensions must be integers between 1 and %d.\n", MAX_DIM);
        return EXIT_FAILURE;
    }

    printf("Enter %d integer(s) for (%d x %d) matrix:\n", rows * cols, rows, cols);
    if (!read_matrix(matrix, rows, cols))
    {
        fprintf(stderr, "Error: Invalid integer input encountered.\n");
        return EXIT_FAILURE;
    }

    print_matrix("Original Matrix", matrix, rows, cols);

    if (rows == cols)
    {
        printf("\n--- Square Matrix Properties (%d x %d) ---\n", rows, cols);
        printf("Symmetric (A^T == A)       : %s\n", is_symmetric(matrix, rows) ? "Yes" : "No");
        printf("Skew-Symmetric (A^T == -A) : %s\n", is_skew_symmetric(matrix, rows) ? "Yes" : "No");

        transpose_square_inplace(matrix, rows);
        print_matrix("In-Place Transposed Matrix", matrix, rows, cols);
    }
    else
    {
        int transposed[MAX_DIM][MAX_DIM] = {{0}};
        transpose_rectangular(matrix, transposed, rows, cols);

        char label[64];
        snprintf(label, sizeof(label), "Out-of-Place Transposed (%d x %d)", cols, rows);
        print_matrix(label, transposed, cols, rows);
    }

    return EXIT_SUCCESS;
}

/* Reads rows x cols integers into mat. Returns 1 on success, 0 on failure. */
int read_matrix(int mat[][MAX_DIM], int rows, int cols)
{
    for (int i = 0; i < rows; i++)
    {
        for (int j = 0; j < cols; j++)
        {
            printf("  mat[%d][%d] = ", i, j);
            if (scanf("%d", &mat[i][j]) != 1)
            {
                return 0;
            }
        }
    }
    return 1;
}

/* Prints a labeled matrix with aligned columns. */
void print_matrix(const char *title, const int mat[][MAX_DIM], int rows, int cols)
{
    printf("\n--- %s ---\n", title);
    for (int i = 0; i < rows; i++)
    {
        for (int j = 0; j < cols; j++)
        {
            printf("%6d ", mat[i][j]);
        }
        printf("\n");
    }
}

/* Writes transpose of (rows x cols) src into (cols x rows) dst. */
void transpose_rectangular(const int src[][MAX_DIM], int dst[][MAX_DIM], int rows, int cols)
{
    for (int i = 0; i < rows; i++)
    {
        for (int j = 0; j < cols; j++)
        {
            dst[j][i] = src[i][j];
        }
    }
}

/* Transposes an n x n matrix in-place in O(1) auxiliary space. */
void transpose_square_inplace(int mat[][MAX_DIM], int n)
{
    for (int i = 0; i < n; i++)
    {
        for (int j = i + 1; j < n; j++)
        {
            int temp = mat[i][j];
            mat[i][j] = mat[j][i];
            mat[j][i] = temp;
        }
    }
}

/* Checks if mat[i][j] == mat[j][i] for all off-diagonal pairs. */
bool is_symmetric(const int mat[][MAX_DIM], int n)
{
    for (int i = 0; i < n; i++)
    {
        for (int j = i + 1; j < n; j++)
        {
            if (mat[i][j] != mat[j][i])
            {
                return false;
            }
        }
    }
    return true;
}

/* Checks if mat[i][j] == -mat[j][i] for all pairs (including diagonal == 0). */
bool is_skew_symmetric(const int mat[][MAX_DIM], int n)
{
    for (int i = 0; i < n; i++)
    {
        if (mat[i][i] != 0)
        {
            return false;
        }
        for (int j = i + 1; j < n; j++)
        {
            if (mat[i][j] != -mat[j][i])
            {
                return false;
            }
        }
    }
    return true;
}

// Expected output:

/*
Enter rows and columns (1 to 20): 2 3
Enter 6 integer(s) for (2 x 3) matrix:
  mat[0][0] = 1
  mat[0][1] = 2
  mat[0][2] = 3
  mat[1][0] = 4
  mat[1][1] = 5
  mat[1][2] = 6

--- Original Matrix ---
     1      2      3
     4      5      6

--- Out-of-Place Transposed (3 x 2) ---
     1      4
     2      5
     3      6
*/