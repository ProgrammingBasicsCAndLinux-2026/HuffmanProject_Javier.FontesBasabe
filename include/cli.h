/**
 * @file cli.h
 * @brief Command-line interface module for parsing and validating user arguments.
 *
 * Provides functions to parse command-line flags, determine the operation mode
 * (archive or dearchive), and display help messages to the user.
 */

#ifndef CLI_H
#define CLI_H

/**
 * @brief Operation modes available via the command-line interface.
 *
 * Each value corresponds to a distinct action the program can perform
 * based on the flags provided by the user.
 */
typedef enum CliMode {
    CLI_MODE_NONE,
    CLI_MODE_ARCHIVE,
    CLI_MODE_DEARCHIVE,
    CLI_MODE_HELP
} CliMode;

/**
 * @brief Holds the validated command-line configuration after parsing.
 *
 * Populated by cli_parse_arguments() and consumed by the main application
 * to determine which operation to execute and which files to process.
 */
typedef struct CliOptions {
    CliMode mode;
    const char* input_file;
    const char* output_file;
} CliOptions;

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
);

/**
 * @brief Prints the CLI help message to standard output (stdout).
 *
 * Displays usage instructions, available flags, and examples for the user.
 */
void cli_print_help(void);

#endif // CLI_H
