// Program 097 — Simple Key-Value Config File Parser (INI-Style key=value Store)

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LEN 256
#define MAX_KEY_LEN 64
#define MAX_VAL_LEN 192
#define MAX_ENTRIES 100

typedef struct
{
    char key[MAX_KEY_LEN];
    char value[MAX_VAL_LEN];
} ConfigEntry;

typedef struct
{
    ConfigEntry entries[MAX_ENTRIES];
    int count;
} Config;

/* Helper: Trim leading and trailing whitespace in place */
char *trim_whitespace(char *str)
{
    char *end;

    while (isspace((unsigned char)*str))
        str++;
    if (*str == 0)
        return str;

    end = str + strlen(str) - 1;
    while (end > str && isspace((unsigned char)*end))
        end--;
    end[1] = '\0';

    return str;
}

/* Set or update a key-value pair in memory */
int config_set(Config *cfg, const char *key, const char *value)
{
    for (int i = 0; i < cfg->count; i++)
    {
        if (strcmp(cfg->entries[i].key, key) == 0)
        {
            strncpy(cfg->entries[i].value, value, MAX_VAL_LEN - 1);
            cfg->entries[i].value[MAX_VAL_LEN - 1] = '\0';
            return 0;
        }
    }

    if (cfg->count >= MAX_ENTRIES)
    {
        return -1; // Store is full
    }

    strncpy(cfg->entries[cfg->count].key, key, MAX_KEY_LEN - 1);
    cfg->entries[cfg->count].key[MAX_KEY_LEN - 1] = '\0';

    strncpy(cfg->entries[cfg->count].value, value, MAX_VAL_LEN - 1);
    cfg->entries[cfg->count].value[MAX_VAL_LEN - 1] = '\0';

    cfg->count++;
    return 0;
}

/* Retrieve a value by key (returns default_val if not found) */
const char *config_get(const Config *cfg, const char *key, const char *default_val)
{
    for (int i = 0; i < cfg->count; i++)
    {
        if (strcmp(cfg->entries[i].key, key) == 0)
        {
            return cfg->entries[i].value;
        }
    }
    return default_val;
}

/* Load and parse an INI-style file */
int config_load(Config *cfg, const char *filename)
{
    FILE *file = fopen(filename, "r");
    if (!file)
        return -1;

    cfg->count = 0;
    char line[MAX_LINE_LEN];

    while (fgets(line, sizeof(line), file))
    {
        char *trimmed = trim_whitespace(line);

        // Skip empty lines, comments, and [section] headers
        if (trimmed[0] == '\0' || trimmed[0] == '#' || trimmed[0] == ';' || trimmed[0] == '[')
        {
            continue;
        }

        // Split on the first '='
        char *eq = strchr(trimmed, '=');
        if (!eq)
            continue; // Skip malformed lines without '='

        *eq = '\0';
        char *key = trim_whitespace(trimmed);
        char *val = trim_whitespace(eq + 1);

        // Optional: strip surrounding quotes from value
        size_t vlen = strlen(val);
        if (vlen >= 2 && ((val[0] == '"' && val[vlen - 1] == '"') ||
                          (val[0] == '\'' && val[vlen - 1] == '\'')))
        {
            val[vlen - 1] = '\0';
            val++;
        }

        if (key[0] != '\0')
        {
            config_set(cfg, key, val);
        }
    }

    fclose(file);
    return 0;
}

/* Save current key-value store back to a file */
int config_save(const Config *cfg, const char *filename)
{
    FILE *file = fopen(filename, "w");
    if (!file)
        return -1;

    for (int i = 0; i < cfg->count; i++)
    {
        fprintf(file, "%s = %s\n", cfg->entries[i].key, cfg->entries[i].value);
    }

    fclose(file);
    return 0;
}

/* Example Usage */
int main(void)
{
    // 1. Create a sample config file for testing
    FILE *f = fopen("app.conf", "w");
    if (f)
    {
        fprintf(f, "# Server Configuration\n");
        fprintf(f, "host = 127.0.0.1\n");
        fprintf(f, "port = 8080\n");
        fprintf(f, "app_name = \"My C Service\"\n");
        fprintf(f, "; Debug mode\n");
        fprintf(f, "debug = true\n");
        fclose(f);
    }

    // 2. Load the config
    Config cfg;
    if (config_load(&cfg, "app.conf") != 0)
    {
        perror("Failed to load config");
        return 1;
    }

    // 3. Read values (with fallback defaults)
    const char *host = config_get(&cfg, "host", "0.0.0.0");
    int port = atoi(config_get(&cfg, "port", "80"));
    const char *name = config_get(&cfg, "app_name", "DefaultApp");
    const char *missing = config_get(&cfg, "timeout", "30");

    printf("Host: %s\n", host);
    printf("Port: %d\n", port);
    printf("Name: %s\n", name);
    printf("Timeout (default): %s\n", missing);

    // 4. Modify/Add values and save
    config_set(&cfg, "port", "9090");
    config_set(&cfg, "max_connections", "500");
    config_save(&cfg, "app_updated.conf");

    return 0;
}