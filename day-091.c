// Program 091 — Text File I/O & Unix wc Clone

#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <ctype.h>
#include <errno.h>
#include <string.h>

typedef struct
{
    unsigned long long lines;
    unsigned long long words;
    unsigned long long bytes;
} FileStats;

bool count_stream(FILE *fp, FileStats *out_stats)
{
    if (!fp || !out_stats)
    {
        return false;
    }

    *out_stats = (FileStats){0, 0, 0};
    bool in_word = false;
    int ch;

    while ((ch = fgetc(fp)) != EOF)
    {
        out_stats->bytes++;

        if (ch == '\n')
        {
            out_stats->lines++;
        }

        if (isspace((unsigned char)ch))
        {
            in_word = false;
        }
        else if (!in_word)
        {
            in_word = true;
            out_stats->words++;
        }
    }

    return !ferror(fp);
}

int main(int argc, char *argv[])
{
    int exit_status = EXIT_SUCCESS;

    if (argc == 1)
    {
        FileStats stats;
        if (!count_stream(stdin, &stats))
        {
            fprintf(stderr, "wc: stdin: %s\n", strerror(errno));
            return EXIT_FAILURE;
        }
        printf("%8llu %8llu %8llu\n", stats.lines, stats.words, stats.bytes);
        return EXIT_SUCCESS;
    }

    FileStats total_stats = {0, 0, 0};

    for (int i = 1; i < argc; i++)
    {
        FILE *fp = fopen(argv[i], "rb");
        if (!fp)
        {
            fprintf(stderr, "wc: %s: %s\n", argv[i], strerror(errno));
            exit_status = EXIT_FAILURE;
            continue;
        }

        FileStats stats;
        if (!count_stream(fp, &stats))
        {
            fprintf(stderr, "wc: %s: %s\n", argv[i], strerror(errno));
            exit_status = EXIT_FAILURE;
            fclose(fp);
            continue;
        }

        fclose(fp);

        printf("%8llu %8llu %8llu %s\n", stats.lines, stats.words, stats.bytes, argv[i]);

        total_stats.lines += stats.lines;
        total_stats.words += stats.words;
        total_stats.bytes += stats.bytes;
    }

    if (argc > 2)
    {
        printf("%8llu %8llu %8llu total\n", total_stats.lines, total_stats.words, total_stats.bytes);
    }

    return exit_status;
}