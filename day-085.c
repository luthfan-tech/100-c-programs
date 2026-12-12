// Program 085 — Word Counter, Longest/Shortest Extractor & Zero-Copy Tokenizer

#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <stdbool.h>
#include <stddef.h>

#define INPUT_BUF_SIZE 256

/* Non-owning slice referencing a span inside an existing buffer */
typedef struct
{
    const char *ptr;
    size_t len;
} StringView;

typedef struct
{
    size_t word_count;
    size_t total_word_chars;
    StringView longest;
    StringView shortest;
} TextStats;

/* Function Prototypes */
bool read_line_safe(char *buf, size_t size);
bool char_in_set(char c, const char *set);
bool is_delimiter(char c, const char *custom_delims);
bool next_token(const char **cursor, const char *custom_delims, StringView *token);
TextStats analyze_text(const char *text, const char *custom_delims);

int main(void)
{
    char input[INPUT_BUF_SIZE];

    printf("Enter a sentence or delimited text:\n> ");
    if (!read_line_safe(input, sizeof(input)))
    {
        fprintf(stderr, "Error: Failed to read input.\n");
        return EXIT_FAILURE;
    }

    /* 1. Zero-Copy Token Stream */
    printf("\n--- Extracted Zero-Copy Tokens ---\n");
    const char *cursor = input;
    StringView tok;
    size_t index = 0;

    while (next_token(&cursor, NULL, &tok))
    {
        printf("  Token #%zu: [%.*s] (len = %zu, offset = %td)\n",
               ++index, (int)tok.len, tok.ptr, tok.len, tok.ptr - input);
    }

    if (index == 0)
    {
        printf("  (No tokens found)\n");
    }

    /* 2. Single-Pass Lexical Statistics */
    TextStats stats = analyze_text(input, NULL);
    printf("\n--- Lexical Summary ---\n");
    printf("Total Words      : %zu\n", stats.word_count);
    if (stats.word_count > 0)
    {
        double avg_len = (double)stats.total_word_chars / (double)stats.word_count;
        printf("Total Word Chars : %zu (Avg: %.2f chars/word)\n",
               stats.total_word_chars, avg_len);
        printf("Longest Word     : \"%.*s\" (%zu chars)\n",
               (int)stats.longest.len, stats.longest.ptr, stats.longest.len);
        printf("Shortest Word    : \"%.*s\" (%zu chars)\n",
               (int)stats.shortest.len, stats.shortest.ptr, stats.shortest.len);
    }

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

/* Checks whether character c appears in null-terminated set. */
bool char_in_set(char c, const char *set)
{
    for (size_t i = 0; set[i] != '\0'; i++)
    {
        if (set[i] == c)
        {
            return true;
        }
    }
    return false;
}

/* Uses custom_delims if provided, otherwise treats whitespace & punctuation as delimiters. */
bool is_delimiter(char c, const char *custom_delims)
{
    if (custom_delims != NULL)
    {
        return char_in_set(c, custom_delims);
    }
    unsigned char uc = (unsigned char)c;
    return isspace(uc) || ispunct(uc);
}

/*
 * Advances *cursor to the next token and populates token with a zero-copy slice.
 * Thread-safe, reentrant, and does not modify the source buffer.
 */
bool next_token(const char **cursor, const char *custom_delims, StringView *token)
{
    if (!cursor || !*cursor || !token)
    {
        return false;
    }

    const char *p = *cursor;

    while (*p != '\0' && is_delimiter(*p, custom_delims))
    {
        p++;
    }

    if (*p == '\0')
    {
        *cursor = p;
        return false;
    }

    const char *start = p;
    while (*p != '\0' && !is_delimiter(*p, custom_delims))
    {
        p++;
    }

    token->ptr = start;
    token->len = (size_t)(p - start);
    *cursor = p;
    return true;
}

/* Computes word count, average length, longest word, and shortest word in one O(N) pass. */
TextStats analyze_text(const char *text, const char *custom_delims)
{
    TextStats stats = {0};
    if (!text)
    {
        return stats;
    }

    const char *cursor = text;
    StringView token;

    while (next_token(&cursor, custom_delims, &token))
    {
        stats.word_count++;
        stats.total_word_chars += token.len;

        if (stats.word_count == 1)
        {
            stats.longest = token;
            stats.shortest = token;
        }
        else
        {
            if (token.len > stats.longest.len)
            {
                stats.longest = token;
            }
            if (token.len < stats.shortest.len)
            {
                stats.shortest = token;
            }
        }
    }

    return stats;
}

// Expected output:

/*
Enter a sentence or delimited text:
> Zero-copy tokenization in C avoids malloc and preserves input!

--- Extracted Zero-Copy Tokens ---
  Token #1: [Zero] (len = 4, offset = 0)
  Token #2: [copy] (len = 4, offset = 5)
  Token #3: [tokenization] (len = 12, offset = 10)
  Token #4: [in] (len = 2, offset = 23)
  Token #5: [C] (len = 1, offset = 26)
  Token #6: [avoids] (len = 6, offset = 28)
  Token #7: [malloc] (len = 6, offset = 35)
  Token #8: [and] (len = 3, offset = 42)
  Token #9: [preserves] (len = 9, offset = 46)
  Token #10: [input] (len = 5, offset = 56)

--- Lexical Summary ---
Total Words      : 10
Total Word Chars : 52 (Avg: 5.20 chars/word)
Longest Word     : "tokenization" (12 chars)
Shortest Word    : "C" (1 chars)
*/