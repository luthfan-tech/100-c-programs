// Program 082 — In-Place ASCII Case Conversion & Whitespace Normalization

#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <ctype.h>

#define INPUT_BUF_SIZE 256

/* Function Prototypes */
bool read_line_safe(char *buf, size_t size);
size_t my_strlen(const char *s);
size_t my_strlcpy(char *restrict dst, const char *restrict src, size_t dstsize);
void to_uppercase_ascii(char *str);
void to_lowercase_ascii(char *str);
size_t normalize_whitespace(char *str);

int main(void)
{
    char raw[INPUT_BUF_SIZE];
    char work[INPUT_BUF_SIZE];

    printf("Enter a string with mixed case and extra spaces:\n> ");
    if (!read_line_safe(raw, sizeof(raw)))
    {
        fprintf(stderr, "Error: Failed to read input.\n");
        return EXIT_FAILURE;
    }

    size_t orig_len = my_strlen(raw);
    printf("\nOriginal   (len = %zu): \"%s\"\n", orig_len, raw);

    /* 1. Pure ASCII Uppercase */
    my_strlcpy(work, raw, sizeof(work));
    to_uppercase_ascii(work);
    printf("Uppercase  (len = %zu): \"%s\"\n", my_strlen(work), work);

    /* 2. Pure ASCII Lowercase */
    my_strlcpy(work, raw, sizeof(work));
    to_lowercase_ascii(work);
    printf("Lowercase  (len = %zu): \"%s\"\n", my_strlen(work), work);

    /* 3. Single-Pass Whitespace Normalization + Lowercase */
    my_strlcpy(work, raw, sizeof(work));
    size_t norm_len = normalize_whitespace(work);
    to_lowercase_ascii(work);
    printf("Normalized (len = %zu): \"%s\" (stripped %zu whitespace byte(s))\n",
           norm_len, work, orig_len - norm_len);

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

/* Converts ASCII 'a'-'z' to 'A'-'Z' in-place by clearing bit 5 (0x20). */
void to_uppercase_ascii(char *str)
{
    if (!str)
        return;
    for (size_t i = 0; str[i] != '\0'; i++)
    {
        if (str[i] >= 'a' && str[i] <= 'z')
        {
            str[i] = (char)((unsigned char)str[i] & ~0x20U);
        }
    }
}

/* Converts ASCII 'A'-'Z' to 'a'-'z' in-place by setting bit 5 (0x20). */
void to_lowercase_ascii(char *str)
{
    if (!str)
        return;
    for (size_t i = 0; str[i] != '\0'; i++)
    {
        if (str[i] >= 'A' && str[i] <= 'Z')
        {
            str[i] = (char)((unsigned char)str[i] | 0x20U);
        }
    }
}

/*
 * Trims leading/trailing whitespace and collapses internal whitespace runs
 * into a single ' ' in O(N) time and O(1) space. Returns new string length.
 */
size_t normalize_whitespace(char *str)
{
    if (!str)
        return 0;

    char *read = str;
    char *write = str;
    bool in_space = true; /* Starts true to skip leading whitespace automatically */

    while (*read != '\0')
    {
        unsigned char c = (unsigned char)*read;
        if (isspace(c))
        {
            if (!in_space)
            {
                *write++ = ' ';
                in_space = true;
            }
        }
        else
        {
            *write++ = *read;
            in_space = false;
        }
        read++;
    }

    if (write > str && *(write - 1) == ' ')
    {
        write--;
    }

    *write = '\0';
    return (size_t)(write - str);
}

// Expected output:

/*
Enter a string with mixed case and extra spaces:
>    	HeLLo,     WoRLD!

Original   (len = 24): "   	HeLLo,     WoRLD!  	 "
Uppercase  (len = 24): "   	HELLO,     WORLD!  	 "
Lowercase  (len = 24): "   	hello,     world!  	 "
Normalized (len = 13): "hello, world!" (stripped 11 whitespace byte(s))
*/