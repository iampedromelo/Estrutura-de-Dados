#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "huffman.h"

static t_huff_node* create_node(unsigned char symbol, int freq, t_huff_node *left, t_huff_node *right) {
    t_huff_node *node = malloc(sizeof(t_huff_node));
    node->symbol = symbol;
    node->freq = freq;
    node->left = left;
    node->right = right;
    return node;
}

static void destroy_nodes(t_huff_node *node) {
    if (node != NULL) {
        destroy_nodes(node->left);
        destroy_nodes(node->right);
        free(node);
    }
}

static void reset_codes(t_huffman *huffman) {
    for (int i = 0; i < ALPHABET_SIZE; i++) {
        huffman->codes[i][0] = '\0';
    }
}

t_huffman* create_huffman() {
    t_huffman *huffman = malloc(sizeof(t_huffman));
    if (huffman == NULL) {
        return NULL;
    }

    huffman->root = NULL;
    huffman->symbol_count = 0;
    for (int i = 0; i < ALPHABET_SIZE; i++) {
        huffman->frequencies[i] = 0;
    }
    reset_codes(huffman);

    return huffman;
}

void clear_huffman(t_huffman *huffman) {
    if (huffman == NULL) {
        return;
    }

    destroy_nodes(huffman->root);
    huffman->root = NULL;
    huffman->symbol_count = 0;

    for (int i = 0; i < ALPHABET_SIZE; i++) {
        huffman->frequencies[i] = 0;
    }
    reset_codes(huffman);
}

void destroy_huffman(t_huffman *huffman) {
    if (huffman == NULL) {
        return;
    }
    destroy_nodes(huffman->root);
    free(huffman);
}

void add_frequency(t_huffman *huffman, unsigned char symbol, int freq) {
    if (huffman == NULL || freq < 0) {
        return;
    }
    huffman->frequencies[symbol] = freq;
}

static int comes_before(t_huff_node *a, t_huff_node *b) {
    if (a->freq != b->freq) {
        return a->freq < b->freq;
    }
    return a->symbol < b->symbol;
}

static void insert_sorted_node(t_huff_node **list, int *size, t_huff_node *node) {
    int i = *size - 1;
    while (i >= 0 && comes_before(node, list[i])) {
        list[i + 1] = list[i];
        i--;
    }
    list[i + 1] = node;
    (*size)++;
}

static t_huff_node* remove_smallest_node(t_huff_node **list, int *size) {
    t_huff_node *smallest = list[0];
    for (int i = 0; i < *size - 1; i++) {
        list[i] = list[i + 1];
    }
    (*size)--;
    return smallest;
}

static void build_codes_rec(t_huff_node *node, char *prefix, int depth, char codes[ALPHABET_SIZE][ALPHABET_SIZE]) {
    if (node == NULL) {
        return;
    }

    if (node->left == NULL && node->right == NULL) {
        if (depth == 0) {
            codes[node->symbol][0] = '0';
            codes[node->symbol][1] = '\0';
        } else {
            for (int i = 0; i < depth; i++) {
                codes[node->symbol][i] = prefix[i];
            }
            codes[node->symbol][depth] = '\0';
        }
        return;
    }

    prefix[depth] = '0';
    build_codes_rec(node->left, prefix, depth + 1, codes);

    prefix[depth] = '1';
    build_codes_rec(node->right, prefix, depth + 1, codes);
}

void calculate_codes(t_huffman *huffman) {
    if (huffman == NULL) {
        return;
    }

    destroy_nodes(huffman->root);
    huffman->root = NULL;
    huffman->symbol_count = 0;
    reset_codes(huffman);

    t_huff_node *priority_list[ALPHABET_SIZE];
    int list_size = 0;

    for (int i = 0; i < ALPHABET_SIZE; i++) {
        if (huffman->frequencies[i] > 0) {
            t_huff_node *leaf = create_node((unsigned char)i, huffman->frequencies[i], NULL, NULL);
            insert_sorted_node(priority_list, &list_size, leaf);
            huffman->symbol_count++;
        }
    }

    if (list_size == 0) {
        return;
    }

    while (list_size > 1) {
        t_huff_node *left = remove_smallest_node(priority_list, &list_size);
        t_huff_node *right = remove_smallest_node(priority_list, &list_size);

        t_huff_node *parent = create_node(0, left->freq + right->freq, left, right);
        insert_sorted_node(priority_list, &list_size, parent);
    }

    huffman->root = priority_list[0];

    char prefix[ALPHABET_SIZE];
    build_codes_rec(huffman->root, prefix, 0, huffman->codes);
}

void print_table(t_huffman *huffman) {
    if (huffman == NULL || huffman->root == NULL) {
        return;
    }

    for (int i = 0; i < ALPHABET_SIZE; i++) {
        if (huffman->codes[i][0] != '\0') {
            printf("%c com frequencia %d codificado como %s\n", (char)i, huffman->frequencies[i], huffman->codes[i]);
        }
    }
}

static int calculate_min_fixed_bits(int symbol_count) {
    int bits = 1;
    int capacity = 2;

    while (capacity < symbol_count) {
        capacity = capacity * 2;
        bits++;
    }

    return bits;
}

void encode_text(t_huffman *huffman, char *text) {
    if (huffman == NULL || huffman->root == NULL || text == NULL) {
        return;
    }

    int text_len = strlen(text);
    if (text_len == 0) {
        return;
    }

    for (int i = 0; i < text_len; i++) {
        unsigned char c = (unsigned char)text[i];
        if (huffman->codes[c][0] == '\0') {
            return;
        }
    }

    int coded_bits = 0;
    for (int i = 0; i < text_len; i++) {
        unsigned char c = (unsigned char)text[i];
        printf("%s", huffman->codes[c]);
        coded_bits += strlen(huffman->codes[c]);
    }

    int bits_8 = text_len * 8;
    int min_bits = calculate_min_fixed_bits(huffman->symbol_count);
    int bits_min = text_len * min_bits;

    double rate_8 = ((double)coded_bits / bits_8) * 100.0;
    double rate_min = ((double)coded_bits / bits_min) * 100.0;

    printf(" %.2f%% %.2f%%\n", rate_8, rate_min);
}

void decode_bits(t_huffman *huffman, char *bits) {
    if (huffman == NULL || huffman->root == NULL || bits == NULL) {
        return;
    }

    if (huffman->root->left == NULL && huffman->root->right == NULL) {
        for (int i = 0; bits[i] != '\0'; i++) {
            if (bits[i] == '0') {
                printf("%c", huffman->root->symbol);
            }
        }
        printf("\n");
        return;
    }

    t_huff_node *current = huffman->root;
    for (int i = 0; bits[i] != '\0'; i++) {
        if (bits[i] == '0') {
            current = current->left;
        } else if (bits[i] == '1') {
            current = current->right;
        }

        if (current != NULL && current->left == NULL && current->right == NULL) {
            printf("%c", current->symbol);
            current = huffman->root;
        }
    }
    printf("\n");
}
