#ifndef HUFFMAN_H
#define HUFFMAN_H

#define ALPHABET_SIZE 256

typedef struct _huff_node {
    unsigned char symbol;
    int freq;
    struct _huff_node *left;
    struct _huff_node *right;
} t_huff_node;

typedef struct {
    int frequencies[ALPHABET_SIZE];
    char codes[ALPHABET_SIZE][ALPHABET_SIZE];
    int symbol_count;
    t_huff_node *root;
} t_huffman;

t_huffman* create_huffman();
void destroy_huffman(t_huffman *huffman);
void clear_huffman(t_huffman *huffman);

void add_frequency(t_huffman *huffman, unsigned char symbol, int freq);
void calculate_codes(t_huffman *huffman);
void print_table(t_huffman *huffman);
void encode_text(t_huffman *huffman, char *text);
void decode_bits(t_huffman *huffman, char *bits);

#endif
