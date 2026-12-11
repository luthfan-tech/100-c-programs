// Program 084 — Manual Substring Search (strstr) and Bounded Find-and-Replace

#include <stdio.h>
#include <stdlib.h>
#include <stddef.h>
#include <stdbool.h>

#define INPUT_BUF_SIZE 256
#define OUTPUT_BUF_SIZE 512
#define PREVIEW_BUF_SIZE 24

/* Function Prototypes */
bool read_line_safe(char *buf, size_t size);
size_t my_strlen(const char *s);
char *my_strstr(const char *haystack, const char *needle);
size_t print_all_occurrences(const char *haystack, const char *needle);
bool bounded_replace_all(const char *src, const char *old_sub, const char *new_sub,
                         char *restrict dest, size_t dest_size, size_t *out_replacements);

int main(void)
{
    char haystack[INPUT_BUF_SIZE];
    char needle[INPUT_BUF_SIZE];
    char replacement[INPUT_BUF_SIZE];
    char full_result[OUTPUT_BUF_SIZE];
    char preview_result[PREVIEW_BUF_SIZE];

    printf("Enter source text (haystack) : ");
    if (!read_line_safe(haystack, sizeof(haystack)))
    {
        fprintf(stderr, "Error: Failed to read source text.\n");
        return EXIT_FAILURE;
    }

    printf("Enter search pattern (needle): ");
    if (!read_line_safe(needle, sizeof(needle)))
    {
        fprintf(stderr, "Error: Failed to read search pattern.\n");
        return EXIT_FAILURE;
    }

    printf("Enter replacement substring  : ");
    if (!read_line_safe(replacement, sizeof(replacement)))
    {
        fprintf(stderr, "Error: Failed to read replacement substring.\n");
        return EXIT_FAILURE;
    }

    /* 1. All-Occurrences Pattern Scan (Overlapping-Aware) */
    printf("\n--- Pattern Match Scan (my_strstr) ---\n");
    size_t match_count = print_all_occurrences(haystack, needle);
    printf("Total matching positions: %zu\n", match_count);

    /* 2. Full-Capacity Bounded Replace */
    size_t replaced_full = 0;
    bool ok_full = bounded_replace_all(haystack, needle, replacement,
                                       full_result, sizeof(full_result), &replaced_full);

    printf("\n--- Bounded Find-and-Replace (%zu-byte buffer) ---\n", sizeof(full_result));
    printf("Result       : \"%s\"\n", full_result);
    printf("Replacements : %zu | Status: %s\n",
           replaced_full, ok_full ? "Complete" : "Truncated");

    /* 3. Tight-Capacity Truncation Demonstration */
    size_t replaced_preview = 0;
    bool ok_preview = bounded_replace_all(haystack, needle, replacement,
                                          preview_result, sizeof(preview_result), &replaced_preview);

    printf("\n--- Tight-Buffer Safety Check (%zu-byte buffer) ---\n", sizeof(preview_result));
    printf("Result       : \"%s\" (len = %zu)\n", preview_result, my_strlen(preview_result));
    printf("Replacements : %zu | Status: %s\n",
           replaced_preview, ok_preview ? "Complete" : "Truncated");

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
    size_t len = 0;
    while (s[len] != '\0')
    {
        len++;
    }
    return len;
}

/*
 * Sliding-window substring search matching standard C strstr behavior.
 * Returns pointer to first occurrence of needle in haystack, or NULL if absent.
 */
char *my_strstr(const char *haystack, const char *needle)
{
    if (!haystack || !needle)
    {
        return NULL;
    }
    if (*needle == '\0')
    {
        return (char *)haystack;
    }

    for (; *haystack != '\0'; haystack++)
    {
        const char *h = haystack;
        const char *n = needle;

        while (*h != '\0' && *n != '\0' && *h == *n)
        {
            h++;
            n++;
        }

        if (*n == '\0')
        {
            return (char *)haystack;
        }
    }

    return NULL;
}

/* Finds and prints all starting indices of needle in haystack (including overlaps). */
size_t print_all_occurrences(const char *haystack, const char *needle)
{
    if (!haystack || !needle || *needle == '\0')
    {
        printf("Indices: (empty search pattern skipped)\n");
        return 0;
    }

    size_t count = 0;
    const char *cursor = haystack;
    printf("Indices: ");

    while (*cursor != '\0')
    {
        char *match = my_strstr(cursor, needle);
        if (!match)
        {
            break;
        }
        printf("%s%td", (count > 0) ? ", " : "", match - haystack);
        count++;
        cursor = match + 1; /* Advance by 1 to catch overlapping occurrences */
    }

    if (count == 0)
    {
        printf("None");
    }
    printf("\n");
    return count;
}

/*
 * Safely replaces all non-overlapping occurrences of old_sub with new_sub into dest.
 * Always null-terminates dest when dest_size > 0. Returns true if output fit completely.
 */
bool bounded_replace_all(const char *src, const char *old_sub, const char *new_sub,
                         char *restrict dest, size_t dest_size, size_t *out_replacements)
{
    if (!src || !old_sub || !new_sub || !dest || dest_size == 0)
    {
        if (out_replacements)
            *out_replacements = 0;
        return false;
    }

    size_t old_len = my_strlen(old_sub);
    size_t new_len = my_strlen(new_sub);
    size_t out_idx = 0;
    size_t max_chars = dest_size - 1;
    size_t count = 0;
    bool truncated = false;

    if (old_len == 0)
    {
        while (*src != '\0' && out_idx < max_chars)
        {
            dest[out_idx++] = *src++;
        }
        dest[out_idx] = '\0';
        if (out_replacements)
            *out_replacements = 0;
        return (*src == '\0');
    }

    while (*src != '\0')
    {
        char *match = my_strstr(src, old_sub);

        if (match != NULL)
        {
            while (src < match)
            {
                if (out_idx >= max_chars)
                {
                    truncated = true;
                    goto finish;
                }
                dest[out_idx++] = *src++;
            }

            for (size_t i = 0; i < new_len; i++)
            {
                if (out_idx >= max_chars)
                {
                    truncated = true;
                    goto finish;
                }
                dest[out_idx++] = new_sub[i];
            }

            count++;
            src += old_len;
        }
        else
        {
            while (*src != '\0')
            {
                if (out_idx >= max_chars)
                {
                    truncated = true;
                    goto finish;
                }
                dest[out_idx++] = *src++;
            }
        }
    }

finish:
    dest[out_idx] = '\0';
    if (out_replacements)
    {
        *out_replacements = count;
    }
    return !truncated;
}

// Expected output:

/*
Enter source text (haystack) : banana bandanas
Enter search pattern (needle): ana
Enter replacement substring  : XYZ

--- Pattern Match Scan (my_strstr) ---
Indices: 1, 3, 11
Total matching positions: 3

--- Bounded Find-and-Replace (512-byte buffer) ---
Result       : "bXYZna bandXYZs"
Replacements : 2 | Status: Complete

--- Tight-Buffer Safety Check (24-byte buffer) ---
Result       : "bXYZna bandXYZs" (len = 15)
Replacements : 2 | Status: Complete
*/