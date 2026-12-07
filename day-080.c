// Program 080 — 2D Matrix & Linear Algebra Workbench

#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define EPSILON 1e-9
#define MAX_WORKBENCH_DIM 20

typedef struct
{
    int rows;
    int cols;
    double **data;
} Matrix;

/* --- Function Prototypes --- */
double custom_fabs(double x);
Matrix *create_matrix(int rows, int cols);
void free_matrix(Matrix *m);
Matrix *clone_matrix(const Matrix *src);
void print_matrix(const Matrix *m, const char *label);
void clear_input_buffer(void);
int read_int(const char *prompt, int min, int max);
double read_double(const char *prompt);
Matrix *input_matrix_from_user(const char *name);

Matrix *add_matrices(const Matrix *A, const Matrix *B, int sign);
Matrix *scalar_multiply(const Matrix *A, double scalar);
Matrix *multiply_matrices(const Matrix *A, const Matrix *B);
Matrix *transpose_matrix(const Matrix *A);
bool determinant(const Matrix *A, double *out_det);
Matrix *inverse_matrix(const Matrix *A);
Matrix *rref(const Matrix *A, int *rank_out);

int main(void)
{
    Matrix *A = NULL;
    Matrix *B = NULL;
    Matrix *Result = NULL;
    int choice = 0;

    printf("====================================================\n");
    printf("   2D MATRIX & LINEAR ALGEBRA WORKBENCH (C11)       \n");
    printf("====================================================\n");

    while (true)
    {
        printf("\n--- WORKSPACE STATUS ---\n");
        printf("Matrix A: %s", A ? "Loaded" : "Empty");
        if (A)
            printf(" (%dx%d)", A->rows, A->cols);
        printf(" | Matrix B: %s", B ? "Loaded" : "Empty");
        if (B)
            printf(" (%dx%d)", B->rows, B->cols);
        printf(" | Last Result: %s\n", Result ? "Ready" : "None");

        printf("\n1.  Input/Overwrite Matrix A\n");
        printf("2.  Input/Overwrite Matrix B\n");
        printf("3.  Display Active Matrices (A & B)\n");
        printf("4.  Add (A + B)\n");
        printf("5.  Subtract (A - B)\n");
        printf("6.  Scalar Multiply (k * A)\n");
        printf("7.  Matrix Multiply (A * B)\n");
        printf("8.  Transpose (A^T)\n");
        printf("9.  Determinant of A\n");
        printf("10. Inverse of A (A^-1)\n");
        printf("11. Row Reduced Echelon Form (RREF) & Rank of A\n");
        printf("12. Promote Last Result into Matrix A\n");
        printf("0.  Exit\n");

        choice = read_int("\nSelect operation: ", 0, 12);

        if (choice == 0)
        {
            break;
        }

        switch (choice)
        {
        case 1:
            free_matrix(A);
            A = input_matrix_from_user("A");
            print_matrix(A, "Matrix A");
            break;

        case 2:
            free_matrix(B);
            B = input_matrix_from_user("B");
            print_matrix(B, "Matrix B");
            break;

        case 3:
            print_matrix(A, "Matrix A");
            print_matrix(B, "Matrix B");
            break;

        case 4:
            if (!A || !B)
            {
                printf("[Error] Both Matrix A and Matrix B must be loaded.\n");
            }
            else if (A->rows != B->rows || A->cols != B->cols)
            {
                printf("[Error] Dimension mismatch (%dx%d vs %dx%d).\n",
                       A->rows, A->cols, B->rows, B->cols);
            }
            else
            {
                free_matrix(Result);
                Result = add_matrices(A, B, 1);
                print_matrix(Result, "Result (A + B)");
            }
            break;

        case 5:
            if (!A || !B)
            {
                printf("[Error] Both Matrix A and Matrix B must be loaded.\n");
            }
            else if (A->rows != B->rows || A->cols != B->cols)
            {
                printf("[Error] Dimension mismatch (%dx%d vs %dx%d).\n",
                       A->rows, A->cols, B->rows, B->cols);
            }
            else
            {
                free_matrix(Result);
                Result = add_matrices(A, B, -1);
                print_matrix(Result, "Result (A - B)");
            }
            break;

        case 6:
            if (!A)
            {
                printf("[Error] Matrix A is empty.\n");
            }
            else
            {
                double k = read_double("Enter scalar multiplier k: ");
                free_matrix(Result);
                Result = scalar_multiply(A, k);
                print_matrix(Result, "Result (k * A)");
            }
            break;

        case 7:
            if (!A || !B)
            {
                printf("[Error] Both Matrix A and Matrix B must be loaded.\n");
            }
            else if (A->cols != B->rows)
            {
                printf("[Error] Incompatible dimensions (%dx%d * %dx%d). A.cols must equal B.rows.\n",
                       A->rows, A->cols, B->rows, B->cols);
            }
            else
            {
                free_matrix(Result);
                Result = multiply_matrices(A, B);
                print_matrix(Result, "Result (A * B)");
            }
            break;

        case 8:
            if (!A)
            {
                printf("[Error] Matrix A is empty.\n");
            }
            else
            {
                free_matrix(Result);
                Result = transpose_matrix(A);
                print_matrix(Result, "Result (A^T)");
            }
            break;

        case 9:
            if (!A)
            {
                printf("[Error] Matrix A is empty.\n");
            }
            else if (A->rows != A->cols)
            {
                printf("[Error] Determinant requires a square matrix (current: %dx%d).\n",
                       A->rows, A->cols);
            }
            else
            {
                double det = 0.0;
                if (determinant(A, &det))
                {
                    if (custom_fabs(det) < EPSILON)
                        det = 0.0;
                    printf("\nDeterminant det(A) = %.6f (%s)\n",
                           det, (det == 0.0) ? "Singular" : "Non-Singular / Invertible");
                }
                else
                {
                    printf("[Error] Allocation failed during determinant calculation.\n");
                }
            }
            break;

        case 10:
            if (!A)
            {
                printf("[Error] Matrix A is empty.\n");
            }
            else if (A->rows != A->cols)
            {
                printf("[Error] Inverse requires a square matrix (current: %dx%d).\n",
                       A->rows, A->cols);
            }
            else
            {
                Matrix *inv = inverse_matrix(A);
                if (!inv)
                {
                    printf("[Error] Matrix A is singular (det = 0) and has no inverse.\n");
                }
                else
                {
                    free_matrix(Result);
                    Result = inv;
                    print_matrix(Result, "Result (A^-1)");
                }
            }
            break;

        case 11:
            if (!A)
            {
                printf("[Error] Matrix A is empty.\n");
            }
            else
            {
                int rank = 0;
                Matrix *echelon = rref(A, &rank);
                if (echelon)
                {
                    free_matrix(Result);
                    Result = echelon;
                    print_matrix(Result, "Row Reduced Echelon Form (RREF)");
                    printf("Matrix Rank: %d (out of %dx%d)\n", rank, A->rows, A->cols);
                }
            }
            break;

        case 12:
            if (!Result)
            {
                printf("[Error] No computed result available to promote.\n");
            }
            else
            {
                free_matrix(A);
                A = Result;
                Result = NULL; /* Transfer ownership cleanly without double-free */
                printf("[Info] Last Result promoted to Matrix A.\n");
                print_matrix(A, "Matrix A");
            }
            break;

        default:
            break;
        }
    }

    free_matrix(A);
    free_matrix(B);
    free_matrix(Result);
    printf("All heap matrices freed cleanly. Goodbye!\n");
    return EXIT_SUCCESS;
}

