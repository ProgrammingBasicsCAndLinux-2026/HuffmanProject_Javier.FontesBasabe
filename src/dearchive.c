/**
 * @file dearchive.c
 * @brief Implementation of the decompression logic to reconstruct the original file from the archive.
 *
 * This module orchestrates the Huffman decompression workflow: reading the archive header
 * to reconstruct byte frequencies, rebuilding the Huffman tree, and decoding the compressed
 * bitstream by traversing the tree bit-by-bit to recover the original file bytes.
 */
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>


#include "dearchive.h"
#include "huffman.h"
#include "bit_io.h"


/**
 * @brief Reads and deserializes the archive header.
 *
 * Reverses the header format written during compression: reads the original file size,
 * the number of unique symbols, and each symbol-frequency pair. The frequency array
 * is then used to reconstruct the Huffman tree for decoding.
 * @param in              Open archive file pointer.
 * @param out_source_size [out] Original uncompressed file size in bytes.
 * @param frequencies     Array of size 256 to populate with symbol frequencies.
 * @param out_metadata_size [out] Number of bytes consumed by the header metadata.
 * @return 0 on success, 1 on invalid or truncated header or NULL parameters.
 */
static int read_header(FILE* in, uint64_t* out_source_size, size_t frequencies[256], size_t* out_metadata_size)
{
    if (!in || !out_source_size || !frequencies || !out_metadata_size)
    {
        return 1;
    }

    memset(frequencies, 0, sizeof(size_t) * 256);

    // Read original source file size (8 bytes)
    uint64_t source_size = 0;
    if (fread(&source_size, sizeof(uint64_t), 1, in) != 1)
    {
        return 1;
    }

    // Read number of unique symbols (2 bytes)
    uint16_t unique_symbols = 0;
    if (fread(&unique_symbols, sizeof(uint16_t), 1, in) != 1)
    {
        return 1;
    }

    // Validate that unique_symbols is within realistic bounds (0 to 256)
    if (unique_symbols > 256)
    {
        return 1;
    }

    // Read each (symbol, frequency) pair
    size_t i;
    for (i = 0; i < (size_t)unique_symbols; i++)
    {
        uint8_t symbol = 0;
        uint64_t freq = 0;

        if (fread(&symbol, sizeof(uint8_t), 1, in) != 1)
        {
            return 1;
        }
        if (fread(&freq, sizeof(uint64_t), 1, in) != 1)
        {
            return 1;
        }

        frequencies[symbol] = (size_t)freq;
    }

    // Populate output values
    *out_source_size = source_size;
    *out_metadata_size = sizeof(uint64_t) + sizeof(uint16_t) +
                         ((size_t)unique_symbols * (sizeof(uint8_t) + sizeof(uint64_t)));

    return 0;
}

/**
 * @brief Decodes the bitstream by traversing the Huffman tree to recover original bytes.
 *
 * Uses a BitReader to read one bit at a time from the compressed data. Each bit determines
 * whether to traverse left (0) or right (1) in the Huffman tree. When a leaf node is reached,
 * the corresponding byte is written to the output file and traversal restarts from the root.
 * @param in            Open archive file pointer positioned right after the header.
 * @param out           Open destination file pointer for decoded output.
 * @param tree          Reconstructed Huffman tree for decoding.
 * @param source_size   Total number of original bytes to decode.
 * @return 0 on success, 1 on decoding or I/O error or NULL parameters.
 */
static int decompress_data(FILE* in, FILE* out, const HuffmanTree* tree, uint64_t source_size)
{
    if (!in || !out || !tree || !tree->root)
    {
        return 1;
    }

    BitReader reader;
    if (bit_reader_init(&reader, in) != 0)
    {
        return 1;
    }

    const Node* current = tree->root;
    uint64_t bytes_recovered = 0;

    while (bytes_recovered < source_size)
    {
        uint8_t bit = 0;
        if (bit_reader_read_bit(&reader, &bit) != 0)
        {
            return 1;
        }

        if (bit == 0)
        {
            current = current->left;
        }
        else
        {
            current = current->right;
        }

        if (!current)
        {
            return 1;
        }

        if (current->left == NULL && current->right == NULL)
        {
            if (fputc(current->character, out) == EOF)
            {
                return 1;
            }
            bytes_recovered++;
            current = tree->root;
        }
    }

    return 0;
}

/**
 * @brief Decompresses an archived file back to its original state using Huffman decoding.
 *
 * Orchestrates the complete decompression workflow:
 * 1. Calculate total archive file size for statistics.
 * 2. Read and deserialize the metadata header (file size and symbol frequencies).
 * 3. Rebuild the Huffman tree from frequencies.
 * 4. Decode the compressed bitstream to recover original bytes.
 * 5. Print decompression statistics to stdout.
 * @param input_path   Path to the compressed binary archive.
 * @param output_path  Path where the recovered original file will be written.
 * @return 0 on success, non-zero error code on failure.
 */
int dearchive_file(const char* input_path, const char* output_path)
{
    if (!input_path || !output_path)
    {
        return 1;
    }

    FILE* in = fopen(input_path, "rb");
    if (!in)
    {
        return 1;
    }

    // Calculate total archive file size to compute compressed payload statistics
    if (fseek(in, 0, SEEK_END) != 0)
    {
        fclose(in);
        return 1;
    }
    long total_size = ftell(in);
    if (total_size < 0)
    {
        fclose(in);
        return 1;
    }
    rewind(in);

    FILE* out = fopen(output_path, "wb");
    if (!out)
    {
        fclose(in);
        return 1;
    }

    // Read metadata header
    size_t frequencies[256];
    uint64_t source_size = 0;
    size_t metadata_size = 0;
    if (read_header(in, &source_size, frequencies, &metadata_size) != 0)
    {
        fclose(in);
        fclose(out);
        return 1;
    }

    // Validate size bounds
    if ((size_t)total_size < metadata_size)
    {
        fclose(in);
        fclose(out);
        return 1;
    }
    size_t compressed_size = (size_t)total_size - metadata_size;

    // Edge case: empty source file (0 bytes)
    if (source_size == 0)
    {
        printf("%zu\n%lu\n%zu\n", compressed_size, (unsigned long)source_size, metadata_size);
        fclose(in);
        fclose(out);
        return 0;
    }

    // Reconstruct Huffman tree
    HuffmanTree* tree = NULL;
    if (huffman_tree_build(frequencies, &tree) != 0)
    {
        fclose(in);
        fclose(out);
        return 1;
    }

    // Decompress bitstream
    if (decompress_data(in, out, tree, source_size) != 0)
    {
        huffman_tree_free(tree);
        fclose(in);
        fclose(out);
        return 1;
    }

    // Print decompression statistics (compressed, decompressed, metadata)
    printf("%zu\n%lu\n%zu\n", compressed_size, (unsigned long)source_size, metadata_size);

    // Cleanup
    huffman_tree_free(tree);
    fclose(in);
    fclose(out);
    return 0;
}