// Program 086 — Full String Reversal & In-Place Word-Order Reversal

#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <ctype.h>

#define INPUT_BUF_SIZE 256

/* Function Prototypes */
bool read_line_safe(char *buf, size_t size);
size_t my_strlen(const char *s);
size_t my_strlcpy(char *restrict dst, const char *restrict src, size_t dstsize);
void reverse_range(char *s, size_t left, size_t right);
void reverse_full_string(char *s);
void reverse_words_in_place(char *s);

int main(void)
{
    char raw[INPUT_BUF_SIZE];
    char work_full[INPUT_BUF_SIZE];
    char work_words[INPUT_BUF_SIZE];

    printf("Enter a sentence or phrase:\n> ");
    if (!read_line_safe(raw, sizeof(raw)))
    {
        fprintf(stderr, "Error: Failed to read input.\n");
        return EXIT_FAILURE;
    }

    printf("\nOriginal String        : \"%s\" (len = %zu)\n", raw, my_strlen(raw));

    /* 1. Full Character-Level Reversal */
    my_strlcpy(work_full, raw, sizeof(work_full));
    reverse_full_string(work_full);
    printf("Full Char Reversal     : \"%s\"\n", work_full);

    /* 2. In-Place Word-Order Reversal (Two-Step Involution) */
    my_strlcpy(work_words, raw, sizeof(work_words));
    reverse_words_in_place(work_words);
    printf("Word-Order Reversal    : \"%s\"\n", work_words);

    /* 3. Second Pass Verification (Restores Original Order) */
    reverse_words_in_place(work_words);
    printf("Second Pass (Restored) : \"%s\"\n", work_words);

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

/* Reverses inclusive character slice s[left .. right] in-place. */
void reverse_range(char *s, size_t left, size_t right)
{
    while (left < right)
    {
        char tmp = s[left];
        s[left] = s[right];
        s[right] = tmp;
        left++;
        right--;
    }
}

/* Reverses the entire null-terminated string in O(N) time and O(1) space. */
void reverse_full_string(char *s)
{
    if (!s)
    {
        return;
    }
    size_t len = my_strlen(s);
    if (len > 1)
    {
        reverse_range(s, 0, len - 1);
    }
}

/*
 * Reverses word order in-place in O(N) time and O(1) auxiliary space:
 * Step 1: Reverse entire buffer. Step 2: Reverse each non-whitespace word span.
 */
void reverse_words_in_place(char *s)
{
    if (!s)
    {
        return;
    }
    size_t len = my_strlen(s);
    if (len <= 1)
    {
        return;
    }

    reverse_range(s, 0, len - 1);

    size_t i = 0;
    while (i < len)
    {
        while (i < len && isspace((unsigned char)s[i]))
        {
            i++;
        }
        if (i >= len)
        {
            break;
        }
        size_t start = i;
        while (i < len && !isspace((unsigned char)s[i]))
        {
            i++;
        }
        reverse_range(s, start, i - 1);
    }
}

// Expected output:

/*
Enter a sentence or phrase:
> c makes pointers fun

Original String        : "c makes pointers fun" (len = 20)
Full Char Reversal     : "nuf sretniop sekam c"
Word-Order Reversal    : "fun pointers makes c"
Second Pass (Restored) : "c makes pointers fun"
*/