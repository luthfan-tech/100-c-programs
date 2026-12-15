// Program 088 — Manual String-to-Integer (strtoll) & Integer-to-String (lltoa) Conversion

#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <ctype.h>
#include <errno.h>
#include <limits.h>

#define INPUT_BUF_SIZE 128
#define NUM_STR_BUF_SIZE 80

/* Function Prototypes */
bool read_line_safe(char *buf, size_t size);
void reverse_range(char *s, size_t left, size_t right);
long long my_strtoll(const char *str, char **endptr, int base);
bool my_ll_to_str(long long val, int base, char *restrict dst, size_t dst_size);

int main(void)
{
    char input[INPUT_BUF_SIZE];
    int base = 10;

    printf("Enter an integer string (supports +, -, 0x hex, 0 octal, etc.):\n> ");
    if (!read_line_safe(input, sizeof(input)))
    {
        fprintf(stderr, "Error: Failed to read numeric string.\n");
        return EXIT_FAILURE;
    }

    printf("Enter input base (0 for auto-detect, or 2 to 36): ");
    if (scanf("%d", &base) != 1)
    {
        fprintf(stderr, "Error: Invalid base input.\n");
        return EXIT_FAILURE;
    }

    /* 1. String -> 64-bit Integer (my_strtoll) */
    errno = 0;
    char *endptr = NULL;
    long long parsed = my_strtoll(input, &endptr, base);

    printf("\n--- String-to-Integer Parse Report (my_strtoll) ---\n");
    if (errno == EINVAL)
    {
        fprintf(stderr, "Status : Error - Invalid base (%d). Must be 0 or 2..36.\n", base);
        return EXIT_FAILURE;
    }

    if (endptr == input)
    {
        printf("Status : No valid digits found in \"%s\"\n", input);
        return EXIT_FAILURE;
    }

    if (errno == ERANGE)
    {
        printf("Status : Overflow/Underflow clamped to %lld (ERANGE)\n", parsed);
    }
    else
    {
        printf("Status : Parsed cleanly -> %lld\n", parsed);
    }

    if (*endptr != '\0')
    {
        printf("Trailing Unparsed Text: \"%s\" (at offset %td)\n", endptr, endptr - input);
    }

    /* 2. 64-bit Integer -> Multi-Base Strings (my_ll_to_str) */
    char bin_buf[NUM_STR_BUF_SIZE];
    char oct_buf[NUM_STR_BUF_SIZE];
    char dec_buf[NUM_STR_BUF_SIZE];
    char hex_buf[NUM_STR_BUF_SIZE];

    my_ll_to_str(parsed, 2, bin_buf, sizeof(bin_buf));
    my_ll_to_str(parsed, 8, oct_buf, sizeof(oct_buf));
    my_ll_to_str(parsed, 10, dec_buf, sizeof(dec_buf));
    my_ll_to_str(parsed, 16, hex_buf, sizeof(hex_buf));

    printf("\n--- Multi-Base String Formatting (my_ll_to_str) ---\n");
    printf("Decimal (Base 10) : %s\n", dec_buf);
    printf("Hex     (Base 16) : %s\n", hex_buf);
    printf("Octal   (Base  8) : %s\n", oct_buf);
    printf("Binary  (Base  2) : %s\n", bin_buf);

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

/*
 * Standard-conforming strtoll implementation with base 0 auto-detection,
 * endptr backtracking, and pre-multiplication overflow cutoffs.
 */
long long my_strtoll(const char *str, char **endptr, int base)
{
    if (!str)
    {
        if (endptr)
            *endptr = NULL;
        errno = EINVAL;
        return 0;
    }

    const char *p = str;

    /* 1. Skip leading whitespace */
    while (isspace((unsigned char)*p))
    {
        p++;
    }

    /* 2. Parse optional sign */
    bool negative = false;
    if (*p == '-')
    {
        negative = true;
        p++;
    }
    else if (*p == '+')
    {
        p++;
    }

    /* 3. Validate base or auto-detect when base == 0 */
    if (base != 0 && (base < 2 || base > 36))
    {
        errno = EINVAL;
        if (endptr)
            *endptr = (char *)str;
        return 0;
    }

    bool had_leading_zero = false;
    const char *after_zero = NULL;

    if (base == 0)
    {
        if (*p == '0')
        {
            had_leading_zero = true;
            after_zero = p + 1;
            if ((p[1] == 'x' || p[1] == 'X'))
            {
                base = 16;
                p += 2;
            }
            else
            {
                base = 8;
                p++;
            }
        }
        else
        {
            base = 10;
        }
    }
    else if (base == 16 && *p == '0' && (p[1] == 'x' || p[1] == 'X'))
    {
        had_leading_zero = true;
        after_zero = p + 1;
        p += 2;
    }

    /* 4. Precompute unsigned overflow cutoffs */
    unsigned long long cutoff = negative ? (0ULL - (unsigned long long)LLONG_MIN)
                                         : (unsigned long long)LLONG_MAX;
    unsigned long long cutlim = cutoff % (unsigned long long)base;
    cutoff /= (unsigned long long)base;

    unsigned long long acc = 0;
    bool any_digits = false;
    bool overflow = false;

    /* 5. Accumulate digits */
    while (*p != '\0')
    {
        int digit = -1;
        if (isdigit((unsigned char)*p))
        {
            digit = *p - '0';
        }
        else if (isalpha((unsigned char)*p))
        {
            digit = tolower((unsigned char)*p) - 'a' + 10;
        }
        else
        {
            break;
        }

        if (digit >= base)
        {
            break;
        }

        any_digits = true;
        if (overflow || acc > cutoff || (acc == cutoff && (unsigned long long)digit > cutlim))
        {
            overflow = true;
        }
        else
        {
            acc = acc * (unsigned long long)base + (unsigned long long)digit;
        }
        p++;
    }

    /* 6. Set endptr (handles "0x" with no hex digits as valid '0' ending at 'x') */
    if (endptr)
    {
        if (any_digits)
        {
            *endptr = (char *)p;
        }
        else if (had_leading_zero)
        {
            *endptr = (char *)after_zero;
        }
        else
        {
            *endptr = (char *)str;
        }
    }

    /* 7. Return clamped result on overflow or safely signed value */
    if (overflow)
    {
        errno = ERANGE;
        return negative ? LLONG_MIN : LLONG_MAX;
    }

    if (negative)
    {
        if (acc == (0ULL - (unsigned long long)LLONG_MIN))
        {
            return LLONG_MIN;
        }
        return -(long long)acc;
    }
    return (long long)acc;
}

/*
 * Formats a 64-bit signed integer into dst in the given base (2..36).
 * Uses unsigned magnitude to handle LLONG_MIN without signed overflow.
 */
bool my_ll_to_str(long long val, int base, char *restrict dst, size_t dst_size)
{
    static const char digits[] = "0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZ";

    if (!dst || dst_size == 0 || base < 2 || base > 36)
    {
        if (dst && dst_size > 0)
            dst[0] = '\0';
        return false;
    }

    bool negative = (val < 0);
    unsigned long long mag = negative ? (0ULL - (unsigned long long)val)
                                      : (unsigned long long)val;

    size_t idx = 0;
    size_t max_chars = dst_size - 1;

    do
    {
        if (idx >= max_chars)
        {
            dst[idx] = '\0';
            return false;
        }
        dst[idx++] = digits[mag % (unsigned long long)base];
        mag /= (unsigned long long)base;
    } while (mag > 0);

    if (negative)
    {
        if (idx >= max_chars)
        {
            dst[idx] = '\0';
            return false;
        }
        dst[idx++] = '-';
    }

    dst[idx] = '\0';
    if (idx > 1)
    {
        reverse_range(dst, 0, idx - 1);
    }
    return true;
}

// Expected output:

/*
Enter an integer string (supports +, -, 0x hex, 0 octal, etc.):
>   -0x1A4_units
Enter input base (0 for auto-detect, or 2 to 36): 0

--- String-to-Integer Parse Report (my_strtoll) ---
Status : Parsed cleanly -> -420
Trailing Unparsed Text: "_units" (at offset 7)

--- Multi-Base String Formatting (my_ll_to_str) ---
Decimal (Base 10) : -420
Hex     (Base 16) : -1A4
Octal   (Base  8) : -644
Binary  (Base  2) : -110100100
*/