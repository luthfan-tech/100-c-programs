// Program 079 — Sparse Matrix Representation (COO Triplet Compression)

#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define MAX_DIM 20

typedef struct
{
    int row;
    int col;
    int val;
} Triplet;

typedef struct
{
    int rows;
    int cols;
    int nnz;
    Triplet *data;
} SparseMatrix;

/* Function Prototypes */
int read_matrix(int mat[][MAX_DIM], int rows, int cols);
void print_dense(const char *title, const int mat[][MAX_DIM], int rows, int cols);
bool compress_to_coo(const int dense[][MAX_DIM], int rows, int cols, SparseMatrix *out_sparse);
void destroy_sparse(SparseMatrix *sparse);
void reconstruct_dense(const SparseMatrix *sparse, int out_dense[][MAX_DIM]);
void print_coo_report(const SparseMatrix *sparse);
bool matrices_equal(const int a[][MAX_DIM], const int b[][MAX_DIM], int rows, int cols);

int main(void)
{
    int rows = 0, cols = 0;
    int original[MAX_DIM][MAX_DIM] = {{0}};
    int reconstructed[MAX_DIM][MAX_DIM] = {{0}};

    printf("Enter rows and columns (1 to %d): ", MAX_DIM);
    if (scanf("%d %d", &rows, &cols) != 2 ||
        rows < 1 || rows > MAX_DIM || cols < 1 || cols > MAX_DIM)
    {
        fprintf(stderr, "Error: Dimensions must be integers between 1 and %d.\n", MAX_DIM);
        return EXIT_FAILURE;
    }

    printf("Enter %d integer(s) for (%d x %d) matrix (use 0 for empty cells):\n",
           rows * cols, rows, cols);
    if (!read_matrix(original, rows, cols))
    {
        fprintf(stderr, "Error: Invalid integer input encountered.\n");
        return EXIT_FAILURE;
    }

    print_dense("Original Dense Matrix", original, rows, cols);

    SparseMatrix coo = {0, 0, 0, NULL};
    if (!compress_to_coo(original, rows, cols, &coo))
    {
        fprintf(stderr, "Fatal: Heap allocation failed during COO compression.\n");
        return EXIT_FAILURE;
    }

    print_coo_report(&coo);

    reconstruct_dense(&coo, reconstructed);
    print_dense("Reconstructed Dense Matrix", reconstructed, rows, cols);

    printf("\nIntegrity Verification: %s\n",
           matrices_equal(original, reconstructed, rows, cols) ? "PASSED (Exact Match)" : "FAILED");

    destroy_sparse(&coo);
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

/* Prints a labeled dense matrix with aligned columns. */
void print_dense(const char *title, const int mat[][MAX_DIM], int rows, int cols)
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
 * Two-Pass COO Compression:
 * Pass 1 counts non-zero elements; Pass 2 allocates exact heap buffer and populates triplets.
 */
bool compress_to_coo(const int dense[][MAX_DIM], int rows, int cols, SparseMatrix *out_sparse)
{
    int count = 0;
    for (int i = 0; i < rows; i++)
    {
        for (int j = 0; j < cols; j++)
        {
            if (dense[i][j] != 0)
            {
                count++;
            }
        }
    }

    out_sparse->rows = rows;
    out_sparse->cols = cols;
    out_sparse->nnz = count;
    out_sparse->data = NULL;

    if (count > 0)
    {
        out_sparse->data = (Triplet *)malloc((size_t)count * sizeof(Triplet));
        if (!out_sparse->data)
        {
            return false;
        }

        int k = 0;
        for (int i = 0; i < rows; i++)
        {
            for (int j = 0; j < cols; j++)
            {
                if (dense[i][j] != 0)
                {
                    out_sparse->data[k].row = i;
                    out_sparse->data[k].col = j;
                    out_sparse->data[k].val = dense[i][j];
                    k++;
                }
            }
        }
    }

    return true;
}

/* Releases heap-allocated triplet storage cleanly. */
void destroy_sparse(SparseMatrix *sparse)
{
    if (sparse)
    {
        free(sparse->data);
        sparse->data = NULL;
        sparse->nnz = 0;
    }
}

/* Reconstructs dense 2D matrix from COO triplets in O(rows * cols + nnz) time. */
void reconstruct_dense(const SparseMatrix *sparse, int out_dense[][MAX_DIM])
{
    for (int i = 0; i < sparse->rows; i++)
    {
        for (int j = 0; j < sparse->cols; j++)
        {
            out_dense[i][j] = 0;
        }
    }

    for (int k = 0; k < sparse->nnz; k++)
    {
        int r = sparse->data[k].row;
        int c = sparse->data[k].col;
        out_dense[r][c] = sparse->data[k].val;
    }
}

/* Displays COO triplet table, sparsity ratio, and byte-level memory comparison. */
void print_coo_report(const SparseMatrix *sparse)
{
    int total_cells = sparse->rows * sparse->cols;
    int zero_cells = total_cells - sparse->nnz;
    double sparsity_pct = (total_cells > 0) ? ((double)zero_cells / total_cells) * 100.0 : 0.0;

    size_t dense_bytes = (size_t)total_cells * sizeof(int);
    size_t coo_bytes = sizeof(SparseMatrix) + (size_t)sparse->nnz * sizeof(Triplet);

    printf("\n--- Compressed COO Representation ---\n");
    printf("Dimensions   : %d x %d (%d total cells)\n", sparse->rows, sparse->cols, total_cells);
    printf("Non-Zeros    : %d | Zeros: %d (Sparsity: %.1f%%)\n",
           sparse->nnz, zero_cells, sparsity_pct);
    printf("Classification: %s\n", (zero_cells > total_cells / 2) ? "Sparse Matrix" : "Dense Matrix");
    printf("Memory Usage : Dense = %zu bytes | COO = %zu bytes\n\n", dense_bytes, coo_bytes);

    if (sparse->nnz == 0)
    {
        printf("  (No non-zero entries)\n");
        return;
    }

    printf("  Index |   Row |   Col |   Value\n");
    printf("  ------+-------+-------+--------\n");
    for (int k = 0; k < sparse->nnz; k++)
    {
        printf("  %5d | %5d | %5d | %7d\n",
               k, sparse->data[k].row, sparse->data[k].col, sparse->data[k].val);
    }
}

/* Verifies that two (rows x cols) matrices contain identical values. */
bool matrices_equal(const int a[][MAX_DIM], const int b[][MAX_DIM], int rows, int cols)
{
    for (int i = 0; i < rows; i++)
    {
        for (int j = 0; j < cols; j++)
        {
            if (a[i][j] != b[i][j])
            {
                return false;
            }
        }
    }
    return true;
}

// Expected output:

/*
Enter rows and columns (1 to 20): 4 5
Enter 20 integer(s) for (4 x 5) matrix (use 0 for empty cells):
  mat[0][0] = 0
  ...

--- Original Dense Matrix (4 x 5) ---
     0      0      3      0      4
     0      0      5      7      0
     0      0      0      0      0
     0      2      6      0      0

--- Compressed COO Representation ---
Dimensions   : 4 x 5 (20 total cells)
Non-Zeros    : 6 | Zeros: 14 (Sparsity: 70.0%)
Classification: Sparse Matrix
Memory Usage : Dense = 80 bytes | COO = 96 bytes

  Index |   Row |   Col |   Value
  ------+-------+-------+--------
      0 |     0 |     2 |       3
      1 |     0 |     4 |       4
      2 |     1 |     2 |       5
      3 |     1 |     3 |       7
      4 |     3 |     1 |       2
      5 |     3 |     2 |       6

--- Reconstructed Dense Matrix (4 x 5) ---
     0      0      3      0      4
     0      0      5      7      0
     0      0      0      0      0
     0      2      6      0      0

Integrity Verification: PASSED (Exact Match)
*/