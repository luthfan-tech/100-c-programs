// Program 076 — Spiral Matrix Traversal and Spiral Grid Generation

#include <stdio.h>
#include <stdlib.h>

#define MAX_DIM 20

/* Function Prototypes */
int read_matrix(int mat[][MAX_DIM], int rows, int cols);
void print_matrix(const char *title, const int mat[][MAX_DIM], int rows, int cols);
int extract_spiral_order(const int mat[][MAX_DIM], int rows, int cols, int out_seq[]);
void generate_spiral_matrix(int mat[][MAX_DIM], int rows, int cols);

int main(void)
{
    int rows = 0, cols = 0;
    int matrix[MAX_DIM][MAX_DIM] = {{0}};
    int spiral_seq[MAX_DIM * MAX_DIM] = {0};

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

    print_matrix("Input Matrix", matrix, rows, cols);

    /* 1. Extract Clockwise Spiral Traversal */
    int total = extract_spiral_order(matrix, rows, cols, spiral_seq);
    printf("\n--- Clockwise Spiral Traversal (%d elements) ---\n[", total);
    for (int i = 0; i < total; i++)
    {
        printf("%d%s", spiral_seq[i], (i < total - 1) ? ", " : "");
    }
    printf("]\n");

    /* 2. Generate Sequential Spiral Grid (1 to rows * cols) */
    int spiral_grid[MAX_DIM][MAX_DIM] = {{0}};
    generate_spiral_matrix(spiral_grid, rows, cols);
    print_matrix("Generated Sequential Spiral Grid", spiral_grid, rows, cols);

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

/*
 * Extracts elements of a (rows x cols) matrix in clockwise spiral order into out_seq.
 * Time Complexity: O(rows * cols), Auxiliary Space: O(1). Returns count written.
 */
int extract_spiral_order(const int mat[][MAX_DIM], int rows, int cols, int out_seq[])
{
    int top = 0;
    int bottom = rows - 1;
    int left = 0;
    int right = cols - 1;
    int idx = 0;

    while (top <= bottom && left <= right)
    {
        /* 1. Top row: left -> right */
        for (int j = left; j <= right; j++)
        {
            out_seq[idx++] = mat[top][j];
        }
        top++;

        /* 2. Right column: top -> bottom */
        for (int i = top; i <= bottom; i++)
        {
            out_seq[idx++] = mat[i][right];
        }
        right--;

        /* 3. Bottom row: right -> left (guarded for single-row remainder) */
        if (top <= bottom)
        {
            for (int j = right; j >= left; j--)
            {
                out_seq[idx++] = mat[bottom][j];
            }
            bottom--;
        }

        /* 4. Left column: bottom -> top (guarded for single-column remainder) */
        if (left <= right)
        {
            for (int i = bottom; i >= top; i--)
            {
                out_seq[idx++] = mat[i][left];
            }
            left++;
        }
    }

    return idx;
}

/* Fills a (rows x cols) matrix with sequential values 1 .. (rows * cols) in spiral order. */
void generate_spiral_matrix(int mat[][MAX_DIM], int rows, int cols)
{
    int top = 0;
    int bottom = rows - 1;
    int left = 0;
    int right = cols - 1;
    int val = 1;

    while (top <= bottom && left <= right)
    {
        for (int j = left; j <= right; j++)
        {
            mat[top][j] = val++;
        }
        top++;

        for (int i = top; i <= bottom; i++)
        {
            mat[i][right] = val++;
        }
        right--;

        if (top <= bottom)
        {
            for (int j = right; j >= left; j--)
            {
                mat[bottom][j] = val++;
            }
            bottom--;
        }

        if (left <= right)
        {
            for (int i = bottom; i >= top; i--)
            {
                mat[i][left] = val++;
            }
            left++;
        }
    }
}

// Expected output:

/*
Enter rows and columns (1 to 20): 3 4
Enter 12 integer(s) for (3 x 4) matrix:
  mat[0][0] = 1
  mat[0][1] = 2
  mat[0][2] = 3
  mat[0][3] = 4
  mat[1][0] = 5
  mat[1][1] = 6
  mat[1][2] = 7
  mat[1][3] = 8
  mat[2][0] = 9
  mat[2][1] = 10
  mat[2][2] = 11
  mat[2][3] = 12

--- Input Matrix (3 x 4) ---
     1      2      3      4
     5      6      7      8
     9     10     11     12

--- Clockwise Spiral Traversal (12 elements) ---
[1, 2, 3, 4, 8, 12, 11, 10, 9, 5, 6, 7]

--- Generated Sequential Spiral Grid (3 x 4) ---
     1      2      3      4
    10     11     12      5
     9      8      7      6
*/