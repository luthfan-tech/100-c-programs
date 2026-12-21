// Program 094 — CSV Parser & Export Utility (Text Serialization)

#include <stdio.h>
#include <stdbool.h>
#include <string.h>

/*
- SERIALIZER (EXPORT)
- Writes a single field to `f`, quoting and escaping embedded quotes if needed.
 */
void csv_write_field(FILE *f, const char *field)
{
    if (!field)
        return;

    // Quote only if the field contains a comma, double quote, CR, or LF
    if (strpbrk(field, ",\"\r\n") == NULL)
    {
        fputs(field, f);
        return;
    }

    fputc('"', f);
    for (const char *p = field; *p != '\0'; p++)
    {
        if (*p == '"')
        {
            fputc('"', f); // Escape double quotes as "" per RFC 4180
        }
        fputc(*p, f);
    }
    fputc('"', f);
}

/*
- Writes an array of `field_count` strings as a single CSV record.
 */
void csv_write_record(FILE *f, const char *const *fields, size_t field_count)
{
    for (size_t i = 0; i < field_count; i++)
    {
        if (i > 0)
        {
            fputc(',', f);
        }
        csv_write_field(f, fields[i]);
    }
    fputs("\r\n", f);
}

/*
- DESERIALIZER (PARSER)
- Reads one CSV record from `f` into caller-supplied `buf` and `fields` array.
- Returns the number of fields parsed, or -1 on EOF (with no data read).
- Returns -2 if the record exceeds `buf_size` or `max_fields`.
 */
int csv_read_record(FILE *f, char *buf, size_t buf_size, char **fields, size_t max_fields)
{
    if (!f || !buf || buf_size == 0 || !fields || max_fields == 0)
        return -2;

    size_t buf_idx = 0;
    size_t field_idx = 0;
    bool in_quotes = false;
    bool has_data = false;

    fields[field_idx++] = &buf[0];

    int c;
    while ((c = fgetc(f)) != EOF)
    {
        has_data = true;

        if (in_quotes)
        {
            if (c == '"')
            {
                int next = fgetc(f);
                if (next == '"')
                {
                    // Escaped double quote ("") -> literal "
                    if (buf_idx + 1 >= buf_size)
                        return -2;
                    buf[buf_idx++] = '"';
                }
                else
                {
                    // Closing quote
                    in_quotes = false;
                    if (next != EOF)
                        ungetc(next, f);
                }
            }
            else
            {
                if (buf_idx + 1 >= buf_size)
                    return -2;
                buf[buf_idx++] = (char)c;
            }
        }
        else
        {
            if (c == '"')
            {
                in_quotes = true;
            }
            else if (c == ',')
            {
                if (buf_idx + 1 >= buf_size || field_idx >= max_fields)
                    return -2;
                buf[buf_idx++] = '\0';
                fields[field_idx++] = &buf[buf_idx];
            }
            else if (c == '\r')
            {
                // Consume optional '\n' in CRLF
                int next = fgetc(f);
                if (next != '\n' && next != EOF)
                    ungetc(next, f);
                break;
            }
            else if (c == '\n')
            {
                break;
            }
            else
            {
                if (buf_idx + 1 >= buf_size)
                    return -2;
                buf[buf_idx++] = (char)c;
            }
        }
    }

    if (!has_data && c == EOF)
    {
        return -1; // Clean EOF
    }

    buf[buf_idx] = '\0';
    return (int)field_idx;
}

/*
- EXAMPLE USAGE
 */
int main(void)
{
    const char *filename = "sample.csv";

    // 1. Export (Serialize) data to CSV
    FILE *out = fopen(filename, "wb");
    if (!out)
    {
        perror("Failed to open file for writing");
        return 1;
    }

    const char *rows[][3] = {
        {"ID", "Full Name", "Notes"},
        {"101", "Doe, Jane", "Contains \"quotes\" and, commas"},
        {"102", "Smith, Bob", "Line 1\nLine 2 (Multiline field)"},
        {"103", "", "Preceded by an empty field"}};

    for (size_t i = 0; i < 4; i++)
    {
        csv_write_record(out, rows[i], 3);
    }
    fclose(out);

    // 2. Parse (Deserialize) data back from CSV
    FILE *in = fopen(filename, "rb");
    if (!in)
    {
        perror("Failed to open file for reading");
        return 1;
    }

    char buffer[4096];
    char *fields[32];
    int count;
    int row_num = 1;

    while ((count = csv_read_record(in, buffer, sizeof(buffer), fields, 32)) >= 0)
    {
        printf("Row %d (%d fields):\n", row_num++, count);
        for (int i = 0; i < count; i++)
        {
            printf("  [%d]: %s\n", i, fields[i]);
        }
    }

    if (count == -2)
    {
        fprintf(stderr, "Error: Row exceeded buffer or field limits.\n");
    }

    fclose(in);
    return 0;
}