// Program 075 — Matrix Diagonals, Trace, and Triangular Matrix Classification

#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define MAX_DIM 20

typedef struct
{
    long long primary_sum;   /* Trace */
    long long secondary_sum; /* Anti-diagonal sum */
    long long union_sum;     /* Combined sum without center double-count */
} DiagonalMetrics;

typedef struct
{
    bool is_upper_triangular;
    bool is_lower_triangular;
    bool is_diagonal;
    bool is_identity;
} MatrixClassification;

/* Function Prototypes */
int read_square_matrix(int mat[][MAX_DIM], int n);
void print_matrix(const char *title, const int mat[][MAX_DIM], int n);
DiagonalMetrics analyze_diagonals(const int mat[][MAX_DIM], int n);
MatrixClassification classify_matrix(const int mat[][MAX_DIM], int n);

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

    printf("Enter %d integer(s) for the (%d x %d) matrix:\n", n * n, n, n);
    if (!read_square_matrix(matrix, n))
    {
        fprintf(stderr, "Error: Invalid integer input encountered.\n");
        return EXIT_FAILURE;
    }

    print_matrix("Input Square Matrix", matrix, n);

    DiagonalMetrics diag = analyze_diagonals(matrix, n);
    MatrixClassification cls = classify_matrix(matrix, n);

    printf("\n--- Diagonal Metrics ---\n");
    printf("Primary Diagonal (Trace) : %lld\n", diag.primary_sum);
    printf("Secondary Diagonal Sum   : %lld\n", diag.secondary_sum);
    printf("Unique Diagonal Union Sum: %lld\n", diag.union_sum);

    printf("\n--- Structural Classification ---\n");
    if (cls.is_identity)
    {
        printf("Type: Identity Matrix (I_%d)\n", n);
    }
    else if (cls.is_diagonal)
    {
        printf("Type: Diagonal Matrix (both Upper and Lower Triangular)\n");
    }
    else if (cls.is_upper_triangular)
    {
        printf("Type: Upper Triangular Matrix\n");
    }
    else if (cls.is_lower_triangular)
    {
        printf("Type: Lower Triangular Matrix\n");
    }
    else
    {
        printf("Type: General Square Matrix (Neither Upper nor Lower Triangular)\n");
    }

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

/* Prints an n x n matrix with aligned columns. */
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

/* Prints both diagonals and computes trace, anti-diagonal sum, and unique union sum. */
DiagonalMetrics analyze_diagonals(const int mat[][MAX_DIM], int n)
{
    DiagonalMetrics metrics = {0, 0, 0};

    printf("\nPrimary Diagonal Elements  : ");
    for (int i = 0; i < n; i++)
    {
        printf("%d ", mat[i][i]);
        metrics.primary_sum += mat[i][i];
    }

    printf("\nSecondary Diagonal Elements: ");
    for (int i = 0; i < n; i++)
    {
        printf("%d ", mat[i][n - 1 - i]);
        metrics.secondary_sum += mat[i][n - 1 - i];
    }
    printf("\n");

    metrics.union_sum = metrics.primary_sum + metrics.secondary_sum;
    if (n % 2 == 1)
    {
        metrics.union_sum -= mat[n / 2][n / 2];
    }

    return metrics;
}

/* Classifies an n x n matrix as Identity, Diagonal, Upper/Lower Triangular, or General. */
MatrixClassification classify_matrix(const int mat[][MAX_DIM], int n)
{
    MatrixClassification cls = {true, true, false, true};

    for (int i = 0; i < n; i++)
    {
        if (mat[i][i] != 1)
        {
            cls.is_identity = false;
        }
        for (int j = 0; j < n; j++)
        {
            if (i > j && mat[i][j] != 0)
            {
                cls.is_upper_triangular = false;
            }
            if (i < j && mat[i][j] != 0)
            {
                cls.is_lower_triangular = false;
            }
        }
    }

    cls.is_diagonal = (cls.is_upper_triangular && cls.is_lower_triangular);
    if (!cls.is_diagonal)
    {
        cls.is_identity = false;
    }

    return cls;
}

// Expected output:

/*
Enter the size N of the square matrix (1 to 20): 3
Enter 9 integer(s) for the (3 x 3) matrix:
  mat[0][0] = 1
  mat[0][1] = 2
  mat[0][2] = 3
  mat[1][0] = 0
  mat[1][1] = 4
  mat[1][2] = 5
  mat[2][0] = 0
  mat[2][1] = 0
  mat[2][2] = 6

--- Input Square Matrix (3 x 3) ---
     1      2      3
     0      4      5
     0      0      6

Primary Diagonal Elements  : 1 4 6
Secondary Diagonal Elements: 3 4 0

--- Diagonal Metrics ---
Primary Diagonal (Trace) : 11
Secondary Diagonal Sum   : 7
Unique Diagonal Union Sum: 14

--- Structural Classification ---
Type: Upper Triangular Matrix
*/