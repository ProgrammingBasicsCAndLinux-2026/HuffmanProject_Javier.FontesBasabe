/**
 * @file test_bit_io.c
 * @brief Unit tests for the bit-level I/O module.
 *
 * Covers null argument handling, exact-byte write/read roundtrips,
 * partial-byte flushing with zero-padding, and code-string writing.
 */

#include <stdio.h>

#include "unity.h"
#include "bit_io.h"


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
 * @brief Tests that null arguments to bit I/O functions return an error.
 */
void test_bit_io_null_arguments(void)
{
    BitReader reader = {0};
    uint8_t bit = 0;

    TEST_ASSERT_EQUAL_INT(1, bit_writer_init(NULL, NULL));
    TEST_ASSERT_EQUAL_INT(1, bit_writer_write_bit(NULL, 1));
    TEST_ASSERT_EQUAL_INT(1, bit_writer_write_code(NULL, "010"));
    TEST_ASSERT_EQUAL_INT(1, bit_writer_flush(NULL));

    TEST_ASSERT_EQUAL_INT(1, bit_reader_init(NULL, NULL));
    TEST_ASSERT_EQUAL_INT(1, bit_reader_read_bit(NULL, &bit));
    TEST_ASSERT_EQUAL_INT(1, bit_reader_read_bit(&reader, NULL));
}


/**
 * @brief Tests writing and reading exactly one byte (8 bits).
 */
void test_bit_io_write_and_read_exact_byte(void)
{
    FILE* tmp = tmpfile();
    TEST_ASSERT_NOT_NULL(tmp);

    BitWriter writer;
    TEST_ASSERT_EQUAL_INT(0, bit_writer_init(&writer, tmp));

    uint8_t bits_to_write[] = {1, 0, 1, 1, 0, 0, 1, 0};
    for (int i = 0; i < 8; i++)
    {
        TEST_ASSERT_EQUAL_INT(0, bit_writer_write_bit(&writer, bits_to_write[i]));
    }

    TEST_ASSERT_EQUAL_size_t(1, writer.byte_total);

    rewind(tmp);

    BitReader reader;
    TEST_ASSERT_EQUAL_INT(0, bit_reader_init(&reader, tmp));

    for (int i = 0; i < 8; i++)
    {
        uint8_t bit_read = 0xFF;
        TEST_ASSERT_EQUAL_INT(0, bit_reader_read_bit(&reader, &bit_read));
        TEST_ASSERT_EQUAL_UINT8(bits_to_write[i], bit_read);
    }

    /* Reading beyond the written bits must fail. */
    uint8_t extra_bit = 0;
    TEST_ASSERT_EQUAL_INT(1, bit_reader_read_bit(&reader, &extra_bit));

    fclose(tmp);
}


/**
 * @brief Tests flushing a partial byte, which should be zero-padded.
 */
void test_bit_io_flush_partial_byte(void)
{
    FILE* tmp = tmpfile();
    TEST_ASSERT_NOT_NULL(tmp);

    BitWriter writer;
    bit_writer_init(&writer, tmp);

    bit_writer_write_bit(&writer, 1);
    bit_writer_write_bit(&writer, 0);
    bit_writer_write_bit(&writer, 1);

    TEST_ASSERT_EQUAL_INT(0, bit_writer_flush(&writer));
    TEST_ASSERT_EQUAL_size_t(1, writer.byte_total);

    rewind(tmp);

    BitReader reader;
    bit_reader_init(&reader, tmp);

    /* After flushing 3 bits, the remaining 5 bits should be zero-padded. */
    uint8_t expected_bits[] = {1, 0, 1, 0, 0, 0, 0, 0};
    for (int i = 0; i < 8; i++)
    {
        uint8_t bit = 0;
        TEST_ASSERT_EQUAL_INT(0, bit_reader_read_bit(&reader, &bit));
        TEST_ASSERT_EQUAL_UINT8(expected_bits[i], bit);
    }

    fclose(tmp);
}


/**
 * @brief Tests writing bit codes as strings and reading them back.
 */
void test_bit_io_write_code_string(void)
{
    FILE* tmp = tmpfile();
    TEST_ASSERT_NOT_NULL(tmp);

    BitWriter writer;
    bit_writer_init(&writer, tmp);

    TEST_ASSERT_EQUAL_INT(0, bit_writer_write_code(&writer, "110"));
    TEST_ASSERT_EQUAL_INT(0, bit_writer_write_code(&writer, "01"));
    TEST_ASSERT_EQUAL_INT(0, bit_writer_flush(&writer));

    rewind(tmp);

    BitReader reader;
    bit_reader_init(&reader, tmp);

    /* Combined codes "110" + "01" = "11001", padded to 8 bits: "11001000". */
    const char* expected_sequence = "11001000";
    for (int i = 0; i < 8; i++)
    {
        uint8_t bit = 0;
        TEST_ASSERT_EQUAL_INT(0, bit_reader_read_bit(&reader, &bit));
        TEST_ASSERT_EQUAL_UINT8(expected_sequence[i] - '0', bit);
    }

    fclose(tmp);
}


int main(void)
{
    UNITY_BEGIN();
    RUN_TEST(test_bit_io_null_arguments);
    RUN_TEST(test_bit_io_write_and_read_exact_byte);
    RUN_TEST(test_bit_io_flush_partial_byte);
    RUN_TEST(test_bit_io_write_code_string);
    return UNITY_END();
}