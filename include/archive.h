/**
 * @file archive.h
 * @brief File compression workflow, header/metadata serialization, and compression statistics tracking.
 *
 * This module handles the two-pass compression process: counting byte frequencies,
 * building the Huffman tree, serializing metadata, and writing the compressed bit stream.
 */

#ifndef HUFFMANPROJECT_JAVIER_FONTESBASABE_ARCHIVE_H
#define HUFFMANPROJECT_JAVIER_FONTESBASABE_ARCHIVE_H


/**
 * @brief Archives an input file into an output file using Huffman coding.
 *
 * Performs a two-pass compression: the first pass counts byte frequencies,
 * and the second pass writes the Huffman-encoded bit stream to the output file.
 * Compression statistics are printed to stdout upon success.
 * @param input_path   Path to the source file to compress.
 * @param output_path  Path to the compressed destination file.
 * @return 0 on success, non-zero error code on failure.
 */
int archive_file(const char* input_path, const char* output_path);

#endif // HUFFMANPROJECT_JAVIER_FONTESBASABE_ARCHIVE_H
