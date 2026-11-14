/**
 * @file cli.c
 * @brief Implementation of command-line argument parsing and help display.
 *
 * This module handles parsing user-supplied flags, validating their combinations,
 * reporting errors to stderr, and printing usage instructions to stdout.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "cli.h"


/**
 * @brief Prints an error message to standard error (stderr) describing incorrect CLI usage.
 *
 * Always appends a hint about the help flag so the user knows how to recover.
 *
 * @param reason  Detailed explanation of the validation error, or NULL for a generic message.
 */
static void print_invalid_usage
(
    const char* reason
)
{
    if (reason)
    {
        fprintf(stderr, "Error: %s\n", reason);
    }
    else
    {
        fprintf(stderr, "Error: Invalid command-line arguments.\n");
    }

    fprintf(stderr, "Use -h or --help for usage instructions.\n");
}


/**
 * @brief Parses and validates command-line arguments.
 *
 * Validates that either archive or dearchive is selected (not both or neither),
 * and checks that input (-f) and output (-o) files are provided.
 * All error messages are printed to stderr.
 *
 * @param argc      Number of command-line arguments.
 * @param argv      Array of command-line argument strings.
 * @param out_opts  [out] Output structure to store parsed arguments.
 * @return 0 on success, 1 on invalid arguments or missing flags.
 */
int cli_parse_arguments
(
    int argc
  , char* argv[]
  , CliOptions* out_opts
)
{
    /* Guard against NULL pointers before any access. */
    if (!argv || !out_opts)
    {
        return 1;
    }

    if (argc < 2)
    {
        print_invalid_usage("No arguments provided.");
        return 1;
    }

    /* Initialize output structure to a known empty state. */
    out_opts->mode = CLI_MODE_NONE;
    out_opts->input_file = NULL;
    out_opts->output_file = NULL;

    for (int i = 1; i < argc; i++)
    {
        /* Help flag takes precedence over all other flags. */
        if (strcmp(argv[i], "--help") == 0 || strcmp(argv[i], "-h") == 0)
        {
            out_opts->mode = CLI_MODE_HELP;
            return 0;
        }

        if (strcmp(argv[i], "--archive") == 0 || strcmp(argv[i], "-a") == 0)
        {
            /* Reject if a conflicting mode was already set. */
            if (out_opts->mode != CLI_MODE_NONE)
            {
                print_invalid_usage("Both -a and -d flags cannot be specified together.");
                return 1;
            }

            out_opts->mode = CLI_MODE_ARCHIVE;
            continue;
        }

        if (strcmp(argv[i], "--dearchive") == 0 || strcmp(argv[i], "-d") == 0)
        {
            /* Reject if a conflicting mode was already set. */
            if (out_opts->mode != CLI_MODE_NONE)
            {
                print_invalid_usage("Both -a and -d flags cannot be specified together.");
                return 1;
            }

            out_opts->mode = CLI_MODE_DEARCHIVE;
            continue;
        }

        if (strcmp(argv[i], "--file") == 0 || strcmp(argv[i], "-f") == 0)
        {
            i++;
            if (i < argc)
            {
                out_opts->input_file = argv[i];
                continue;
            }
            else
            {
                print_invalid_usage("Flag -f/--file requires an argument.");
                return 1;
            }
        }

        if (strcmp(argv[i], "--output") == 0 || strcmp(argv[i], "-o") == 0)
        {
            i++;
            if (i < argc)
            {
                out_opts->output_file = argv[i];
                continue;
            }
            else
            {
                print_invalid_usage("Flag -o/--output requires an argument.");
                return 1;
            }
        }

        /* Any unrecognized flag or unexpected token is an error. */
        fprintf(stderr, "Error: Unrecognized flag '%s'\n", argv[i]);
        print_invalid_usage(NULL);
        return 1;
    }

    /* Verify an operation mode was chosen. */
    if (out_opts->mode == CLI_MODE_NONE)
    {
        print_invalid_usage("Either -a (--archive) or -d (--dearchive) must be specified.");
        return 1;
    }

    /* Verify obligatory input file flag is present. */
    if (!out_opts->input_file)
    {
        print_invalid_usage("Missing obligatory input file flag (-f/--file).");
        return 1;
    }

    /* Verify obligatory output file flag is present. */
    if (!out_opts->output_file)
    {
        print_invalid_usage("Missing obligatory output file flag (-o/--output).");
        return 1;
    }

    return 0;
}


/**
 * @brief Prints the CLI help message to standard output (stdout).
 *
 * Displays usage instructions, available flags, and examples for the user.
 */
void cli_print_help(void)
{
    printf("Huffman Archiver - CLI File Compression Utility\n\n");
    printf("Usage:\n");
    printf("  huffman -a -f <source_file> -o <output_archive>   Archive/compress a file\n");
    printf("  huffman -d -f <archive_file> -o <recovered_file>  Dearchive/decompress a file\n");
    printf("  huffman -h                                        Show this help message\n\n");
    printf("Options:\n");
    printf("  -a, --archive      Archive and compress the input file.\n");
    printf("  -d, --dearchive    Dearchive and decompress the input archive.\n");
    printf("  -f, --file <path>  Path to the source file to process (obligatory).\n");
    printf("  -o, --output <path> Path to the output destination file (obligatory).\n");
    printf("  -h, --help         Display this help message and exit.\n");
}