// Program 095 — Command-Line Argument Parser (getopt-Style Flag & Option Parsing)

#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <getopt.h>

typedef struct
{
    bool verbose;
    int count;
    const char *output_file;
} Config;

void print_usage(const char *prog_name)
{
    printf("Usage: %s [OPTIONS] [FILES...]\n"
           "Options:\n"
           "  -v, --verbose          Enable verbose output\n"
           "  -c, --count <num>      Set iteration count (default: 1)\n"
           "  -o, --output <file>    Specify output file\n"
           "  -h, --help             Show this help message\n",
           prog_name);
}

int main(int argc, char *argv[])
{
    Config cfg = {.verbose = false, .count = 1, .output_file = NULL};

    // Define long options
    static struct option long_options[] = {
        {"verbose", no_argument, 0, 'v'},
        {"count", required_argument, 0, 'c'},
        {"output", required_argument, 0, 'o'},
        {"help", no_argument, 0, 'h'},
        {0, 0, 0, 0} // Sentinel
    };

    int opt;
    int option_index = 0;

    // Leading ':' silences default getopt error messages so we can handle them cleanly
    while ((opt = getopt_long(argc, argv, ":vc:o:h", long_options, &option_index)) != -1)
    {
        switch (opt)
        {
        case 'v':
            cfg.verbose = true;
            break;
        case 'c':
            cfg.count = atoi(optarg); // For production, prefer strtol() for error checking
            break;
        case 'o':
            cfg.output_file = optarg;
            break;
        case 'h':
            print_usage(argv[0]);
            return EXIT_SUCCESS;
        case ':':
            fprintf(stderr, "Error: Option -%c requires an argument.\n", optopt);
            return EXIT_FAILURE;
        case '?':
        default:
            fprintf(stderr, "Error: Unknown option '%s'.\n", argv[optind - 1]);
            print_usage(argv[0]);
            return EXIT_FAILURE;
        }
    }

    printf("Config -> verbose: %s, count: %d, output: %s\n",
           cfg.verbose ? "true" : "false",
           cfg.count,
           cfg.output_file ? cfg.output_file : "(none)");

    // Remaining non-option arguments (positional args) start at optind
    for (int i = optind; i < argc; i++)
    {
        printf("Positional arg: %s\n", argv[i]);
    }

    return EXIT_SUCCESS;
}