/* --- Utility & Memory Lifecycle --- */

double custom_fabs(double x)
{
    return (x < 0.0) ? -x : x;
}

Matrix *create_matrix(int rows, int cols)
{
    if (rows <= 0 || cols <= 0)
        return NULL;

    Matrix *m = (Matrix *)malloc(sizeof(Matrix));
    if (!m)
        return NULL;

    m->rows = rows;
    m->cols = cols;
    m->data = (double **)malloc((size_t)rows * sizeof(double *));
    if (!m->data)
    {
        free(m);
        return NULL;
    }

    for (int i = 0; i < rows; i++)
    {
        m->data[i] = (double *)calloc((size_t)cols, sizeof(double));
        if (!m->data[i])
        {
            for (int j = 0; j < i; j++)
                free(m->data[j]);
            free(m->data);
            free(m);
            return NULL;
        }
    }
    return m;
}

void free_matrix(Matrix *m)
{
    if (!m)
        return;
    if (m->data)
    {
        for (int i = 0; i < m->rows; i++)
        {
            free(m->data[i]);
        }
        free(m->data);
    }
    free(m);
}

Matrix *clone_matrix(const Matrix *src)
{
    if (!src)
        return NULL;
    Matrix *dest = create_matrix(src->rows, src->cols);
    if (!dest)
        return NULL;

    for (int i = 0; i < src->rows; i++)
    {
        for (int j = 0; j < src->cols; j++)
        {
            dest->data[i][j] = src->data[i][j];
        }
    }
    return dest;
}

