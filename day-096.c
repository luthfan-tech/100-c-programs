// Program 096 — Portable Hexdump Utility (Binary File Inspector)

#include <ctype.h>
#include <errno.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BYTES_PER_LINE 16

static void print_usage(const char *prog)
{
    fprintf(stderr, "Usage: %s [-s offset] [-n length] [file]\n", prog);
    fprintf(stderr, "  -s offset   Skip 'offset' bytes from the beginning\n");
    fprintf(stderr, "  -n length   Read at most 'length' bytes\n");
}

static int parse_size(const char *str, uint64_t *out)
{
    char *end = NULL;
    errno = 0;
    unsigned long long val = strtoull(str, &end, 0); /* Supports decimal, 0x hex, 0 octal */
    if (errno != 0 || end == str || *end != '\0')
    {
        return -1;
    }
    *out = (uint64_t)val;
    return 0;
}

static void print_line(uint64_t offset, const unsigned char *buf, size_t len)
{
    /* 1. Print 64-bit hex offset */
    printf("%08llx  ", (unsigned long long)offset);

    /* 2. Print hex bytes in two groups of 8 */
    for (size_t i = 0; i < BYTES_PER_LINE; i++)
    {
        if (i < len)
        {
            printf("%02x ", buf[i]);
        }
        else
        {
            printf("   ");
        }
        if (i == 7)
        {
            putchar(' ');
        }
    }

    /* 3. Print printable ASCII representation */
    printf(" |");
    for (size_t i = 0; i < len; i++)
    {
        putchar(isprint(buf[i]) ? buf[i] : '.');
    }
    printf("|\n");
}

static int skip_bytes(FILE *fp, uint64_t skip)
{
    if (skip == 0)
        return 0;

    /* Try fast seek first (works on regular files) */
#if defined(_WIN32)
    if (_fseeki64(fp, (int64_t)skip, SEEK_SET) == 0)
        return 0;
#else
    if (fseeko(fp, (off_t)skip, SEEK_SET) == 0)
        return 0;
#endif

    /* Fallback to buffered reading for pipes/stdin where seeking fails */
    unsigned char discard[4096];
    uint64_t remaining = skip;
    while (remaining > 0)
    {
        size_t to_read = remaining < sizeof(discard) ? (size_t)remaining : sizeof(discard);
        size_t n = fread(discard, 1, to_read, fp);
        if (n == 0)
        {
            return ferror(fp) ? -1 : 0; /* EOF reached before skip completed */
        }
        remaining -= n;
    }
    return 0;
}

int main(int argc, char *argv[])
{
    uint64_t skip = 0;
    uint64_t max_len = UINT64_MAX;
    const char *filename = NULL;

    /* Portable argument parser (avoids POSIX-only getopt) */
    for (int i = 1; i < argc; i++)
    {
        if (strcmp(argv[i], "-h") == 0 || strcmp(argv[i], "--help") == 0)
        {
            print_usage(argv[0]);
            return EXIT_SUCCESS;
        }
        else if (strcmp(argv[i], "-s") == 0)
        {
            if (++i >= argc || parse_size(argv[i], &skip) != 0)
            {
                fprintf(stderr, "Error: invalid offset for -s\n");
                return EXIT_FAILURE;
            }
        }
        else if (strcmp(argv[i], "-n") == 0)
        {
            if (++i >= argc || parse_size(argv[i], &max_len) != 0)
            {
                fprintf(stderr, "Error: invalid length for -n\n");
                return EXIT_FAILURE;
            }
        }
        else if (argv[i][0] == '-' && argv[i][1] != '\0')
        {
            fprintf(stderr, "Error: unknown option '%s'\n", argv[i]);
            print_usage(argv[0]);
            return EXIT_FAILURE;
        }
        else
        {
            if (filename != NULL)
            {
                fprintf(stderr, "Error: multiple input files not supported\n");
                return EXIT_FAILURE;
            }
            filename = argv[i];
        }
    }

    FILE *fp = stdin;
    if (filename != NULL && strcmp(filename, "-") != 0)
    {
        fp = fopen(filename, "rb");
        if (!fp)
        {
            perror(filename);
            return EXIT_FAILURE;
        }
    }

    if (skip_bytes(fp, skip) != 0)
    {
        perror("Error skipping input");
        if (fp != stdin)
            fclose(fp);
        return EXIT_FAILURE;
    }

    unsigned char buf[BYTES_PER_LINE];
    uint64_t offset = skip;
    uint64_t total_read = 0;

    while (total_read < max_len)
    {
        size_t to_read = BYTES_PER_LINE;
        if (max_len - total_read < BYTES_PER_LINE)
        {
            to_read = (size_t)(max_len - total_read);
        }

        size_t n = fread(buf, 1, to_read, fp);
        if (n > 0)
        {
            print_line(offset, buf, n);
            offset += n;
            total_read += n;
        }
        if (n < to_read)
        {
            if (ferror(fp))
            {
                perror("Read error");
                if (fp != stdin)
                    fclose(fp);
                return EXIT_FAILURE;
            }
            break; /* Reached EOF */
        }
    }

    /* Print final byte offset */
    printf("%08llx\n", (unsigned long long)offset);

    if (fp != stdin)
    {
        fclose(fp);
    }
    return EXIT_SUCCESS;
}