/**
 * @file huffman.c
 * @brief Implementation of the Huffman compression algorithm.
 *
 * This file implements the data structures and functions declared in
 * huffman.h, including the min-heap priority queue, Huffman tree
 * construction, and code table generation.
 */

#include <stdlib.h>
#include <stddef.h>
#include <string.h>

#include "../include/huffman.h"


/**
 * @brief Restores the min-heap property by moving a node down the heap.
 *
 * Starting from the given index, swaps the node with its smaller child
 * repeatedly until the min-heap property is restored (parent frequency
 * is less than or equal to children frequencies).
 *
 * @param heap Pointer to the priority queue.
 * @param index Starting index in the heap array.
 * @return 0 on success, 1 if heap is NULL.
 */
static int heapify_down(MinHeap* heap, int index)
{
    if (!heap)
    {
        return 1;
    }
    Node* current = heap->heap[index];

    while ((index * 2 + 1) < (int)heap->size)
    {
        int left = index * 2 + 1;
        int right = index * 2 + 2;
        int smallest = left;

        if (right < (int)heap->size && heap->heap[right]->frequency < heap->heap[left]->frequency)
        {
            smallest = right;
        }

        if (current->frequency <= heap->heap[smallest]->frequency)
        {
            break;
        }

        heap->heap[index] = heap->heap[smallest];

        index = smallest;
    }

    heap->heap[index] = current;

    return 0;
}

/**
 * @brief Restores the min-heap property by moving a node up the heap.
 *
 * Starting from the given index, swaps the node with its parent
 * repeatedly until the min-heap property is restored (parent frequency
 * is less than or equal to the child frequency).
 *
 * @param heap Pointer to the priority queue.
 * @param index Starting index in the heap array.
 * @param node Pointer to the node being inserted.
 * @return 0 on success, 1 if parameters are invalid.
 */
static int heapify_up(MinHeap* heap, int index, Node* node)
{
    if (!heap || !node)
    {
        return 1;
    }

    while (index > 0)
    {
        int parent_idx = (index - 1) / 2;
        if (heap->heap[parent_idx]->frequency <= node->frequency)
        {
            break;
        }


        heap->heap[index] = heap->heap[parent_idx];
        index = parent_idx;
    }
    heap->heap[index] = node;
    return 0;
}

/**
 * @brief Frees a single Huffman tree node and its subtrees.
 *
 * Recursively traverses the tree in post-order, freeing the left child,
 * right child, and finally the node itself.
 *
 * @param node Pointer to the node to free. If NULL, nothing is done.
 */
static void free_node(Node *node)
{
    if (!node)
    {
        return;
    }
    free_node(node->left);
    free_node(node->right);
    free(node);
}

/**
 * @brief Frees all nodes stored in the heap and the heap structure itself.
 *
 * Iterates over all elements in the heap array, freeing each node
 * (including its subtrees), and then frees the heap structure.
 *
 * @param heap Pointer to the priority queue to free. If NULL, nothing is done.
 */
static void free_heap_nodes_and_heap(MinHeap *heap)
{
    if (!heap)
    {
        return;
    }
    for (size_t i = 0; i < heap->size; i++)
    {
        free_node(heap->heap[i]);
    }
    free_heap(heap);
}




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
int init_heap(size_t capacity, MinHeap** out_heap)
{
    if (capacity == 0 || !out_heap)
    {
        return 1;
    }

    *out_heap = (MinHeap*)malloc(sizeof(MinHeap));

    if (!*out_heap)
    {
        return 1;
    }

    (*out_heap)->heap = (Node**)malloc(capacity * sizeof(Node*));
    if (!(*out_heap)->heap)
    {
        free(*out_heap);
        return 1;
    }

    (*out_heap)->capacity = capacity;
    (*out_heap)->size = 0;

    return 0;
}

/**
 * @brief Inserts a node into the priority queue while maintaining the heap property.
 *
 * Adds the node to the end of the array and bubbles it up until the
 * min-heap property is restored. If the heap is full, the internal array
 * is automatically resized (doubled) to accommodate the new node.
 *
 * @param heap Pointer to the priority queue.
 * @param node Pointer to the node to insert.
 * @return 0 on success, 1 if parameters are invalid or allocation fails.
 */
int insert_heap(MinHeap* heap, Node* node)
{
    if (!heap || !node)
    {
        return 1;
    }
    if (heap->size >= heap->capacity)
    {
        size_t new_capacity = heap->capacity == 0 ? 4 : heap->capacity * 2;
        Node** new_array = realloc(heap->heap, new_capacity * sizeof(Node*));
        if (!new_array)
        {
            return 1; // realloc failed, but heap and heap->heap remain valid
        }
        heap->heap = new_array;
        heap->capacity = new_capacity;
    }


    int index = (int)heap->size;
    heap->size++;

    return heapify_up(heap, index, node);
}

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
int extract_min(MinHeap* heap, Node** out_node)
{
    if (!heap || !out_node || heap->size == 0)
    {
        return 1;
    }


    *out_node = heap->heap[0];

    heap->size--;

    if (heap->size == 0)
    {
        return 0;
    }
    heap->heap[0] = heap->heap[heap->size];

    return heapify_down(heap, 0);

}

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
int top(MinHeap* heap, Node** out_node)
{
    if (!heap || !out_node || heap->size == 0)
    {
        return 1;
    }
    *out_node = heap->heap[0];
    return 0;
}

/**
 * @brief Frees the memory associated with a priority queue.
 *
 * Frees the internal array and the MinHeap structure. It does not free
 * the individual nodes stored in the heap; that responsibility belongs
 * to the caller.
 *
 * @param heap Pointer to the priority queue to free. If NULL, nothing is done.
 */