void print_matrix(const Matrix *m, const char *label)
{
    if (!m)
    {
        printf("\n[%s]: Empty / Undefined\n", label);
        return;
    }
    printf("\n--- %s (%dx%d) ---\n", label, m->rows, m->cols);
    for (int i = 0; i < m->rows; i++)
    {
        printf("| ");
        for (int j = 0; j < m->cols; j++)
        {
            double val = (custom_fabs(m->data[i][j]) < EPSILON) ? 0.0 : m->data[i][j];
            printf("%9.4f ", val);
        }
        printf("|\n");
    }
}

void clear_input_buffer(void)
{
    int c;
    while ((c = getchar()) != '\n' && c != EOF)
    {
        /* Discard remaining characters */
    }
}

int read_int(const char *prompt, int min, int max)
{
    int val = 0;
    while (true)
    {
        printf("%s", prompt);
        if (scanf("%d", &val) == 1 && val >= min && val <= max)
        {
            clear_input_buffer();
            return val;
        }
        printf("Invalid input. Enter an integer between %d and %d.\n", min, max);
        clear_input_buffer();
    }
}

double read_double(const char *prompt)
{
    double val = 0.0;
    while (true)
    {
        printf("%s", prompt);
        if (scanf("%lf", &val) == 1)
        {
            clear_input_buffer();
            return val;
        }
        printf("Invalid input. Enter a valid floating-point number.\n");
        clear_input_buffer();
    }
}

Matrix *input_matrix_from_user(const char *name)
{
    printf("\nConfiguring Matrix %s:\n", name);
    int r = read_int("  Rows (1-20): ", 1, MAX_WORKBENCH_DIM);
    int c = read_int("  Cols (1-20): ", 1, MAX_WORKBENCH_DIM);

    Matrix *m = create_matrix(r, c);
    if (!m)
    {
        printf("Memory allocation failed!\n");
        return NULL;
    }

    printf("Enter elements row by row:\n");
    for (int i = 0; i < r; i++)
    {
        for (int j = 0; j < c; j++)
        {
            char prompt[32];
            snprintf(prompt, sizeof(prompt), "  [%d][%d]: ", i, j);
            m->data[i][j] = read_double(prompt);
        }
    }
    return m;
}

/* --- Basic Matrix Operations --- */

Matrix *add_matrices(const Matrix *A, const Matrix *B, int sign)
{
    if (!A || !B || A->rows != B->rows || A->cols != B->cols)
        return NULL;
    Matrix *res = create_matrix(A->rows, A->cols);
    if (!res)
        return NULL;

    for (int i = 0; i < A->rows; i++)
    {
        for (int j = 0; j < A->cols; j++)
        {
            res->data[i][j] = A->data[i][j] + (sign * B->data[i][j]);
        }
    }
    return res;
}

Matrix *scalar_multiply(const Matrix *A, double scalar)
{
    if (!A)
        return NULL;
    Matrix *res = create_matrix(A->rows, A->cols);
    if (!res)
        return NULL;

    for (int i = 0; i < A->rows; i++)
    {
        for (int j = 0; j < A->cols; j++)
        {
            res->data[i][j] = A->data[i][j] * scalar;
        }
    }
    return res;
}

Matrix *multiply_matrices(const Matrix *A, const Matrix *B)
{
    if (!A || !B || A->cols != B->rows)
        return NULL;
    Matrix *res = create_matrix(A->rows, B->cols);
    if (!res)
        return NULL;

    for (int i = 0; i < A->rows; i++)
    {
        for (int k = 0; k < A->cols; k++)
        {
            double a_ik = A->data[i][k];
            for (int j = 0; j < B->cols; j++)
            {
                res->data[i][j] += a_ik * B->data[k][j];
            }
        }
    }
    return res;
}

Matrix *transpose_matrix(const Matrix *A)
{
    if (!A)
        return NULL;
    Matrix *res = create_matrix(A->cols, A->rows);
    if (!res)
        return NULL;

    for (int i = 0; i < A->rows; i++)
    {
        for (int j = 0; j < A->cols; j++)
        {
            res->data[j][i] = A->data[i][j];
        }
    }
    return res;
}

/* --- Advanced Linear Algebra Operations --- */

