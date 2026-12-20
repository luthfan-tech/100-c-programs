// Program 093 — Structured Record Serialization (Binary struct I/O & Random Access with fseek)

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct
{
    int id;
    char name[32];
    double score;
} StudentRecord;

// Helper to safely populate a zero-initialized struct
StudentRecord create_record(int id, const char *name, double score)
{
    StudentRecord rec = {0}; // Zero-initializes all fields AND padding bytes
    rec.id = id;
    strncpy(rec.name, name, sizeof(rec.name) - 1); // Guarantees null-termination
    rec.score = score;
    return rec;
}

// 1. Append Record ("ab")
int append_record(const char *filename, const StudentRecord *rec)
{
    FILE *fp = fopen(filename, "ab");
    if (!fp)
    {
        perror("Failed to open file for appending");
        return 0;
    }

    size_t written = fwrite(rec, sizeof(StudentRecord), 1, fp);
    fclose(fp);
    return written == 1;
}

// 2. Count Records ("rb" + fseek/ftell)
long count_records(const char *filename)
{
    FILE *fp = fopen(filename, "rb");
    if (!fp)
        return 0; // File doesn't exist yet

    if (fseek(fp, 0, SEEK_END) != 0)
    {
        fclose(fp);
        return -1;
    }

    long file_size = ftell(fp);
    fclose(fp);

    if (file_size < 0)
        return -1;
    return file_size / (long)sizeof(StudentRecord);
}

// 3. Random-Access Read by Index ("rb" + fseek/fread)
int read_record(const char *filename, long index, StudentRecord *out_rec)
{
    if (index < 0)
        return 0;

    FILE *fp = fopen(filename, "rb");
    if (!fp)
        return 0;

    long offset = index * (long)sizeof(StudentRecord);
    if (fseek(fp, offset, SEEK_SET) != 0)
    {
        fclose(fp);
        return 0;
    }

    size_t read_count = fread(out_rec, sizeof(StudentRecord), 1, fp);
    fclose(fp);
    return read_count == 1;
}

// 4. In-Place Update by Index ("r+b" + fseek/fread/fwrite)
int update_score(const char *filename, long index, double new_score)
{
    if (index < 0)
        return 0;

    // "r+b" opens an existing binary file for both reading and writing
    FILE *fp = fopen(filename, "r+b");
    if (!fp)
    {
        perror("Failed to open file for updating");
        return 0;
    }

    long offset = index * (long)sizeof(StudentRecord);

    // Seek to target slot and read existing record
    if (fseek(fp, offset, SEEK_SET) != 0)
    {
        fclose(fp);
        return 0;
    }

    StudentRecord rec = {0};
    if (fread(&rec, sizeof(StudentRecord), 1, fp) != 1)
    {
        fclose(fp); // Index out of bounds
        return 0;
    }

    // Modify the field
    rec.score = new_score;

    // Seek back to the exact same slot before overwriting!
    // (C standard requires a positioning call when switching from fread to fwrite)
    if (fseek(fp, offset, SEEK_SET) != 0)
    {
        fclose(fp);
        return 0;
    }

    size_t written = fwrite(&rec, sizeof(StudentRecord), 1, fp);
    fclose(fp);
    return written == 1;
}

int main(void)
{
    const char *db_file = "students.bin";
    remove(db_file); // Start fresh for demonstration

    // Append 3 records
    StudentRecord s1 = create_record(101, "Aarav Sharma", 88.5);
    StudentRecord s2 = create_record(102, "Diya Patel", 92.0);
    StudentRecord s3 = create_record(103, "Rohan Verma", 76.5);

    append_record(db_file, &s1);
    append_record(db_file, &s2);
    append_record(db_file, &s3);

    printf("Total records: %ld (Struct size: %zu bytes)\n\n",
           count_records(db_file), sizeof(StudentRecord));

    // Read index 1 (Diya)
    StudentRecord temp;
    if (read_record(db_file, 1, &temp))
    {
        printf("Before update [Index 1]: ID=%d, Name=%s, Score=%.2f\n",
               temp.id, temp.name, temp.score);
    }

    // Update index 1's score in-place
    if (update_score(db_file, 1, 97.5))
    {
        read_record(db_file, 1, &temp);
        printf("After update  [Index 1]: ID=%d, Name=%s, Score=%.2f\n",
               temp.id, temp.name, temp.score);
    }

    return 0;
}