// Program 090 ΓÇö Section 9 Capstone (Interactive Dynamic StringBuffer & Text Processing Workbench)

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define INITIAL_CAPACITY 16
#define GROWTH_FACTOR 2

/* =========================================================================
 * DATA STRUCTURES
 * ========================================================================= */
typedef struct
{
    char *data;      /* Pointer to heap-allocated character array */
    size_t length;   /* Current string length (excluding '\0') */
    size_t capacity; /* Total allocated bytes (including space for '\0') */
} StringBuffer;

/* =========================================================================
 * BUFFER MANAGEMENT (CORE ENGINE)
 * ========================================================================= */

StringBuffer *sb_create(size_t initial_cap)
{
    if (initial_cap < 2)
        initial_cap = INITIAL_CAPACITY;

    StringBuffer *sb = (StringBuffer *)malloc(sizeof(StringBuffer));
    if (!sb)
        return NULL;

    sb->data = (char *)malloc(initial_cap * sizeof(char));
    if (!sb->data)
    {
        free(sb);
        return NULL;
    }

    sb->data[0] = '\0';
    sb->length = 0;
    sb->capacity = initial_cap;
    return sb;
}

void sb_destroy(StringBuffer *sb)
{
    if (sb)
    {
        free(sb->data);
        free(sb);
    }
}

bool sb_ensure_capacity(StringBuffer *sb, size_t required_len)
{
    if (required_len + 1 <= sb->capacity)
    {
        return true;
    }

    size_t new_cap = sb->capacity;
    while (new_cap < required_len + 1)
    {
        new_cap *= GROWTH_FACTOR;
    }

    char *new_data = (char *)realloc(sb->data, new_cap * sizeof(char));
    if (!new_data)
    {
        fprintf(stderr, "[Error] Memory reallocation failed!\n");
        return false;
    }

    sb->data = new_data;
    sb->capacity = new_cap;
    return true;
}

bool sb_shrink_to_fit(StringBuffer *sb)
{
    size_t optimal_cap = sb->length + 1;
    if (optimal_cap == sb->capacity)
        return true;

    char *new_data = (char *)realloc(sb->data, optimal_cap * sizeof(char));
    if (!new_data)
        return false;

    sb->data = new_data;
    sb->capacity = optimal_cap;
    return true;
}

void sb_clear(StringBuffer *sb)
{
    sb->length = 0;
    sb->data[0] = '\0';
}

/* =========================================================================
 * TEXT MANIPULATION & PROCESSING OPERATIONS
 * ========================================================================= */

bool sb_append(StringBuffer *sb, const char *str)
{
    if (!str)
        return false;
    size_t add_len = strlen(str);
    if (!sb_ensure_capacity(sb, sb->length + add_len))
        return false;

    memcpy(sb->data + sb->length, str, add_len + 1);
    sb->length += add_len;
    return true;
}

bool sb_insert(StringBuffer *sb, size_t index, const char *str)
{
    if (!str || index > sb->length)
        return false;
    size_t add_len = strlen(str);
    if (!sb_ensure_capacity(sb, sb->length + add_len))
        return false;

    memmove(sb->data + index + add_len,
            sb->data + index,
            sb->length - index + 1);

    memcpy(sb->data + index, str, add_len);
    sb->length += add_len;
    return true;
}

bool sb_delete(StringBuffer *sb, size_t index, size_t count)
{
    if (index >= sb->length)
        return false;
    if (index + count > sb->length)
    {
        count = sb->length - index;
    }

    memmove(sb->data + index,
            sb->data + index + count,
            sb->length - (index + count) + 1);
    sb->length -= count;
    return true;
}

