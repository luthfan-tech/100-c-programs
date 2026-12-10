// Program 083 — Alphanumeric Palindrome Verifier & 256-Bin Frequency Anagram Checker

#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <ctype.h>

#define INPUT_BUF_SIZE 256

/* Function Prototypes */
bool read_line_safe(char *buf, size_t size);
size_t my_strlen(const char *s);
bool is_alnum_palindrome(const char *str);
bool are_exact_anagrams(const char *s1, const char *s2);
bool are_phrase_anagrams(const char *s1, const char *s2);

int main(void)
{
    char first[INPUT_BUF_SIZE];
    char second[INPUT_BUF_SIZE];

    printf("Enter first string : ");
    if (!read_line_safe(first, sizeof(first)))
    {
        fprintf(stderr, "Error: Failed to read first string.\n");
        return EXIT_FAILURE;
    }

    printf("Enter second string: ");
    if (!read_line_safe(second, sizeof(second)))
    {
        fprintf(stderr, "Error: Failed to read second string.\n");
        return EXIT_FAILURE;
    }

    printf("\n--- Palindrome Analysis (Case-Insensitive Alphanumeric) ---\n");
    printf("First  (\"%s\") -> %s\n", first,
           is_alnum_palindrome(first) ? "Palindrome" : "Not a palindrome");
    printf("Second (\"%s\") -> %s\n", second,
           is_alnum_palindrome(second) ? "Palindrome" : "Not a palindrome");

    printf("\n--- 256-Bin Frequency Histogram Anagram Analysis ---\n");
    printf("Exact Byte-Level Anagrams (all 256 bins)     : %s\n",
           are_exact_anagrams(first, second) ? "Yes" : "No");
    printf("Phrase Anagrams (alphanumeric, ignore case)  : %s\n",
           are_phrase_anagrams(first, second) ? "Yes" : "No");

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

/*
 * Converging two-pointer palindrome check ignoring case and non-alphanumeric chars.
 * Time Complexity: O(N), Auxiliary Space: O(1).
 */
bool is_alnum_palindrome(const char *str)
{
    if (!str)
    {
        return false;
    }

    size_t len = my_strlen(str);
    if (len <= 1)
    {
        return true;
    }

    size_t left = 0;
    size_t right = len - 1;

    while (left < right)
    {
        while (left < right && !isalnum((unsigned char)str[left]))
        {
            left++;
        }
        while (left < right && !isalnum((unsigned char)str[right]))
        {
            right--;
        }

        if (tolower((unsigned char)str[left]) != tolower((unsigned char)str[right]))
        {
            return false;
        }

        left++;
        if (right == 0)
        {
            break;
        }
        right--;
    }

    return true;
}

/*
 * Checks if s1 and s2 are exact byte-for-byte permutations across all 256 byte values.
 * Time Complexity: O(N), Auxiliary Space: O(1) (256-int stack histogram).
 */
bool are_exact_anagrams(const char *s1, const char *s2)
{
    if (!s1 || !s2)
    {
        return false;
    }
    if (my_strlen(s1) != my_strlen(s2))
    {
        return false;
    }

    int freq[256] = {0};

    for (size_t i = 0; s1[i] != '\0'; i++)
    {
        freq[(unsigned char)s1[i]]++;
        freq[(unsigned char)s2[i]]--;
    }

    for (int i = 0; i < 256; i++)
    {
        if (freq[i] != 0)
        {
            return false;
        }
    }

    return true;
}

/*
 * Checks if s1 and s2 are anagrams after filtering to alphanumeric characters
 * and normalizing case (handles differing whitespace/punctuation lengths).
 */
bool are_phrase_anagrams(const char *s1, const char *s2)
{
    if (!s1 || !s2)
    {
        return false;
    }

    int freq[256] = {0};

    for (size_t i = 0; s1[i] != '\0'; i++)
    {
        unsigned char uc = (unsigned char)s1[i];
        if (isalnum(uc))
        {
            freq[tolower(uc)]++;
        }
    }

    for (size_t i = 0; s2[i] != '\0'; i++)
    {
        unsigned char uc = (unsigned char)s2[i];
        if (isalnum(uc))
        {
            freq[tolower(uc)]--;
        }
    }

    for (int i = 0; i < 256; i++)
    {
        if (freq[i] != 0)
        {
            return false;
        }
    }

    return true;
}

// Expected output:

/*
Enter first string : A man, a plan, a canal: Panama!
Enter second string: Dormitory

--- Palindrome Analysis (Case-Insensitive Alphanumeric) ---
First  ("A man, a plan, a canal: Panama!") -> Palindrome
Second ("Dormitory") -> Not a palindrome

--- 256-Bin Frequency Histogram Anagram Analysis ---
Exact Byte-Level Anagrams (all 256 bins)     : No
Phrase Anagrams (alphanumeric, ignore case)  : No
*/