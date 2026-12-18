// Program 092 — Binary File Copy Utility & fread/fwrite Block Buffering

#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <errno.h>
#include <string.h>

#define BUFFER_SIZE 65536 // 64 KB block buffer

bool copy_file_buffered(const char *src_path, const char *dst_path, unsigned long long *out_bytes)
{
    if (!src_path || !dst_path)
    {
        return false;
    }

    FILE *src = fopen(src_path, "rb");
    if (!src)
    {
        fprintf(stderr, "cp: cannot open '%s': %s\n", src_path, strerror(errno));
        return false;
    }

    FILE *dst = fopen(dst_path, "wb");
    if (!dst)
    {
        fprintf(stderr, "cp: cannot create '%s': %s\n", dst_path, strerror(errno));
        fclose(src);
        return false;
    }

    unsigned char buffer[BUFFER_SIZE];
    unsigned long long total_copied = 0;
    size_t bytes_read;
    bool success = true;

    while ((bytes_read = fread(buffer, 1, sizeof(buffer), src)) > 0)
    {
        size_t bytes_written = fwrite(buffer, 1, bytes_read, dst);
        if (bytes_written != bytes_read)
        {
            fprintf(stderr, "cp: write error on '%s': %s\n", dst_path, strerror(errno));
            success = false;
            break;
        }
        total_copied += bytes_written;
    }

    if (success && ferror(src))
    {
        fprintf(stderr, "cp: read error on '%s': %s\n", src_path, strerror(errno));
        success = false;
    }

    // Check fclose(dst) to catch delayed flush/disk-full errors
    if (fclose(dst) != 0 && success)
    {
        fprintf(stderr, "cp: error closing '%s': %s\n", dst_path, strerror(errno));
        success = false;
    }

    fclose(src);

    if (out_bytes)
    {
        *out_bytes = total_copied;
    }

    return success;
}

int main(int argc, char *argv[])
{
    if (argc != 3)
    {
        fprintf(stderr, "Usage: %s <source_file> <destination_file>\n", argv[0]);
        return EXIT_FAILURE;
    }

    unsigned long long bytes_copied = 0;
    if (!copy_file_buffered(argv[1], argv[2], &bytes_copied))
    {
        return EXIT_FAILURE;
    }

    printf("Copied %llu bytes from '%s' to '%s'.\n", bytes_copied, argv[1], argv[2]);
    return EXIT_SUCCESS;
}