/* Replace all occurrences of 'target' with 'replacement' */
int sb_replace_all(StringBuffer *sb, const char *target, const char *replacement)
{
    if (!target || !replacement || strlen(target) == 0)
        return 0;

    size_t target_len = strlen(target);
    size_t repl_len = strlen(replacement);
    int count = 0;

    /* Count occurrences first */
    char *pos = sb->data;
    while ((pos = strstr(pos, target)) != NULL)
    {
        count++;
        pos += target_len;
    }
    if (count == 0)
        return 0;

    /* FIX 1: Explicit signed delta avoids size_t underflow when repl_len < target_len */
    size_t new_len = (repl_len >= target_len)
                         ? sb->length + (size_t)count * (repl_len - target_len)
                         : sb->length - (size_t)count * (target_len - repl_len);

    char *temp = (char *)malloc(new_len + 1);
    if (!temp)
        return -1;

    char *src = sb->data;
    char *dst = temp;
    while ((pos = strstr(src, target)) != NULL)
    {
        size_t chunk_len = (size_t)(pos - src);
        memcpy(dst, src, chunk_len);
        dst += chunk_len;

        memcpy(dst, replacement, repl_len);
        dst += repl_len;

        src = pos + target_len;
    }

    /* FIX 2: Bounded memcpy instead of strcpy for the remainder + '\0' */
    size_t tail_len = strlen(src);
    memcpy(dst, src, tail_len + 1);

    free(sb->data);
    sb->data = temp;
    sb->length = new_len;
    sb->capacity = new_len + 1;
    return count;
}

void sb_reverse(StringBuffer *sb)
{
    if (sb->length < 2)
        return;
    size_t left = 0;
    size_t right = sb->length - 1;
    while (left < right)
    {
        char tmp = sb->data[left];
        sb->data[left++] = sb->data[right];
        sb->data[right--] = tmp;
    }
}

void sb_change_case(StringBuffer *sb, bool to_upper)
{
    for (size_t i = 0; i < sb->length; i++)
    {
        unsigned char c = (unsigned char)sb->data[i];
        sb->data[i] = to_upper ? (char)toupper(c) : (char)tolower(c);
    }
}

void sb_trim(StringBuffer *sb)
{
    if (sb->length == 0)
        return;

    size_t start = 0;
    while (start < sb->length && isspace((unsigned char)sb->data[start]))
    {
        start++;
    }

    if (start == sb->length)
    {
        sb_clear(sb);
        return;
    }

    size_t end = sb->length - 1;
    while (end > start && isspace((unsigned char)sb->data[end]))
    {
        end--;
    }

    size_t new_len = end - start + 1;
    memmove(sb->data, sb->data + start, new_len);
    sb->data[new_len] = '\0';
    sb->length = new_len;
}

void sb_analyze(const StringBuffer *sb)
{
    size_t words = 0, lines = 1, alpha = 0, digits = 0, spaces = 0;
    bool in_word = false;

    for (size_t i = 0; i < sb->length; i++)
    {
        unsigned char c = (unsigned char)sb->data[i];
        if (c == '\n')
            lines++;
        if (isalpha(c))
            alpha++;
        if (isdigit(c))
            digits++;
        if (isspace(c))
        {
            spaces++;
            in_word = false;
        }
        else if (!in_word)
        {
            in_word = true;
            words++;
        }
    }

    printf("\n--- Buffer Diagnostics & Analytics ---\n");
    printf("Length:     %zu chars\n", sb->length);
    printf("Capacity:   %zu bytes (%.1f%% utilized)\n",
           sb->capacity, (sb->length + 1) * 100.0 / sb->capacity);
    printf("Words:      %zu\n", words);
    printf("Lines:      %zu\n", (sb->length == 0) ? 0 : lines);
    printf("Breakdown:  %zu letters, %zu digits, %zu whitespace\n", alpha, digits, spaces);
    printf("--------------------------------------\n");
}

/* =========================================================================
 * SAFE CONSOLE INPUT HELPERS
 * ========================================================================= */

/* FIX 3: EOF-safe input stream flush */
static void flush_line(void)
{
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF)
    {
        /* discard */
    }
}

