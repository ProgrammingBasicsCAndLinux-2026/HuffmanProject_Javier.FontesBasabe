/**
 * @file test_cli_runner.c
 * @brief Unit tests for the CLI argument parsing module.
 *
 * Covers valid flag combinations, error cases for invalid or missing flags,
 * mutual exclusivity of archive/dearchive modes, and NULL pointer handling.
 */

#include <string.h>

#include "unity.h"
#include "cli.h"


/**
 * @brief Sets up the test fixture. Currently a no-op.
 */
void setUp(void)
{
}


/**
 * @brief Tears down the test fixture. Currently a no-op.
 */
void tearDown(void)
{
}


/**
 * @brief Tests valid short flags for archiving: -a -f <in> -o <out>.
 */
void test_cli_valid_archive_short_flags(void)
{
    char* argv[] = {"huffman", "-a", "-f", "input.txt", "-o", "output.bin"};
    int argc = 6;

    CliOptions opts;
    TEST_ASSERT_EQUAL_INT(0, cli_parse_arguments(argc, argv, &opts));
    TEST_ASSERT_EQUAL_INT(CLI_MODE_ARCHIVE, opts.mode);
    TEST_ASSERT_EQUAL_STRING("input.txt", opts.input_file);
    TEST_ASSERT_EQUAL_STRING("output.bin", opts.output_file);
}


/**
 * @brief Tests valid long flags for dearchiving in arbitrary order.
 */
void test_cli_valid_dearchive_long_flags(void)
{
    char* argv[] = {"huffman", "--output", "out.txt", "--file", "in.bin", "--dearchive"};
    int argc = 6;

    CliOptions opts;
    TEST_ASSERT_EQUAL_INT(0, cli_parse_arguments(argc, argv, &opts));
    TEST_ASSERT_EQUAL_INT(CLI_MODE_DEARCHIVE, opts.mode);
    TEST_ASSERT_EQUAL_STRING("in.bin", opts.input_file);
    TEST_ASSERT_EQUAL_STRING("out.txt", opts.output_file);
}


/**
 * @brief Tests help flag invocations (-h and --help).
 */
void test_cli_help_flags(void)
{
    char* argv1[] = {"huffman", "-h"};
    CliOptions opts1;
    TEST_ASSERT_EQUAL_INT(0, cli_parse_arguments(2, argv1, &opts1));
    TEST_ASSERT_EQUAL_INT(CLI_MODE_HELP, opts1.mode);

    char* argv2[] = {"huffman", "--help"};
    CliOptions opts2;
    TEST_ASSERT_EQUAL_INT(0, cli_parse_arguments(2, argv2, &opts2));
    TEST_ASSERT_EQUAL_INT(CLI_MODE_HELP, opts2.mode);
}


/**
 * @brief Tests invocation with no arguments (argc < 2).
 */
void test_cli_no_arguments_fails(void)
{
    char* argv[] = {"huffman"};
    CliOptions opts;
    TEST_ASSERT_EQUAL_INT(1, cli_parse_arguments(1, argv, &opts));
}


/**
 * @brief Tests mutual exclusivity failure when both -a and -d are passed.
 */
void test_cli_both_archive_and_dearchive_fails(void)
{
    char* argv[] = {"huffman", "-a", "-d", "-f", "in", "-o", "out"};
    CliOptions opts;
    TEST_ASSERT_EQUAL_INT(1, cli_parse_arguments(7, argv, &opts));
}


/**
 * @brief Tests failure when neither -a nor -d mode flags are passed.
 */
void test_cli_neither_archive_nor_dearchive_fails(void)
{
    char* argv[] = {"huffman", "-f", "in", "-o", "out"};
    CliOptions opts;
    TEST_ASSERT_EQUAL_INT(1, cli_parse_arguments(5, argv, &opts));
}


/**
 * @brief Tests failure when obligatory input flag -f is missing.
 */
void test_cli_missing_input_file_flag_fails(void)
{
    char* argv[] = {"huffman", "-a", "-o", "out.bin"};
    CliOptions opts;
    TEST_ASSERT_EQUAL_INT(1, cli_parse_arguments(4, argv, &opts));
}


/**
 * @brief Tests failure when obligatory output flag -o is missing.
 */
void test_cli_missing_output_file_flag_fails(void)
{
    char* argv[] = {"huffman", "-a", "-f", "in.txt"};
    CliOptions opts;
    TEST_ASSERT_EQUAL_INT(1, cli_parse_arguments(4, argv, &opts));
}


/**
 * @brief Tests failure when -f flag has no subsequent filename argument.
 */
void test_cli_flag_without_argument_fails(void)
{
    char* argv[] = {"huffman", "-a", "-o", "out.bin", "-f"};
    CliOptions opts;
    TEST_ASSERT_EQUAL_INT(1, cli_parse_arguments(5, argv, &opts));
}


/**
 * @brief Tests failure when an unknown or unexpected flag is passed.
 */
void test_cli_unknown_flag_fails(void)
{
    char* argv[] = {"huffman", "-a", "-x", "-f", "in", "-o", "out"};
    CliOptions opts;
    TEST_ASSERT_EQUAL_INT(1, cli_parse_arguments(7, argv, &opts));
}


/**
 * @brief Tests defensive handling of NULL pointer inputs.
 */
void test_cli_null_arguments_fail(void)
{
    CliOptions opts;
    char* argv[] = {"huffman", "-h"};
    TEST_ASSERT_EQUAL_INT(1, cli_parse_arguments(2, NULL, &opts));
    TEST_ASSERT_EQUAL_INT(1, cli_parse_arguments(2, argv, NULL));
}


int main(void)
{
    UNITY_BEGIN();
    RUN_TEST(test_cli_valid_archive_short_flags);
    RUN_TEST(test_cli_valid_dearchive_long_flags);
    RUN_TEST(test_cli_help_flags);
    RUN_TEST(test_cli_no_arguments_fails);
    RUN_TEST(test_cli_both_archive_and_dearchive_fails);
    RUN_TEST(test_cli_neither_archive_nor_dearchive_fails);
    RUN_TEST(test_cli_missing_input_file_flag_fails);
    RUN_TEST(test_cli_missing_output_file_flag_fails);
    RUN_TEST(test_cli_flag_without_argument_fails);
    RUN_TEST(test_cli_unknown_flag_fails);
    RUN_TEST(test_cli_null_arguments_fail);
    return UNITY_END();
}