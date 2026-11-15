/**
 * @file archive.c
 * @brief Implementation of the two-pass compression logic and archive file generation.
 *
 * This module orchestrates the Huffman compression workflow: counting byte frequencies
 * in the first pass, building the Huffman tree, serializing metadata, and writing
 * the compressed bit stream in the second pass.
 */
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>


#include "archive.h"
#include "huffman.h"
#include "bit_io.h"


/**
 * @brief Pass 1: Reads the input file, counts byte frequencies, and calculates total source size.
 *
 * Scans the entire input file byte by byte, accumulating frequency counts for each
 * of the 256 possible byte values. The file pointer is rewound to the beginning
 * so it can be read again in the second pass.
 * @param in              Open file pointer to read from (rewound upon completion).
 * @param frequencies     Array of size 256 to store occurrences of each byte value.
 * @param out_source_size [out] Total number of bytes read from the source file.
 * @return 0 on success, 1 on read error or NULL parameters.
 */
static int count_frequencies(FILE* in, size_t frequencies[256], uint64_t* out_source_size)
{
    if (!in || !frequencies || !out_source_size)
    {
        return 1;
    }

    memset(frequencies, 0, sizeof(size_t) * 256);
    uint64_t total_bytes = 0;
    int c;

    while ((c = fgetc(in)) != EOF)
    {
        frequencies[(unsigned char)c]++;
        total_bytes++;
    }

    if (ferror(in))
    {
        return 1;
    }

    rewind(in);
    *out_source_size = total_bytes;

    return 0;
}

/**
 * @brief Writes compression metadata/header to the output file.
 *
 * Serializes the original file size and only the symbols that appear in the source
 * file, along with their frequencies. This compact representation allows the decoder
 * to reconstruct the Huffman tree without storing the full tree structure.
 * @param out               Open output file pointer.
 * @param source_size       Total original file size in bytes.
 * @param frequencies       Frequency array (256 entries) to serialize.
 * @param out_metadata_size [out] Number of bytes written as header metadata.
 * @return 0 on success, 1 on write error or NULL parameters.
 */
static int write_header(FILE* out, uint64_t source_size, const size_t frequencies[256], size_t* out_metadata_size)
{
    if (!out || !frequencies || !out_metadata_size)
    {
        return 1;
    }

    uint16_t unique_symbols = 0;
    size_t i;
    for (i = 0; i < 256; i++)
    {
        if (frequencies[i] > 0)
        {
            unique_symbols++;
        }
    }

    // Write source file size (8 bytes)
    if (fwrite(&source_size, sizeof(uint64_t), 1, out) != 1)
    {
        return 1;
    }

    // Write number of unique symbols (2 bytes)
    if (fwrite(&unique_symbols, sizeof(uint16_t), 1, out) != 1)
    {
        return 1;
    }

    // Write symbol-frequency pairs (1 byte symbol + 8 bytes frequency per entry)
    for (i = 0; i < 256; i++)
    {
        if (frequencies[i] > 0)
        {
            uint8_t symbol = (uint8_t)i;
            uint64_t freq = (uint64_t)frequencies[i];

            if (fwrite(&symbol, sizeof(uint8_t), 1, out) != 1)
            {
                return 1;
            }
            if (fwrite(&freq, sizeof(uint64_t), 1, out) != 1)
            {
                return 1;
            }
        }
    }

    // Calculate total metadata size written
    *out_metadata_size = sizeof(uint64_t) + sizeof(uint16_t) +
                         ((size_t)unique_symbols * (sizeof(uint8_t) + sizeof(uint64_t)));

    return 0;
}

