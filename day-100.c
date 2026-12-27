// Program 100 — Mini Database & Record Manager Capstone

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define DB_FILE "database.db"
#define MAX_NAME 50

// 1. Data Model
typedef struct
{
    int id;
    char name[MAX_NAME];
    int age;
    float gpa;
    int is_deleted; // Soft delete flag (0 = active, 1 = deleted)
} Record;

// 2. Database Engine State
typedef struct
{
    Record *records;
    size_t count;
    size_t capacity;
} Database;

// --- Core Engine Functions ---

void init_db(Database *db)
{
    db->capacity = 10;
    db->count = 0;
    db->records = (Record *)malloc(db->capacity * sizeof(Record));
    if (!db->records)
    {
        perror("Memory allocation failed");
        exit(EXIT_FAILURE);
    }
}

void free_db(Database *db)
{
    free(db->records);
    db->records = NULL;
    db->count = 0;
    db->capacity = 0;
}

void save_db(const Database *db)
{
    FILE *file = fopen(DB_FILE, "wb");
    if (!file)
    {
        perror("Failed to open database file for saving");
        return;
    }
    // Write only active (non-deleted) records to compact the file
    for (size_t i = 0; i < db->count; i++)
    {
        if (!db->records[i].is_deleted)
        {
            fwrite(&db->records[i], sizeof(Record), 1, file);
        }
    }
    fclose(file);
}

void load_db(Database *db)
{
    FILE *file = fopen(DB_FILE, "rb");
    if (!file)
        return; // File doesn't exist yet on first run

    Record temp;
    while (fread(&temp, sizeof(Record), 1, file) == 1)
    {
        if (db->count >= db->capacity)
        {
            db->capacity *= 2;
            Record *new_ptr = realloc(db->records, db->capacity * sizeof(Record));
            if (!new_ptr)
            {
                perror("Reallocation failed during load");
                fclose(file);
                exit(EXIT_FAILURE);
            }
            db->records = new_ptr;
        }
        db->records[db->count++] = temp;
    }
    fclose(file);
}

// --- CRUD Operations ---

int find_index_by_id(const Database *db, int id)
{
    for (size_t i = 0; i < db->count; i++)
    {
        if (!db->records[i].is_deleted && db->records[i].id == id)
        {
            return (int)i;
        }
    }
    return -1;
}

void create_record(Database *db)
{
    Record r;
    printf("Enter ID: ");
    scanf("%d", &r.id);

    if (find_index_by_id(db, r.id) != -1)
    {
        printf("[Error] Record with ID %d already exists.\n", r.id);
        return;
    }

    printf("Enter Name: ");
    getchar(); // Clear newline from buffer
    fgets(r.name, MAX_NAME, stdin);
    r.name[strcspn(r.name, "\n")] = 0; // Strip trailing newline

    printf("Enter Age: ");
    scanf("%d", &r.age);

    printf("Enter GPA: ");
    scanf("%f", &r.gpa);
    r.is_deleted = 0;

    // Expand dynamic array if full
    if (db->count >= db->capacity)
    {
        db->capacity *= 2;
        Record *new_ptr = realloc(db->records, db->capacity * sizeof(Record));
        if (!new_ptr)
        {
            perror("Failed to expand database");
            return;
        }
        db->records = new_ptr;
    }

    db->records[db->count++] = r;
    save_db(db);
    printf("[Success] Record added and saved.\n");
}

void read_all_records(const Database *db)
{
    printf("\n%-6s | %-25s | %-5s | %-5s\n", "ID", "Name", "Age", "GPA");
    printf("----------------------------------------------------\n");
    int active_count = 0;
    for (size_t i = 0; i < db->count; i++)
    {
        if (!db->records[i].is_deleted)
        {
            printf("%-6d | %-25s | %-5d | %-5.2f\n",
                   db->records[i].id,
                   db->records[i].name,
                   db->records[i].age,
                   db->records[i].gpa);
            active_count++;
        }
    }
    if (active_count == 0)
    {
        printf("No records found.\n");
    }
    printf("----------------------------------------------------\n");
}

void update_record(Database *db)
{
    int id;
    printf("Enter ID to update: ");
    scanf("%d", &id);

    int idx = find_index_by_id(db, id);
    if (idx == -1)
    {
        printf("[Error] Record not found.\n");
        return;
    }

    printf("Enter New Name (current: %s): ", db->records[idx].name);
    getchar();
    fgets(db->records[idx].name, MAX_NAME, stdin);
    db->records[idx].name[strcspn(db->records[idx].name, "\n")] = 0;

    printf("Enter New Age (current: %d): ", db->records[idx].age);
    scanf("%d", &db->records[idx].age);

    printf("Enter New GPA (current: %.2f): ", db->records[idx].gpa);
    scanf("%f", &db->records[idx].gpa);

    save_db(db);
    printf("[Success] Record updated.\n");
}

void delete_record(Database *db)
{
    int id;
    printf("Enter ID to delete: ");
    scanf("%d", &id);

    int idx = find_index_by_id(db, id);
    if (idx == -1)
    {
        printf("[Error] Record not found.\n");
        return;
    }

    db->records[idx].is_deleted = 1; // Soft delete in memory
    save_db(db);                     // Compacts file on disk
    printf("[Success] Record deleted.\n");
}

// --- Main CLI Loop ---

int main()
{
    Database db;
    init_db(&db);
    load_db(&db);

    int choice;
    while (1)
    {
        printf("\n=== Mini Database Manager ===\n");
        printf("1. Add Record\n");
        printf("2. View All Records\n");
        printf("3. Update Record\n");
        printf("4. Delete Record\n");
        printf("5. Exit\n");
        printf("Select an option: ");

        if (scanf("%d", &choice) != 1)
        {
            while (getchar() != '\n')
                ; // Clear invalid input
            printf("Invalid input. Please enter a number.\n");
            continue;
        }

        switch (choice)
        {
        case 1:
            create_record(&db);
            break;
        case 2:
            read_all_records(&db);
            break;
        case 3:
            update_record(&db);
            break;
        case 4:
            delete_record(&db);
            break;
        case 5:
            free_db(&db);
            printf("Exiting safely...\n");
            return 0;
        default:
            printf("Invalid option.\n");
        }
    }
}