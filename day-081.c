// Safe String I/O, Manual <string.h> Primitives, and Character Telemetry

#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <ctype.h>

#define INPUT_BUF_SIZE 128
#define PREVIEW_BUF_SIZE 16

typedef struct
{
    size_t total;
    size_t uppercase;
    size_t lowercase;
    size_t digits;
    size_t whitespace;
    size_t punctuation;
    size_t other;
} CharTelemetry;

/* Function Prototypes */
bool read_line_safe(char *buf, size_t size);
size_t my_strlen(const char *s);
size_t my_strlcpy(char *restrict dst, const char *restrict src, size_t dstsize);
int my_strcmp(const char *s1, const char *s2);
CharTelemetry analyze_string(const char *s);

int main(void)
{
    char primary[INPUT_BUF_SIZE];
    char secondary[INPUT_BUF_SIZE];
    char preview[PREVIEW_BUF_SIZE];

    printf("Enter primary string (max %d chars): ", INPUT_BUF_SIZE - 1);
    if (!read_line_safe(primary, sizeof(primary)))
    {
        fprintf(stderr, "Error: Failed to read primary input.\n");
        return EXIT_FAILURE;
    }

    /* 1. Bounded Copy & Truncation Detection */
    size_t needed = my_strlcpy(preview, primary, sizeof(preview));
    printf("\n--- Bounded Copy (my_strlcpy into %zu-byte buffer) ---\n", sizeof(preview));
    printf("Copied Text : \"%s\" (len = %zu)\n", preview, my_strlen(preview));
    if (needed >= sizeof(preview))
    {
        printf("Status      : Truncated (needed %zu bytes including '\\0')\n", needed + 1);
    }
    else
    {
        printf("Status      : Fit completely without truncation\n");
    }

    /* 2. Character Class Telemetry */
    CharTelemetry stats = analyze_string(primary);
    printf("\n--- Character Class Telemetry ---\n");
    printf("Total Length : %zu\n", stats.total);
    printf("Uppercase    : %zu\n", stats.uppercase);
    printf("Lowercase    : %zu\n", stats.lowercase);
    printf("Digits       : %zu\n", stats.digits);
    printf("Whitespace   : %zu\n", stats.whitespace);
    printf("Punctuation  : %zu\n", stats.punctuation);
    printf("Other        : %zu\n", stats.other);

    /* 3. Lexicographical Comparison (my_strcmp) */
    printf("\nEnter a second string to compare against primary: ");
    if (!read_line_safe(secondary, sizeof(secondary)))
    {
        fprintf(stderr, "Error: Failed to read comparison string.\n");
        return EXIT_FAILURE;
    }

    int cmp = my_strcmp(primary, secondary);
    printf("\n--- Lexicographical Comparison (my_strcmp) ---\n");
    if (cmp == 0)
    {
        printf("Result: \"%s\" == \"%s\" (Equal, cmp = 0)\n", primary, secondary);
    }
    else if (cmp < 0)
    {
        printf("Result: \"%s\" < \"%s\" (Primary comes first, cmp = %d)\n", primary, secondary, cmp);
    }
    else
    {
        printf("Result: \"%s\" > \"%s\" (Secondary comes first, cmp = %d)\n", primary, secondary, cmp);
    }

    return EXIT_SUCCESS;
}

/*
 * Reads a line safely via fgets, strips trailing '\r' / '\n',
 * and flushes remaining stdin characters if input exceeded buffer size.
 */
bool read_line_safe(char *buf, size_t size)
{
    if (buf == NULL || size == 0)
    {
        return false;
    }

    if (fgets(buf, (int)size, stdin) == NULL)
    {
        buf[0] = '\0';
        return false;
    }

    size_t i = 0;
    while (buf[i] != '\0')
    {
        if (buf[i] == '\n' || buf[i] == '\r')
        {
            buf[i] = '\0';
            return true;
        }
        i++;
    }

    /* Input filled buffer before newline; discard remaining characters on line */
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF)
    {
        /* discard */
    }
    return true;
}

/* Computes string length via pointer difference in O(N) time. */
size_t my_strlen(const char *s)
{
    const char *p = s;
    while (*p != '\0')
    {
        p++;
    }
    return (size_t)(p - s);
}

/*
 * BSD-style bounded copy: copies at most (dstsize - 1) chars, always
 * null-terminates if dstsize > 0, and returns total length of src.
 */
size_t my_strlcpy(char *restrict dst, const char *restrict src, size_t dstsize)
{
    size_t src_len = my_strlen(src);
    if (dstsize == 0)
    {
        return src_len;
    }

    size_t i = 0;
    while (i < dstsize - 1 && src[i] != '\0')
    {
        dst[i] = src[i];
        i++;
    }
    dst[i] = '\0';
    return src_len;
}

/* Compares two null-terminated strings using unsigned byte ordering. */
int my_strcmp(const char *s1, const char *s2)
{
    while (*s1 != '\0' && (*s1 == *s2))
    {
        s1++;
        s2++;
    }
    return *(const unsigned char *)s1 - *(const unsigned char *)s2;
}

/* Classifies every byte in s using (unsigned char) casts for <ctype.h> safety. */
CharTelemetry analyze_string(const char *s)
{
    CharTelemetry stats = {0};

    for (size_t i = 0; s[i] != '\0'; i++)
    {
        unsigned char uc = (unsigned char)s[i];
        stats.total++;

        if (isupper(uc))
            stats.uppercase++;
        else if (islower(uc))
            stats.lowercase++;
        else if (isdigit(uc))
            stats.digits++;
        else if (isspace(uc))
            stats.whitespace++;
        else if (ispunct(uc))
            stats.punctuation++;
        else
            stats.other++;
    }

    return stats;
}

// Expected output:

/*
Enter primary string (max 127 chars): C11 Systems Programming 2026!

--- Bounded Copy (my_strlcpy into 16-byte buffer) ---
Copied Text : "C11 Systems Pro" (len = 15)
Status      : Truncated (needed 30 bytes including '\0')

--- Character Class Telemetry ---
Total Length : 29
Uppercase    : 3
Lowercase    : 18
Digits       : 6
Whitespace   : 3
Punctuation  : 1
Other        : 0

Enter a second string to compare against primary: C11 Systems Programming 2026!

--- Lexicographical Comparison (my_strcmp) ---
Result: "C11 Systems Programming 2026!" == "C11 Systems Programming 2026!" (Equal, cmp = 0)
*/