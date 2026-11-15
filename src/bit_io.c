/**
 * @file bit_io.c
 * @brief Implementation of bit-buffer mechanics for packing and unpacking bits into bytes.
 *
 * Provides the core logic for writing and reading individual bits to/from file streams,
 * used by the Huffman encoder and decoder for efficient bit-level I/O.
 */
#include <stdio.h>
#include <stdint.h>


#include "bit_io.h"


/**
 * @brief Initializes a BitWriter instance.
 * @param writer  [out] The BitWriter structure to initialize.
 * @param file     The output file stream to write bits to.
 * @return 0 on success, 1 if writer or file is NULL.
 */
int bit_writer_init(BitWriter* writer, FILE* file)
{
    if (writer == NULL || file == NULL)
    {
        return 1;
    }

    writer->file = file;
    writer->bit_count = 0;
    writer->byte_total = 0;
    writer->buffer = 0;

    return 0;
}

/**
 * @brief Writes a single bit to the BitWriter.
 *
 * Accumulates bits in an internal buffer. When 8 bits are collected,
 * they are flushed as a single byte to the file.
 * @param writer  The BitWriter instance.
 * @param bit     The bit value (0 or 1) to write.
 * @return 0 on success, non-zero on error.
 */
int bit_writer_write_bit(BitWriter* writer, uint8_t bit)
{
    if (!writer || !writer->file)
    {
        return 1;
    }

    writer->buffer = (writer->buffer << 1) | (bit & 1);
    writer->bit_count++;

    if (writer->bit_count == 8)
    {
        if (fputc(writer->buffer, writer->file) == EOF)
        {
            return 1;
        }
        writer->buffer = 0;
        writer->bit_count = 0;
        writer->byte_total++;
    }

    return 0;
}

/**
 * @brief Writes a Huffman code string (e.g., "10110") to the BitWriter.
 *
 * Parses a string of '0' and '1' characters and writes each bit sequentially.
 * @param writer  The BitWriter instance.
 * @param code    A null-terminated string containing '0' and '1' characters.
 * @return 0 on success, non-zero on error.
 */
int bit_writer_write_code(BitWriter* writer, const char* code)
{
    if (!writer || !writer->file || !code)
    {
        return 1;
    }

    size_t i = 0;

    while (code[i] != '\0')
    {
        int bit = code[i] - '0';
        if (bit_writer_write_bit(writer, bit))
        {
            return 1;
        }
        i++;
    }

    return 0;
}

/**
 * @brief Flushes any remaining bits in the BitWriter buffer to the file.
 *
 * If there are leftover bits in the buffer (less than 8), pads them with
 * zeros to form a complete byte and writes it to the file.
 * @param writer  The BitWriter instance.
 * @return 0 on success, non-zero on error.
 */
int bit_writer_flush(BitWriter* writer)
{
    if (!writer || !writer->file)
    {
        return 1;
    }

    if (writer->bit_count == 0)
    {
        return 0;
    }

    while (writer->bit_count < 8)
    {
        writer->buffer = (writer->buffer << 1);
        writer->bit_count++;
    }

    if (fputc(writer->buffer, writer->file) == EOF)
    {
        return 1;
    }
    writer->buffer = 0;
    writer->bit_count = 0;
    writer->byte_total++;

    return 0;
}

/**
 * @brief Initializes a BitReader instance.
 * @param reader  [out] The BitReader structure to initialize.
 * @param file     The input file stream to read bits from.
 * @return 0 on success, 1 if reader or file is NULL.
 */
int bit_reader_init(BitReader* reader, FILE* file)
{
    if (reader == NULL || file == NULL)
    {
        return 1;
    }
    reader->file = file;
    reader->bit_count = 0;
    reader->buffer = 0;

    return 0;
}

/**
 * @brief Reads a single bit from the BitReader.
 *
 * Reads bytes from the file as needed and extracts bits from MSB to LSB.
 * @param reader  The BitReader instance.
 * @param bit     [out] The extracted bit value (0 or 1).
 * @return 0 on success, non-zero on error or end of file.
 */
int bit_reader_read_bit(BitReader* reader, uint8_t* bit)
{
    if (!reader || !reader->file || !bit)
    {
        return 1;
    }

    if (reader->bit_count == 0)
    {
        int byte_read = fgetc(reader->file);
        if (byte_read == EOF)
        {
            return 1;
        }
        reader->buffer = (uint8_t)byte_read;
        reader->bit_count = 8;
    }

    reader->bit_count--;
    *bit = (reader->buffer >> reader->bit_count) & 1;

    return 0;
}