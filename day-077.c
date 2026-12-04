// Program 077 — In-Place $90^\circ$ Matrix Rotation

#include <stdio.h>
#include <stdlib.h>

#define MAX_DIM 20

/* Function Prototypes */
int read_square_matrix(int mat[][MAX_DIM], int n);
void print_matrix(const char *title, const int mat[][MAX_DIM], int n);
void swap_int(int *a, int *b);
void reverse_row(int row[], int n);
void transpose_inplace(int mat[][MAX_DIM], int n);
void rotate_clockwise_90(int mat[][MAX_DIM], int n);
void rotate_counter_clockwise_90(int mat[][MAX_DIM], int n);

int main(void)
{
    int n = 0;
    int matrix[MAX_DIM][MAX_DIM] = {{0}};

    printf("Enter the size N of the square matrix (1 to %d): ", MAX_DIM);
    if (scanf("%d", &n) != 1 || n < 1 || n > MAX_DIM)
    {
        fprintf(stderr, "Error: N must be an integer between 1 and %d.\n", MAX_DIM);
        return EXIT_FAILURE;
    }

    printf("Enter %d integer(s) for (%d x %d) matrix:\n", n * n, n, n);
    if (!read_square_matrix(matrix, n))
    {
        fprintf(stderr, "Error: Invalid integer input encountered.\n");
        return EXIT_FAILURE;
    }

    print_matrix("Original Matrix", matrix, n);

    rotate_clockwise_90(matrix, n);
    print_matrix("Rotated 90 Degrees Clockwise", matrix, n);

    rotate_counter_clockwise_90(matrix, n);
    print_matrix("Rotated 90 Degrees Counter-Clockwise (Restored)", matrix, n);

    return EXIT_SUCCESS;
}

/* Reads n x n integers into mat. Returns 1 on success, 0 on failure. */
int read_square_matrix(int mat[][MAX_DIM], int n)
{
    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < n; j++)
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

/* Prints a labeled n x n matrix with aligned columns. */
void print_matrix(const char *title, const int mat[][MAX_DIM], int n)
{
    printf("\n--- %s (%d x %d) ---\n", title, n, n);
    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < n; j++)
        {
            printf("%6d ", mat[i][j]);
        }
        printf("\n");
    }
}

/* Swaps two integers in-place. */
void swap_int(int *a, int *b)
{
    int temp = *a;
    *a = *b;
    *b = temp;
}

/* Reverses a contiguous 1D matrix row of length n in-place. */
void reverse_row(int row[], int n)
{
    int left = 0;
    int right = n - 1;
    while (left < right)
    {
        swap_int(&row[left], &row[right]);
        left++;
        right--;
    }
}

/* Reflects an n x n matrix across its main diagonal in-place. */
void transpose_inplace(int mat[][MAX_DIM], int n)
{
    for (int i = 0; i < n; i++)
    {
        for (int j = i + 1; j < n; j++)
        {
            swap_int(&mat[i][j], &mat[j][i]);
        }
    }
}

/* Rotates matrix 90 degrees clockwise in O(N^2) time and O(1) space. */
void rotate_clockwise_90(int mat[][MAX_DIM], int n)
{
    transpose_inplace(mat, n);
    for (int i = 0; i < n; i++)
    {
        reverse_row(mat[i], n);
    }
}

/* Rotates matrix 90 degrees counter-clockwise using cache-friendly row reversals. */
void rotate_counter_clockwise_90(int mat[][MAX_DIM], int n)
{
    for (int i = 0; i < n; i++)
    {
        reverse_row(mat[i], n);
    }
    transpose_inplace(mat, n);
}

// Expected output:

/*
Enter the size N of the square matrix (1 to 20): 3
Enter 9 integer(s) for (3 x 3) matrix:
  mat[0][0] = 1
  mat[0][1] = 2
  mat[0][2] = 3
  mat[1][0] = 4
  mat[1][1] = 5
  mat[1][2] = 6
  mat[2][0] = 7
  mat[2][1] = 8
  mat[2][2] = 9

--- Original Matrix (3 x 3) ---
     1      2      3
     4      5      6
     7      8      9

--- Rotated 90 Degrees Clockwise (3 x 3) ---
     7      4      1
     8      5      2
     9      6      3

--- Rotated 90 Degrees Counter-Clockwise (Restored) (3 x 3) ---
     1      2      3
     4      5      6
     7      8      9
*/