// Program 087 — Run-Length Encoding (RLE) Compression & Decompression

#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <ctype.h>

#define INPUT_BUF_SIZE 256
#define MAX_RUN_LENGTH 100000U
#define MAX_DECOMPRESSED_LEN 1048576U

/* Function Prototypes */
bool read_line_safe(char *buf, size_t size);
size_t my_strlen(const char *s);
int my_strcmp(const char *s1, const char *s2);
char *rle_compress(const char *src);
char *rle_decompress(const char *src);

int main(void)
{
    char original[INPUT_BUF_SIZE];

    printf("Enter a non-digit string to compress (e.g., AAAABBBCCDAA):\n> ");
    if (!read_line_safe(original, sizeof(original)))
    {
        fprintf(stderr, "Error: Failed to read input.\n");
        return EXIT_FAILURE;
    }

    char *compressed = rle_compress(original);
    if (!compressed)
    {
        fprintf(stderr, "Error: Compression failed (input contains digits or allocation failed).\n");
        return EXIT_FAILURE;
    }

    char *decompressed = rle_decompress(compressed);
    if (!decompressed)
    {
        fprintf(stderr, "Error: Decompression failed (malformed stream or size limit exceeded).\n");
        free(compressed);
        return EXIT_FAILURE;
    }

    size_t orig_len = my_strlen(original);
    size_t comp_len = my_strlen(compressed);
    double savings = (orig_len > 0)
                         ? (1.0 - (double)comp_len / (double)orig_len) * 100.0
                         : 0.0;

    printf("\n--- RLE Codec Report ---\n");
    printf("Original     : \"%s\" (%zu bytes)\n", original, orig_len);
    printf("Compressed   : \"%s\" (%zu bytes)\n", compressed, comp_len);
    printf("Decompressed : \"%s\" (%zu bytes)\n", decompressed, my_strlen(decompressed));
    printf("Space Change : %+.1f%% (%s)\n",
           -savings, (comp_len <= orig_len) ? "Compressed" : "Expanded");
    printf("Integrity    : %s\n",
           (my_strcmp(original, decompressed) == 0) ? "PASSED (Lossless Match)" : "FAILED");

    free(compressed);
    free(decompressed);
    return EXIT_SUCCESS;
}

/* Reads a line safely via fgets, strips '\r'/'\n', and flushes excess stdin. */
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

    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF)
    {
        /* discard */
    }
    return true;
}

size_t my_strlen(const char *s)
{
    const char *p = s;
    while (*p != '\0')
    {
        p++;
    }
    return (size_t)(p - s);
}

int my_strcmp(const char *s1, const char *s2)
{
    while (*s1 != '\0' && (*s1 == *s2))
    {
        s1++;
        s2++;
    }
    return *(const unsigned char *)s1 - *(const unsigned char *)s2;
}

/*
 * Compresses src into <count><char> runs (e.g., "AAABB" -> "3A2B").
 * Rejects digits in src to prevent ambiguity with multi-digit run counts.
 * Caller owns returned heap pointer and must free() it.
 */
char *rle_compress(const char *src)
{
    if (!src)
    {
        return NULL;
    }

    size_t len = my_strlen(src);
    if (len == 0)
    {
        return (char *)calloc(1, sizeof(char));
    }

    /* Verify no raw digits exist before allocating */
    for (size_t i = 0; i < len; i++)
    {
        if (isdigit((unsigned char)src[i]))
        {
            return NULL;
        }
    }

    /* Worst-case expansion: every character has count 1 (2 bytes per char + '\0') */
    size_t cap = len * 2 + 1;
    char *dest = (char *)malloc(cap);
    if (!dest)
    {
        return NULL;
    }

    size_t dest_idx = 0;
    for (size_t i = 0; i < len; i++)
    {
        size_t count = 1;
        while (i + 1 < len && src[i] == src[i + 1])
        {
            count++;
            i++;
        }
        int written = snprintf(&dest[dest_idx], cap - dest_idx, "%zu%c", count, src[i]);
        if (written < 0 || (size_t)written >= cap - dest_idx)
        {
            free(dest);
            return NULL;
        }
        dest_idx += (size_t)written;
    }

    dest[dest_idx] = '\0';
    return dest;
}

/*
 * Two-Pass Lossless RLE Decompressor:
 * Pass 1 validates syntax and sums exact output size with overflow guards.
 * Pass 2 allocates exact heap buffer and expands runs.
 */
char *rle_decompress(const char *src)
{
    if (!src)
    {
        return NULL;
    }

    size_t len = my_strlen(src);
    if (len == 0)
    {
        return (char *)calloc(1, sizeof(char));
    }

    /* Pass 1: Validate syntax and compute exact required byte length */
    size_t out_len = 0;
    size_t i = 0;
    while (i < len)
    {
        size_t count = 0;
        size_t digits = 0;

        while (i < len && isdigit((unsigned char)src[i]))
        {
            size_t digit = (size_t)(src[i] - '0');
            if (count > (MAX_RUN_LENGTH - digit) / 10U)
            {
                return NULL; /* Run length exceeds safety cap */
            }
            count = count * 10U + digit;
            digits++;
            i++;
        }

        if (digits == 0 || count == 0 || i >= len)
        {
            return NULL; /* Missing count, zero run, or trailing count with no symbol */
        }

        if (out_len > MAX_DECOMPRESSED_LEN - count)
        {
            return NULL; /* Total output size exceeds safety cap */
        }
        out_len += count;
        i++; /* Advance past symbol */
    }

    /* Pass 2: Allocate exact output buffer and reconstruct */
    char *dest = (char *)malloc(out_len + 1);
    if (!dest)
    {
        return NULL;
    }

    size_t dest_idx = 0;
    i = 0;
    while (i < len)
    {
        size_t count = 0;
        while (i < len && isdigit((unsigned char)src[i]))
        {
            count = count * 10U + (size_t)(src[i] - '0');
            i++;
        }
        char symbol = src[i++];
        for (size_t c = 0; c < count; c++)
        {
            dest[dest_idx++] = symbol;
        }
    }

    dest[dest_idx] = '\0';
    return dest;
}

// Expected output:

/*
Enter a non-digit string to compress (e.g., AAAABBBCCDAA):
> WWWWWWWWWWWWBWWWWWWWWWWWWBBBWWWWWWWWWWWWWWWWWWWWWWWWB

--- RLE Codec Report ---
Original     : "WWWWWWWWWWWWBWWWWWWWWWWWWBBBWWWWWWWWWWWWWWWWWWWWWWWWB" (53 bytes)
Compressed   : "12W1B12W3B24W1B" (15 bytes)
Decompressed : "WWWWWWWWWWWWBWWWWWWWWWWWWBBBWWWWWWWWWWWWWWWWWWWWWWWWB" (53 bytes)
Space Change : -71.7% (Compressed)
Integrity    : PASSED (Lossless Match)
*/