/**
 * @brief Pass 2: Reads the source file again and writes Huffman-coded bits to the archive.
 *
 * Uses a BitWriter to efficiently pack Huffman-encoded bits into bytes.
 * Each byte from the source file is looked up in the code table, and the
 * corresponding bit pattern is written to the output stream.
 * @param in                 Open file pointer to the source data.
 * @param out                Open file pointer to the destination archive.
 * @param table              Populated Huffman code table for encoding.
 * @param out_compressed_size [out] Number of raw bytes written for compressed data.
 * @return 0 on success, 1 on I/O error or NULL parameters.
 */
static int compress_data(FILE* in, FILE* out, const HuffmanCodeTable* table, size_t* out_compressed_size)
{
    if (!in || !out || !table || !out_compressed_size)
    {
        return 1;
    }

    BitWriter writer;
    if (bit_writer_init(&writer, out) != 0)
    {
        return 1;
    }

    int c;
    while ((c = fgetc(in)) != EOF)
    {
        const char* code = table->codes[(unsigned char)c].bits;
        if (bit_writer_write_code(&writer, code) != 0)
        {
            return 1;
        }
    }

    if (ferror(in))
    {
        return 1;
    }

    if (bit_writer_flush(&writer) != 0)
    {
        return 1;
    }

    *out_compressed_size = writer.byte_total;
    return 0;
}

/**
 * @brief Archives an input file into an output file using Huffman coding.
 *
 * Orchestrates the complete two-pass compression workflow:
 * 1. Count byte frequencies in the source file.
 * 2. Build the Huffman tree from frequencies.
 * 3. Generate the Huffman code table.
 * 4. Write metadata header (file size and symbol frequencies).
 * 5. Write the compressed bit stream.
 * Compression statistics are printed to stdout upon success.
 * @param input_path   Path to the source file to compress.
 * @param output_path  Path to the compressed destination file.
 * @return 0 on success, non-zero error code on failure.
 */
int archive_file(const char *input_path, const char *output_path)
{
    if (!input_path || !output_path)
    {
        return 1;
    }

    FILE *in = fopen(input_path, "rb");
    if (!in)
    {
        return 1;
    }

    FILE *out = fopen(output_path, "wb");
    if (!out)
    {
        fclose(in);
        return 1;
    }

    size_t frequencies[256];
    uint64_t source_size = 0;
    if (count_frequencies(in, frequencies, &source_size) != 0)
    {
        fclose(in);
        fclose(out);
        return 1;
    }

    size_t metadata_size = 0;
    size_t compressed_size = 0;

    // Edge case: Handle completely empty input file (0 bytes)
    if (source_size == 0)
    {
        if (write_header(out, source_size, frequencies, &metadata_size) != 0)
        {
            fclose(in);
            fclose(out);
            return 1;
        }
        // Print statistics required by project specification
        printf("%lu\n%zu\n%zu\n", (unsigned long)source_size, compressed_size, metadata_size);
        fclose(in);
        fclose(out);
        return 0;
    }

    // Build the Huffman tree from computed frequencies
    HuffmanTree *tree = NULL;
    if (huffman_tree_build(frequencies, &tree) != 0)
    {
        fclose(in);
        fclose(out);
        return 1;
    }

    // Generate prefix code table from the tree
    HuffmanCodeTable table;
    if (huffman_generate_codes(tree, &table) != 0)
    {
        huffman_tree_free(tree);
        fclose(in);
        fclose(out);
        return 1;
    }

    // Write header containing metadata and frequencies
    if (write_header(out, source_size, frequencies, &metadata_size) != 0)
    {
        huffman_tree_free(tree);
        fclose(in);
        fclose(out);
        return 1;
    }

    // Pass 2: Compress data using generated prefix codes
    if (compress_data(in, out, &table, &compressed_size) != 0)
    {
        huffman_tree_free(tree);
        fclose(in);
        fclose(out);
        return 1;
    }

    // Print statistics: source_size, compressed_size, metadata_size
    printf("%lu\n%zu\n%zu\n", (unsigned long)source_size, compressed_size, metadata_size);

    huffman_tree_free(tree);
    fclose(in);
    fclose(out);
    return 0;
}