/**
 * @file bit_io.h
 * @brief Bit-level input/output operations for reading and writing individual bits to/from files.
 *
 * This module provides utilities for packing and unpacking bits into standard bytes
 * for efficient file I/O, used in Huffman encoding/decoding.
 */

#ifndef HUFFMANPROJECT_JAVIER_FONTESBASABE_BIT_IO_H
#define HUFFMANPROJECT_JAVIER_FONTESBASABE_BIT_IO_H

#include <stdio.h>
#include <stdint.h>


/**
 * @brief Bit writer structure for packing bits into bytes and writing to a file.
 *
 * Maintains an internal buffer that accumulates bits until a full byte is ready
 * to be written to the underlying file stream.
 */
typedef struct BitWriter
{
    FILE* file;       /**< The output file stream. */
    uint8_t buffer;   /**< Internal byte buffer accumulating bits. */
    size_t bit_count; /**< Number of bits currently stored in the buffer (0-7). */
    size_t byte_total;/**< Total number of bytes written to the file. */
} BitWriter;

/**
 * @brief Bit reader structure for reading bits from a file one at a time.
 *
 * Reads bytes from the underlying file stream and extracts individual bits
 * from the most significant bit (MSB) to the least significant bit (LSB).
 */
typedef struct BitReader
{
    FILE* file;       /**< The input file stream. */
    uint8_t buffer;   /**< Internal byte buffer holding the current byte. */
    size_t bit_count; /**< Number of remaining bits in the buffer (0-8). */
} BitReader;

/**
 * @brief Initializes a BitWriter instance.
 * @param writer  [out] The BitWriter structure to initialize.
 * @param file     The output file stream to write bits to.
 * @return 0 on success, 1 if writer or file is NULL.
 */
int bit_writer_init(BitWriter* writer, FILE* file);

/**
 * @brief Writes a single bit to the BitWriter.
 *
 * Accumulates bits in an internal buffer. When 8 bits are collected,
 * they are flushed as a single byte to the file.
 * @param writer  The BitWriter instance.
 * @param bit     The bit value (0 or 1) to write.
 * @return 0 on success, non-zero on error.
 */
int bit_writer_write_bit(BitWriter* writer, uint8_t bit);

/**
 * @brief Writes a Huffman code string (e.g., "10110") to the BitWriter.
 *
 * Parses a string of '0' and '1' characters and writes each bit sequentially.
 * @param writer  The BitWriter instance.
 * @param code    A null-terminated string containing '0' and '1' characters.
 * @return 0 on success, non-zero on error.
 */
int bit_writer_write_code(BitWriter* writer, const char* code);

/**
 * @brief Flushes any remaining bits in the BitWriter buffer to the file.
 *
 * If there are leftover bits in the buffer (less than 8), pads them with
 * zeros to form a complete byte and writes it to the file.
 * @param writer  The BitWriter instance.
 * @return 0 on success, non-zero on error.
 */
int bit_writer_flush(BitWriter* writer);

/**
 * @brief Initializes a BitReader instance.
 * @param reader  [out] The BitReader structure to initialize.
 * @param file     The input file stream to read bits from.
 * @return 0 on success, 1 if reader or file is NULL.
 */
int bit_reader_init(BitReader* reader, FILE* file);

/**
 * @brief Reads a single bit from the BitReader.
 *
 * Reads bytes from the file as needed and extracts bits from MSB to LSB.
 * @param reader  The BitReader instance.
 * @param bit     [out] The extracted bit value (0 or 1).
 * @return 0 on success, non-zero on error or end of file.
 */
int bit_reader_read_bit(BitReader* reader, uint8_t* bit);

#endif // HUFFMANPROJECT_JAVIER_FONTESBASABE_BIT_IO_H
