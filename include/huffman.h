/**
 * @file huffman.h
 * @brief Data structures and functions for the Huffman compression algorithm.
 *
 * This module provides the fundamental data structures for the Huffman
 * coding algorithm, including tree nodes, the complete Huffman tree, and
 * a min-heap-based priority queue. It also declares the functions to build
 * and free the Huffman tree from a frequency table.
 */

#include <stddef.h>

#ifndef HUFFMANPROJECT_JAVIER_FONTESBASABE_HUFFMAN_H
#define HUFFMANPROJECT_JAVIER_FONTESBASABE_HUFFMAN_H

/**
 * @brief Huffman tree node.
 *
 * Each node represents a character with its occurrence frequency or an
 * internal node created during tree construction. Leaf nodes store a
 * valid character, while internal nodes link two subtrees (left and right).
 */
typedef struct Node {
    unsigned char character;  /**< Character stored in leaf nodes. */
    size_t frequency;         /**< Occurrence frequency of the character or sum of subtree frequencies. */
    struct Node* left;        /**< Pointer to the left child (bit code 0). */
    struct Node* right;       /**< Pointer to the right child (bit code 1). */
} Node;

/**
 * @brief Complete Huffman tree.
 *
 * Contains the root of the Huffman coding binary tree and the total
 * number of leaf nodes (unique characters) it comprises.
 */
typedef struct HuffmanTree {
    Node* root;  /**< Root of the Huffman tree. */
    size_t size; /**< Number of unique characters (leaf nodes) in the tree. */
} HuffmanTree;

/**
 * @brief Priority queue implemented as a min-heap.
 *
 * Used during Huffman tree construction to keep nodes ordered by frequency
 * from lowest to highest, allowing efficient extraction of the lowest-
 * frequency node at each iteration.
 */
typedef struct MinHeap {
    Node** heap;     /**< Dynamic array of node pointers forming the heap. */
    size_t size;     /**< Number of elements currently in the heap. */
    size_t capacity; /**< Maximum capacity of the array before resizing is needed. */
} MinHeap;

/**
 * @brief A single Huffman code for one character.
 *
 * Stores the binary code as a null-terminated string of '0' and '1' characters
 * and the length of the code in bits.
 */
typedef struct HuffmanCode {
    char bits[256];  /**< Binary code string (e.g., "10110"). */
    size_t length;   /**< Length of the code in bits. */
} HuffmanCode;

/**
 * @brief Lookup table mapping each byte value to its Huffman code.
 *
 * Contains entries for all 256 possible byte values. Only the entries
 * for characters present in the source file will have non-zero lengths.
 */
typedef struct HuffmanCodeTable {
    HuffmanCode codes[256];  /**< Array of codes indexed by byte value. */
} HuffmanCodeTable;


/**
 * @brief Initializes a new priority queue (min-heap).
 *
 * Allocates memory for the MinHeap structure and its internal array with
 * the specified capacity.
 *
 * @param capacity Initial capacity of the heap (maximum number of nodes).
 * @param out_heap Pointer where the initialized heap will be stored.
 * @return 0 on success, 1 if capacity is invalid or allocation fails.
 */
int init_heap(size_t capacity, MinHeap** out_heap);



/**
 * @brief Inserts a node into the priority queue while maintaining the heap property.
 *
 * Adds the node to the end of the array and bubbles it up until the
 * min-heap property is restored (the parent always has a frequency less
 * than or equal to its children).
 *
 * @param heap Pointer to the priority queue.
 * @param node Pointer to the node to insert.
 * @return 0 on success, 1 if parameters are invalid or the heap is full.
 */
int insert_heap(MinHeap *heap, Node* node);

/**
 * @brief Extracts the lowest-frequency node from the heap.
 *
 * Removes and returns the root node (minimum) of the heap, replacing it
 * with the last element and restoring the heap property.
 *
 * @param heap Pointer to the priority queue.
 * @param out_node Pointer where the extracted node will be stored.
 * @return 0 on success, 1 if the heap is empty or parameters are invalid.
 */
int extract_min(MinHeap* heap, Node** out_node);

/**
 * @brief Returns the lowest-frequency node without removing it from the heap.
 *
 * Allows inspection of the minimum element (root) without modifying the
 * heap structure.
 *
 * @param heap Pointer to the priority queue.
 * @param out_node Pointer where the inspected node will be stored.
 * @return 0 on success, 1 if the heap is empty or parameters are invalid.
 */
int top(MinHeap* heap, Node** out_node);

/**
 * @brief Frees the memory associated with a priority queue.
 *
 * Frees the internal array and the MinHeap structure. It does not free
 * the individual nodes stored in the heap; that responsibility belongs
 * to the caller.
 *
 * @param heap Pointer to the priority queue to free. If NULL, nothing is done.
 */
void free_heap(MinHeap* heap);

/**
 * @brief Builds a Huffman tree from a frequency table.
 *
 * Uses a priority queue to iteratively combine the two lowest-frequency
 * nodes until a single complete binary tree is formed. The resulting
 * tree enables variable-length codes where more frequent characters have
 * shorter codes.
 *
 * @param frequencies Array of 256 entries with the frequency of each possible byte.
 * @param out_tree Pointer where the constructed Huffman tree will be stored.
 * @return 0 on success, 1 if parameters are invalid or allocation fails.
 */
int huffman_tree_build(const size_t *frequencies, HuffmanTree **out_tree);

/**
 * @brief Frees all memory associated with a Huffman tree.
 *
 * Traverses the tree in post-order and frees each individual node,
 * finally freeing the HuffmanTree structure.
 *
 * @param tree Pointer to the Huffman tree to free. If NULL, nothing is done.
 */
void huffman_tree_free(HuffmanTree *tree);

/**
 * @brief Generates Huffman codes for all characters present in the tree.
 *
 * Traverses the built Huffman tree and produces a code table where each
 * character maps to its variable-length binary code string.
 *
 * @param tree      Pointer to the built Huffman tree.
 * @param out_table Pointer to the table structure to populate.
 * @return 0 on success, 1 on invalid arguments or empty tree.
 */
int huffman_generate_codes(const HuffmanTree* tree, HuffmanCodeTable* out_table);

#endif //HUFFMANPROJECT_JAVIER_FONTESBASABE_HUFFMAN_H