char *read_dynamic_line(void)
{
    size_t cap = 64, len = 0;
    char *buf = (char *)malloc(cap);
    if (!buf)
        return NULL;

    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF)
    {
        if (len + 1 >= cap)
        {
            cap *= 2;
            char *tmp = (char *)realloc(buf, cap);
            if (!tmp)
            {
                free(buf);
                return NULL;
            }
            buf = tmp;
        }
        buf[len++] = (char)ch;
    }
    buf[len] = '\0';
    return buf;
}

/* =========================================================================
 * INTERACTIVE WORKBENCH CLI
 * ========================================================================= */
void print_menu(void)
{
    printf("\n=== Dynamic StringBuffer Workbench ===\n");
    printf("1. Append text             7. Reverse text\n");
    printf("2. Insert text at index    8. Trim whitespace\n");
    printf("3. Delete range            9. Diagnostics & Memory Stats\n");
    printf("4. Find & Replace all     10. Shrink capacity to fit\n");
    printf("5. Convert to UPPERCASE   11. Clear buffer\n");
    printf("6. Convert to lowercase    0. Exit\n");
    printf("Choice: ");
}

int main(void)
{
    StringBuffer *sb = sb_create(INITIAL_CAPACITY);
    if (!sb)
    {
        fprintf(stderr, "Fatal: Failed to initialize StringBuffer.\n");
        return EXIT_FAILURE;
    }

    int choice;
    while (1)
    {
        printf("\n[Buffer]: \"%s\" (Len: %zu | Cap: %zu)\n", sb->data, sb->length, sb->capacity);
        print_menu();

        if (scanf("%d", &choice) != 1)
        {
            if (feof(stdin))
            {
                printf("\nEOF detected. Exiting workbench.\n");
                break;
            }
            flush_line();
            printf("Invalid input. Please enter a number.\n");
            continue;
        }
        flush_line();

        if (choice == 0)
            break;

        switch (choice)
        {
        case 1:
        {
            printf("Enter text to append: ");
            char *input = read_dynamic_line();
            if (input)
            {
                sb_append(sb, input);
                free(input);
            }
            break;
        }
        case 2:
        {
            size_t idx;
            printf("Enter index (0 to %zu): ", sb->length);
            if (scanf("%zu", &idx) == 1)
            {
                flush_line();
                printf("Enter text to insert: ");
                char *input = read_dynamic_line();
                if (input)
                {
                    if (!sb_insert(sb, idx, input))
                        printf("Invalid index!\n");
                    free(input);
                }
            }
            else
            {
                flush_line();
            }
            break;
        }
        case 3:
        {
            size_t idx, count;
            printf("Enter start index and character count: ");
            if (scanf("%zu %zu", &idx, &count) == 2)
            {
                if (!sb_delete(sb, idx, count))
                    printf("Invalid range!\n");
            }
            flush_line();
            break;
        }
        case 4:
        {
            printf("Find: ");
            char *target = read_dynamic_line();
            printf("Replace with: ");
            char *repl = read_dynamic_line();
            if (target && repl)
            {
                int replaced = sb_replace_all(sb, target, repl);
                printf("Replaced %d occurrence(s).\n", replaced);
            }
            free(target);
            free(repl);
            break;
        }
        case 5:
            sb_change_case(sb, true);
            break;
        case 6:
            sb_change_case(sb, false);
            break;
        case 7:
            sb_reverse(sb);
            break;
        case 8:
            sb_trim(sb);
            break;
        case 9:
            sb_analyze(sb);
            break;
        case 10:
            sb_shrink_to_fit(sb);
            printf("Memory compacted.\n");
            break;
        case 11:
            sb_clear(sb);
            printf("Buffer cleared.\n");
            break;
        default:
            printf("Unknown option.\n");
        }
    }

    sb_destroy(sb);
    printf("Memory freed. Exiting workbench.\n");
    return EXIT_SUCCESS;
}
