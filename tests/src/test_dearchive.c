/**
 * @file test_dearchive.c
 * @brief Unit tests for the decompression module (dearchive).
 *
 * Validates that dearchive_file() correctly reconstructs the original file
 * from a compressed archive, handles invalid inputs, and recovers from corrupt data.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "unity.h"
#include "archive.h"
#include "dearchive.h"


static const char* GOLDEN_ARCHIVE = "tests/assets/golden_master.bin";
static const char* GOLDEN_RESTORED = "tests/assets/golden_restored.txt";

static const char* TEMP_ORIG = "tests/assets/temp_orig.txt";
static const char* TEMP_ARCH = "tests/assets/temp_arch.bin";
static const char* TEMP_REST = "tests/assets/temp_rest.txt";

/**
 * @brief Sets up the test fixture. Currently a no-op.
 */
void setUp(void)
{
}


/**
 * @brief Tears down the test fixture by removing temporary test files.
 */
void tearDown(void)
{
    remove(GOLDEN_ARCHIVE);
    remove(GOLDEN_RESTORED);
    remove(TEMP_ORIG);
    remove(TEMP_ARCH);
    remove(TEMP_REST);
}

/**
 * @brief Helper: compares two files byte-by-byte and asserts they are identical.
 * @param file1  Path to the first file.
 * @param file2  Path to the second file.
 */
static void assert_files_are_identical(const char* file1, const char* file2)
{
    FILE* f1 = fopen(file1, "rb");
    FILE* f2 = fopen(file2, "rb");
    TEST_ASSERT_NOT_NULL(f1);
    TEST_ASSERT_NOT_NULL(f2);

    int c1, c2;
    do
    {
        c1 = fgetc(f1);
        c2 = fgetc(f2);
        TEST_ASSERT_EQUAL_INT(c1, c2);
    }
    while (c1 != EOF && c2 != EOF);

    fclose(f1);
    fclose(f2);
}

/**
 * @brief Test 1: Decompress a pre-calculated Golden Master archive.
 *
 * This test isolates dearchive.c from archive.c by writing a hand-crafted
 * 29-byte archive that represents the compressed form of "ABA".
 */
void test_dearchive_with_golden_master(void)
{
    /* Hand-crafted 29-byte archive representing the compressed form of "ABA". */
    const unsigned char golden_data[29] =
    {
        /* source_size: 3 (uint64_t) */
        0x03, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        /* unique_symbols: 2 (uint16_t) */
        0x02, 0x00,
        /* Symbol 'A' (0x41) with frequency 2 (uint64_t) */
        0x41, 0x02, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        /* Symbol 'B' (0x42) with frequency 1 (uint64_t) */
        0x42, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        /* Payload bits for 'A'(0), 'B'(1), 'A'(0) -> 0100 0000 = 0x40 */
        0x40
    };

    /* Write the golden master archive directly to disk. */
    FILE* f = fopen(GOLDEN_ARCHIVE, "wb");
    TEST_ASSERT_NOT_NULL(f);
    TEST_ASSERT_EQUAL_size_t(29, fwrite(golden_data, 1, 29, f));
    fclose(f);

    /* Decompress the golden master archive. */
    TEST_ASSERT_EQUAL_INT(0, dearchive_file(GOLDEN_ARCHIVE, GOLDEN_RESTORED));

    /* Verify the restored file is exactly "ABA" (3 bytes). */
    FILE* restored = fopen(GOLDEN_RESTORED, "rb");
    TEST_ASSERT_NOT_NULL(restored);

    char buffer[4] = {0};
    TEST_ASSERT_EQUAL_size_t(3, fread(buffer, 1, 3, restored));
    TEST_ASSERT_EQUAL_STRING("ABA", buffer);

    fclose(restored);
}

/**
 * @brief Test 2: Validate NULL arguments and non-existent input files.
 *
 * Ensures dearchive_file() returns an error code (1) for invalid inputs
 * without crashing or leaking memory.
 */
void test_dearchive_invalid_inputs(void)
{
    TEST_ASSERT_EQUAL_INT(1, dearchive_file(NULL, GOLDEN_RESTORED));
    TEST_ASSERT_EQUAL_INT(1, dearchive_file(GOLDEN_ARCHIVE, NULL));
    TEST_ASSERT_EQUAL_INT(1, dearchive_file("tests/assets/non_existing.bin", GOLDEN_RESTORED));
}

/**
 * @brief Test 3: Handle truncated or corrupt archive files.
 *
 * Writes a truncated header (only 4 bytes) and verifies that dearchive_file()
 * fails cleanly with an error code, without memory leaks.
 */
void test_dearchive_truncated_corrupt_file(void)
{
    /* Write only 4 bytes to simulate a truncated header. */
    const unsigned char corrupt[4] = {0x03, 0x00, 0x00, 0x00};
    FILE* f = fopen(GOLDEN_ARCHIVE, "wb");
    TEST_ASSERT_NOT_NULL(f);
    fwrite(corrupt, 1, 4, f);
    fclose(f);

    /* Should fail cleanly (return 1) without memory leaks. */
    TEST_ASSERT_EQUAL_INT(1, dearchive_file(GOLDEN_ARCHIVE, GOLDEN_RESTORED));
}

/**
 * @brief Test 4: Full roundtrip compression/decompression with complex text.
 *
 * Creates a temporary file with complex text (including special characters),
 * archives it, dearchives it, and asserts the restored file is byte-identical
 * to the original.
 */
void test_dearchive_roundtrip_complex(void)
{
    const char* text = "The quick brown fox jumps over the lazy dog! 1234567890\n"
                       "Second line with special characters: #@$%&*()_+-=[]{}|;':,.<>?/";
    size_t len = strlen(text);

    FILE* f = fopen(TEMP_ORIG, "wb");
    TEST_ASSERT_NOT_NULL(f);
    fwrite(text, 1, len, f);
    fclose(f);

    TEST_ASSERT_EQUAL_INT(0, archive_file(TEMP_ORIG, TEMP_ARCH));
    TEST_ASSERT_EQUAL_INT(0, dearchive_file(TEMP_ARCH, TEMP_REST));

    assert_files_are_identical(TEMP_ORIG, TEMP_REST);
}

int main(void)
{
    UNITY_BEGIN();
    RUN_TEST(test_dearchive_with_golden_master);
    RUN_TEST(test_dearchive_invalid_inputs);
    RUN_TEST(test_dearchive_truncated_corrupt_file);
    RUN_TEST(test_dearchive_roundtrip_complex);
    return UNITY_END();
}