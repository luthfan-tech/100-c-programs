// Program 098 — Lightweight Logging Utility with Levels & Timestamps (<time.h>)

#include <stdarg.h>
#include <stdio.h>
#include <time.h>

/* =========================================================================
- LOGGER UTILITY
- ========================================================================= */

typedef enum
{
    LOG_DEBUG,
    LOG_INFO,
    LOG_WARN,
    LOG_ERROR
} LogLevel;

static LogLevel current_log_level = LOG_DEBUG;

static const char *level_strings[] = {
    "DEBUG", "INFO", "WARN", "ERROR"};

static inline void log_set_level(LogLevel level)
{
    current_log_level = level;
}

static inline void log_message(LogLevel level, const char *file, int line, const char *fmt, ...)
{
    if (level < current_log_level)
    {
        return;
    }

    // Format local timestamp
    time_t now = time(NULL);
    struct tm *tm_info = localtime(&now);
    char time_buf[20];
    strftime(time_buf, sizeof(time_buf), "%Y-%m-%d %H:%M:%S", tm_info);

    // Route warnings and errors to stderr, others to stdout
    FILE *out = (level >= LOG_WARN) ? stderr : stdout;

    // Print metadata header
    fprintf(out, "[%s] [%-5s] %s:%d: ", time_buf, level_strings[level], file, line);

    // Print formatted message
    va_list args;
    va_start(args, fmt);
    vfprintf(out, fmt, args);
    va_end(args);

    fprintf(out, "\n");
    fflush(out);
}

#define LOG_DEBUG(...) log_message(LOG_DEBUG, __FILE__, __LINE__, __VA_ARGS__)
#define LOG_INFO(...) log_message(LOG_INFO, __FILE__, __LINE__, __VA_ARGS__)
#define LOG_WARN(...) log_message(LOG_WARN, __FILE__, __LINE__, __VA_ARGS__)
#define LOG_ERROR(...) log_message(LOG_ERROR, __FILE__, __LINE__, __VA_ARGS__)

/* =========================================================================
- EXAMPLE USAGE
- ========================================================================= */

int main(void)
{
    LOG_DEBUG("Initializing subsystems...");
    LOG_INFO("Server listening on port %d", 8080);

    // Filter out DEBUG and INFO logs at runtime
    log_set_level(LOG_WARN);

    LOG_INFO("This message will be ignored.");
    LOG_WARN("Memory usage at %d%%", 85);
    LOG_ERROR("Failed to open configuration file: %s", "config.ini");

    return 0;
}