// Program 078 — Staircase Search in a Row- and Column-Sorted Matrix

#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define MAX_DIM 20

/* Function Prototypes */
int read_matrix(int mat[][MAX_DIM], int rows, int cols);
void print_matrix(const char *title, const int mat[][MAX_DIM], int rows, int cols);
bool is_row_col_sorted(const int mat[][MAX_DIM], int rows, int cols);
bool staircase_search(const int mat[][MAX_DIM], int rows, int cols, int target,
                      int *out_row, int *out_col, int *steps);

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

    printf("Enter %d integer(s) (rows and columns sorted in non-decreasing order):\n", rows * cols);
    if (!read_matrix(matrix, rows, cols))
    {
        fprintf(stderr, "Error: Invalid integer input encountered.\n");
        return EXIT_FAILURE;
    }

    print_matrix("Input Matrix", matrix, rows, cols);

    if (!is_row_col_sorted(matrix, rows, cols))
    {
        fprintf(stderr, "\nError: Precondition failed. Matrix is not sorted both row-wise and column-wise.\n");
        return EXIT_FAILURE;
    }

    int target = 0;
    printf("\nEnter target integer to search: ");
    if (scanf("%d", &target) != 1)
    {
        fprintf(stderr, "Error: Invalid target integer.\n");
        return EXIT_FAILURE;
    }

    int found_row = -1;
    int found_col = -1;
    int steps = 0;

    printf("\n--- Staircase Search Telemetry ---\n");
    if (staircase_search(matrix, rows, cols, target, &found_row, &found_col, &steps))
    {
        printf("Status : Found target %d at coordinates (%d, %d)\n", target, found_row, found_col);
    }
    else
    {
        printf("Status : Target %d not found in matrix\n", target);
    }
    printf("Steps  : %d comparison(s) (Theoretical max O(R + C) = %d)\n", steps, rows + cols);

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
    printf("\n--- %s (%d x %d) ---\n", title, rows, cols);
    for (int i = 0; i < rows; i++)
    {
        for (int j = 0; j < cols; j++)
        {
            printf("%6d ", mat[i][j]);
        }
        printf("\n");
    }
}

/* Verifies non-decreasing sort order across every row and down every column. */
bool is_row_col_sorted(const int mat[][MAX_DIM], int rows, int cols)
{
    for (int i = 0; i < rows; i++)
    {
        for (int j = 0; j < cols; j++)
        {
            if (j + 1 < cols && mat[i][j] > mat[i][j + 1])
            {
                return false;
            }
            if (i + 1 < rows && mat[i][j] > mat[i + 1][j])
            {
                return false;
            }
        }
    }
    return true;
}

/*
 * Searches a row-wise and column-wise sorted matrix in O(rows + cols) time
 * starting from the top-right saddle corner (0, cols - 1).
 */
bool staircase_search(const int mat[][MAX_DIM], int rows, int cols, int target,
                      int *out_row, int *out_col, int *steps)
{
    int row = 0;
    int col = cols - 1;
    int count = 0;

    while (row < rows && col >= 0)
    {
        count++;
        int current = mat[row][col];

        if (current == target)
        {
            *out_row = row;
            *out_col = col;
            *steps = count;
            return true;
        }
        else if (current > target)
        {
            col--; /* Eliminate current column */
        }
        else
        {
            row++; /* Eliminate current row */
        }
    }

    *steps = count;
    return false;
}

// Expected output:

/*
Enter rows and columns (1 to 20): 4 4
Enter 16 integer(s) (rows and columns sorted in non-decreasing order):
  mat[0][0] = 10
  mat[0][1] = 20
  mat[0][2] = 30
  mat[0][3] = 40
  mat[1][0] = 15
  mat[1][1] = 25
  mat[1][2] = 35
  mat[1][3] = 45
  mat[2][0] = 27
  mat[2][1] = 29
  mat[2][2] = 37
  mat[2][3] = 48
  mat[3][0] = 32
  mat[3][1] = 33
  mat[3][2] = 39
  mat[3][3] = 50

--- Input Matrix (4 x 4) ---
    10     20     30     40
    15     25     35     45
    27     29     37     48
    32     33     39     50

Enter target integer to search: 29

--- Staircase Search Telemetry ---
Status : Found target 29 at coordinates (2, 1)
Steps  : 5 comparison(s) (Theoretical max O(R + C) = 8)
*/