bool determinant(const Matrix *A, double *out_det)
{
    if (!A || A->rows != A->cols || !out_det)
        return false;
    int n = A->rows;
    Matrix *temp = clone_matrix(A);
    if (!temp)
        return false;

    double det = 1.0;

    for (int i = 0; i < n; i++)
    {
        int pivot = i;
        for (int j = i + 1; j < n; j++)
        {
            if (custom_fabs(temp->data[j][i]) > custom_fabs(temp->data[pivot][i]))
            {
                pivot = j;
            }
        }
        if (custom_fabs(temp->data[pivot][i]) < EPSILON)
        {
            free_matrix(temp);
            *out_det = 0.0;
            return true;
        }
        if (pivot != i)
        {
            double *swap = temp->data[i];
            temp->data[i] = temp->data[pivot];
            temp->data[pivot] = swap;
            det = -det;
        }
        det *= temp->data[i][i];
        for (int j = i + 1; j < n; j++)
        {
            double factor = temp->data[j][i] / temp->data[i][i];
            for (int k = i + 1; k < n; k++)
            {
                temp->data[j][k] -= factor * temp->data[i][k];
            }
        }
    }

    free_matrix(temp);
    *out_det = det;
    return true;
}

Matrix *inverse_matrix(const Matrix *A)
{
    if (!A || A->rows != A->cols)
        return NULL;
    int n = A->rows;
    Matrix *aug = create_matrix(n, 2 * n);
    if (!aug)
        return NULL;

    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < n; j++)
        {
            aug->data[i][j] = A->data[i][j];
        }
        aug->data[i][i + n] = 1.0;
    }

    /* Gauss-Jordan Elimination with Partial Pivoting */
    for (int i = 0; i < n; i++)
    {
        int pivot = i;
        for (int j = i + 1; j < n; j++)
        {
            if (custom_fabs(aug->data[j][i]) > custom_fabs(aug->data[pivot][i]))
            {
                pivot = j;
            }
        }
        if (custom_fabs(aug->data[pivot][i]) < EPSILON)
        {
            free_matrix(aug);
            return NULL; /* Singular matrix */
        }
        double *swap = aug->data[i];
        aug->data[i] = aug->data[pivot];
        aug->data[pivot] = swap;

        double diag = aug->data[i][i];
        for (int j = 0; j < 2 * n; j++)
        {
            aug->data[i][j] /= diag;
        }

        for (int j = 0; j < n; j++)
        {
            if (j != i)
            {
                double factor = aug->data[j][i];
                for (int k = 0; k < 2 * n; k++)
                {
                    aug->data[j][k] -= factor * aug->data[i][k];
                }
            }
        }
    }

    Matrix *inv = create_matrix(n, n);
    if (!inv)
    {
        free_matrix(aug);
        return NULL;
    }

    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < n; j++)
        {
            inv->data[i][j] = aug->data[i][j + n];
        }
    }
    free_matrix(aug);
    return inv;
}

Matrix *rref(const Matrix *A, int *rank_out)
{
    if (!A)
        return NULL;
    Matrix *res = clone_matrix(A);
    if (!res)
        return NULL;

    int lead = 0;
    int r = res->rows;
    int c = res->cols;
    int rank = 0;

    for (int row = 0; row < r; row++)
    {
        if (lead >= c)
            break;
        int i = row;
        while (custom_fabs(res->data[i][lead]) < EPSILON)
        {
            i++;
            if (i == r)
            {
                i = row;
                lead++;
                if (lead == c)
                    goto done;
            }
        }
        double *swap = res->data[i];
        res->data[i] = res->data[row];
        res->data[row] = swap;

        double lv = res->data[row][lead];
        for (int j = 0; j < c; j++)
        {
            res->data[row][j] /= lv;
        }

        for (int k = 0; k < r; k++)
        {
            if (k != row)
            {
                double factor = res->data[k][lead];
                for (int j = 0; j < c; j++)
                {
                    res->data[k][j] -= factor * res->data[row][j];
                }
            }
        }
        lead++;
        rank++;
    }

done:
    if (rank_out)
        *rank_out = rank;
    return res;
}

// Expected output:

/*
====================================================
   2D MATRIX & LINEAR ALGEBRA WORKBENCH (C11)
====================================================

--- WORKSPACE STATUS ---
Matrix A: Empty | Matrix B: Empty | Last Result: None

1.  Input/Overwrite Matrix A
...
Select operation: 1

Configuring Matrix A:
  Rows (1-20): 2
  Cols (1-20): 2
Enter elements row by row:
  [0][0]: 4
  [0][1]: 7
  [1][0]: 2
  [1][1]: 6

--- Matrix A (2x2) ---
|    4.0000    7.0000 |
|    2.0000    6.0000 |

Select operation: 9

Determinant det(A) = 10.000000 (Non-Singular / Invertible)

Select operation: 10

--- Result (A^-1) (2x2) ---
|    0.6000   -0.7000 |
|   -0.2000    0.4000 |

Select operation: 0
All heap matrices freed cleanly. Goodbye!
*/