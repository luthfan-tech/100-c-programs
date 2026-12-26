// Program 099 — Process-Safe Text Log Analyzer & Summary Reporter

#define _POSIX_C_SOURCE 200809L
#include <errno.h>
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/file.h>
#include <time.h>
#include <unistd.h>

#define MAX_LINE_LEN 4096

typedef struct
{
    unsigned long total_lines;
    unsigned long info_count;
    unsigned long warn_count;
    unsigned long error_count;
    unsigned long fatal_count;
    unsigned long other_count;
} LogStats;

// Acquires a POSIX advisory lock on a file descriptor
int acquire_lock(int fd, short lock_type)
{
    struct flock fl;
    memset(&fl, 0, sizeof(fl));
    fl.l_type = lock_type; // F_RDLCK (shared) or F_WRLCK (exclusive)
    fl.l_whence = SEEK_SET;
    fl.l_start = 0;
    fl.l_len = 0; // 0 means lock the entire file

    // F_SETLKW blocks until the lock becomes available
    if (fcntl(fd, F_SETLKW, &fl) == -1)
    {
        perror("fcntl lock failed");
        return -1;
    }
    return 0;
}

// Releases the advisory lock
int release_lock(int fd)
{
    struct flock fl;
    memset(&fl, 0, sizeof(fl));
    fl.l_type = F_UNLCK;
    fl.l_whence = SEEK_SET;
    fl.l_start = 0;
    fl.l_len = 0;

    if (fcntl(fd, F_SETLK, &fl) == -1)
    {
        perror("fcntl unlock failed");
        return -1;
    }
    return 0;
}

// Analyzes a single log line safely without modifying the original string
void classify_line(const char *line, LogStats *stats)
{
    stats->total_lines++;

    if (strstr(line, "[FATAL]") != NULL || strstr(line, "FATAL:") != NULL)
    {
        stats->fatal_count++;
    }
    else if (strstr(line, "[ERROR]") != NULL || strstr(line, "ERROR:") != NULL)
    {
        stats->error_count++;
    }
    else if (strstr(line, "[WARN]") != NULL || strstr(line, "WARNING:") != NULL)
    {
        stats->warn_count++;
    }
    else if (strstr(line, "[INFO]") != NULL || strstr(line, "INFO:") != NULL)
    {
        stats->info_count++;
    }
    else
    {
        stats->other_count++;
    }
}

// Reads the log file under a shared lock
int analyze_log_file(const char *log_path, LogStats *stats)
{
    int fd = open(log_path, O_RDONLY);
    if (fd == -1)
    {
        perror("Failed to open log file");
        return -1;
    }

    if (acquire_lock(fd, F_RDLCK) == -1)
    {
        close(fd);
        return -1;
    }

    // Wrap the locked file descriptor in a buffered FILE stream
    FILE *fp = fdopen(fd, "r");
    if (!fp)
    {
        perror("fdopen failed");
        release_lock(fd);
        close(fd);
        return -1;
    }

    char buffer[MAX_LINE_LEN];
    while (fgets(buffer, sizeof(buffer), fp) != NULL)
    {
        classify_line(buffer, stats);
    }

    if (ferror(fp))
    {
        fprintf(stderr, "Error reading from %s\n", log_path);
    }

    // Flush and release lock before closing the stream
    fflush(fp);
    release_lock(fd);
    fclose(fp); // Also closes underlying fd
    return 0;
}

// Writes the summary report under an exclusive lock
int write_summary_report(const char *report_path, const char *source_log, const LogStats *stats)
{
    int fd = open(report_path, O_WRONLY | O_CREAT | O_TRUNC, 0644);
    if (fd == -1)
    {
        perror("Failed to open report file");
        return -1;
    }

    // Exclusive lock prevents concurrent report corruption
    if (acquire_lock(fd, F_WRLCK) == -1)
    {
        close(fd);
        return -1;
    }

    FILE *fp = fdopen(fd, "w");
    if (!fp)
    {
        perror("fdopen failed");
        release_lock(fd);
        close(fd);
        return -1;
    }

    time_t now = time(NULL);
    char time_buf[64];
    struct tm tm_info;
    localtime_r(&now, &tm_info);
    strftime(time_buf, sizeof(time_buf), "%Y-%m-%d %H:%M:%S", &tm_info);

    fprintf(fp, "========================================\n");
    fprintf(fp, "          LOG SUMMARY REPORT            \n");
    fprintf(fp, "========================================\n");
    fprintf(fp, "Generated At : %s\n", time_buf);
    fprintf(fp, "Source File  : %s\n", source_log);
    fprintf(fp, "Analyzer PID : %d\n", getpid());
    fprintf(fp, "----------------------------------------\n");
    fprintf(fp, "Total Lines  : %lu\n", stats->total_lines);
    fprintf(fp, "INFO         : %lu\n", stats->info_count);
    fprintf(fp, "WARN         : %lu\n", stats->warn_count);
    fprintf(fp, "ERROR        : %lu\n", stats->error_count);
    fprintf(fp, "FATAL        : %lu\n", stats->fatal_count);
    fprintf(fp, "OTHER        : %lu\n", stats->other_count);
    fprintf(fp, "========================================\n");

    fflush(fp);
    fsync(fd); // Ensure data is flushed to disk before unlocking
    release_lock(fd);
    fclose(fp);
    return 0;
}

int main(int argc, char *argv[])
{
    if (argc != 3)
    {
        fprintf(stderr, "Usage: %s <input_log_file> <output_report_file>\n", argv[0]);
        return EXIT_FAILURE;
    }

    LogStats stats = {0};

    if (analyze_log_file(argv[1], &stats) != 0)
    {
        return EXIT_FAILURE;
    }

    if (write_summary_report(argv[2], argv[1], &stats) != 0)
    {
        return EXIT_FAILURE;
    }

    printf("Successfully analyzed '%s' (%lu lines) -> '%s'\n",
           argv[1], stats.total_lines, argv[2]);

    return EXIT_SUCCESS;
}