#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "huffman.h"

int main() {
    t_huffman *huffman = create_huffman();
    if (huffman == NULL) {
        return 1;
    }

    char command[32];
    char buffer[4096];

    while (scanf("%31s", command) == 1) {

        if (strcmp(command, "add") == 0) {
            char symbol;
            int freq;
            if (scanf(" %c %d", &symbol, &freq) == 2) {
                add_frequency(huffman, (unsigned char)symbol, freq);
            }
        } else if (strcmp(command, "calc") == 0) {
            calculate_codes(huffman);
        } else if (strcmp(command, "print") == 0) {
            print_table(huffman);
        } else if (strcmp(command, "cod") == 0) {
            if (scanf("%4095s", buffer) == 1) {
                encode_text(huffman, buffer);
            }
        } else if (strcmp(command, "dec") == 0) {
            if (scanf("%4095s", buffer) == 1) {
                decode_bits(huffman, buffer);
            }
        } else if (strcmp(command, "clear") == 0) {
            clear_huffman(huffman);
        } else if (strcmp(command, "exit") == 0) {
            break;
        }
    }

    destroy_huffman(huffman);
    return 0;
}
