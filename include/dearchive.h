/**
 * @file dearchive.h
 * @brief File decompression workflow, header/metadata deserialization, and decompression statistics tracking.
 *
 * This module handles the decompression process: reading the archive header to reconstruct
 * the Huffman tree, decoding the bitstream bit-by-bit, and writing the original bytes to the output file.
 */

#ifndef HUFFMANPROJECT_JAVIER_FONTESBASABE_DEARCHIVE_H
#define HUFFMANPROJECT_JAVIER_FONTESBASABE_DEARCHIVE_H


/**
 * @brief Decompresses an archived file back to its original state using Huffman decoding.
 *
 * Reads the metadata header to reconstruct the Huffman tree, then traverses the tree
 * bit-by-bit using BitReader to write decoded bytes to the destination file.
 * Decompression statistics are printed to stdout upon success.
 * @param input_path   Path to the compressed binary archive.
 * @param output_path  Path where the recovered original file will be written.
 * @return 0 on success, non-zero error code on failure.
 */
int dearchive_file(const char* input_path, const char* output_path);

#endif // HUFFMANPROJECT_JAVIER_FONTESBASABE_DEARCHIVE_H
