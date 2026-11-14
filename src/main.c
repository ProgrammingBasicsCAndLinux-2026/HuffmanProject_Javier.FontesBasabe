/**
 * @file main.c
 * @brief Application entry point for the Huffman compression utility.
 *
 * Parses command-line arguments, dispatches to the archive or dearchive
 * operation, and handles error reporting and exit codes.
 */

#include <stdio.h>
#include <stdlib.h>

#include "archive.h"
#include "cli.h"
#include "dearchive.h"


/**
 * @brief Entry point for the Huffman archiver application.
 *
 * Parses and validates CLI arguments, then dispatches to the appropriate
 * operation: help display, archiving (compression), or dearchiving (decompression).
 * All error messages are printed to stderr by the respective modules.
 *
 * @param argc  Number of command-line arguments.
 * @param argv  Array of command-line argument strings.
 * @return 0 on success, 1 on any error.
 */
int main
(
    int argc
  , char* argv[]
)
{
    CliOptions opts;

    /* Parse and validate command-line arguments. */
    if (cli_parse_arguments(argc, argv, &opts) != 0)
    {
        /* Error message already printed to stderr by cli_parse_arguments. */
        return 1;
    }

    /* Handle the help flag by printing usage instructions and exiting. */
    if (opts.mode == CLI_MODE_HELP)
    {
        cli_print_help();
        return 0;
    }

    /* Handle archive (compression) mode. */
    if (opts.mode == CLI_MODE_ARCHIVE)
    {
        if (archive_file(opts.input_file, opts.output_file) != 0)
        {
            fprintf(stderr, "Error: Failed to archive file '%s'\n", opts.input_file);
            return 1;
        }

        return 0;
    }

    /* Handle dearchive (decompression) mode. */
    if (opts.mode == CLI_MODE_DEARCHIVE)
    {
        if (dearchive_file(opts.input_file, opts.output_file) != 0)
        {
            fprintf(stderr, "Error: Failed to dearchive file '%s'\n", opts.input_file);
            return 1;
        }

        return 0;
    }

    /* Unreachable: all valid modes are handled above, but guard against future enum additions. */
    return 1;
}