void free_heap(MinHeap* heap)
{
    if (!heap)
    {
        return;
    }
    if (heap->heap)
    {
        free(heap->heap);
    }
    free(heap);
}

/**
 * @brief Builds a Huffman tree from a frequency table.
 *
 * Uses a priority queue to iteratively combine the two lowest-frequency
 * nodes until a single complete binary tree is formed. Handles the edge
 * case where only one unique character exists by creating a wrapper root
 * node.
 *
 * @param frequencies Array of 256 entries with the frequency of each possible byte.
 * @param out_tree Pointer where the constructed Huffman tree will be stored.
 * @return 0 on success, 1 if parameters are invalid or allocation fails.
 */
int huffman_tree_build(const size_t *frequencies, HuffmanTree **out_tree)
{
    if (!out_tree || !frequencies)
    {
        return 1;
    }

    HuffmanTree *tree = (HuffmanTree*)malloc(sizeof(HuffmanTree));
    if (!tree)
    {
        return 1;
    }

    MinHeap* heap = NULL;
    if (init_heap(256, &heap) != 0)
    {
        free(tree);
        return 1;
    }



    for (size_t i = 0; i < 256; i++)
    {
        if (frequencies[i] == 0)
        {
            continue;
        }

        Node* node = malloc(sizeof(Node));
        if (!node)
        {
            free_heap_nodes_and_heap(heap);
            free(tree);
            return 1;
        }

        node->frequency = frequencies[i];
        node->character = i;
        node->left = NULL;
        node->right = NULL;

        if (insert_heap(heap, node) != 0)
        {
            free(node);
            free_heap_nodes_and_heap(heap);
            free(tree);
            return 1;
        }

    }


    while (heap->size > 1)
    {
        Node* left = NULL;
        Node* right = NULL;
        extract_min(heap, &right);
        extract_min(heap, &left);

        Node* mix = malloc(sizeof(Node));
        if (!mix)
        {
            free_node(left);
            free_node(right);
            free_heap_nodes_and_heap(heap);
            free(tree);
            return 1;
        }

        mix->frequency = left->frequency + right->frequency;

        mix->left = left;
        mix->right = right;

        if (insert_heap(heap, mix) != 0)
        {
            free_node(mix);
            free_heap_nodes_and_heap(heap);
            free(tree);
            return 1;
        }


    }

    // Case: only one char in the file
    if (heap->size == 1)
    {
        extract_min(heap, &tree->root);
        if (tree->root->left == NULL && tree->root->right == NULL)
        {

            Node* new_root = malloc(sizeof(Node));

            if (!new_root)
            {
                free_node(tree->root);
                free_heap(heap);
                free(tree);
                return 1;
            }

            new_root->right = NULL;
            new_root->left = tree->root;
            new_root->frequency = new_root->left->frequency;
            tree->root = new_root;

        }

    }
    else
    {
        tree->root = NULL;
    }

    *out_tree = tree;
    free_heap(heap);
    return 0;


}

/**
 * @brief Frees all memory associated with a Huffman tree.
 *
 * Traverses the tree in post-order and frees each individual node,
 * finally freeing the HuffmanTree structure.
 *
 * @param tree Pointer to the Huffman tree to free. If NULL, nothing is done.
 */
void huffman_tree_free(HuffmanTree *tree)
{
    if (!tree)
    {
        return;
    }
    free_node(tree->root);
    free(tree);
}



/**
 * @brief Recursively traverses the Huffman tree to generate codes.
 *
 * Walks the tree from root to leaves, building a binary code string
 * (prefix) by appending '0' for left edges and '1' for right edges.
 * When a leaf node is reached, the generated code is stored in the
 * code table.
 *
 * @param table Pointer to the code table to populate.
 * @param node Pointer to the current tree node being visited.
 * @param prefix Buffer that accumulates the binary code string.
 * @param depth Current depth in the tree (index in the prefix buffer).
 */
static void visit_child(HuffmanCodeTable *table, const Node *node, char *prefix, size_t depth)
{
    if (!node)
    {
        return;
    }

    // Leaf node: store the generated code
    if (node->left == NULL && node->right == NULL)
    {
        prefix[depth] = '\0';
        strncpy(table->codes[node->character].bits, prefix, sizeof(table->codes[node->character].bits) - 1);
        table->codes[node->character].bits[sizeof(table->codes[node->character].bits) - 1] = '\0';
        table->codes[node->character].length = depth;
        return;
    }

    // Traverse left (bit '0')
    if (node->left != NULL)
    {
        prefix[depth] = '0';
        visit_child(table, node->left, prefix, depth + 1);
    }

    // Traverse right (bit '1')
    if (node->right != NULL)
    {
        prefix[depth] = '1';
        visit_child(table, node->right, prefix, depth + 1);
    }
}

/**
 * @brief Generates Huffman codes for all characters present in the tree.
 * @param tree Pointer to the built Huffman tree.
 * @param out_table Pointer to the table structure to populate.
 * @return 0 on success, 1 on invalid arguments or empty tree.
 */
int huffman_generate_codes(const HuffmanTree *tree, HuffmanCodeTable *out_table)
{
    if (!tree || !out_table || !tree->root)
    {
        return 1;
    }

    // Initialize the table memory to zero
    memset(out_table, 0, sizeof(HuffmanCodeTable));

    char prefix_buffer[256];
    visit_child(out_table, tree->root, prefix_buffer, 0);

    return 0;
}