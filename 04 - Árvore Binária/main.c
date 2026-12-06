//Integrante: Pedro Henrique Rocha Melo
#include <stdio.h>
#include <stdlib.h>
#include "binary_tree.h"

int main() {
    char expression[1024];

    printf("Digite a expressão da árvore: ");
    if (fgets(expression, sizeof(expression), stdin) == NULL) {
        printf("invalid\n");
        return 1;
    }

    t_binary_tree *tree = create(expression);
    if (tree == NULL) {
        printf("invalid\n");
        return 0;
    }

    printf("\nÁrvore:\n");
    print_tree(tree);

    printf("\nPré-ordem: ");
    pre_order(tree->root);
    printf("\n");

    printf("In-ordem:  ");
    in_order(tree->root);
    printf("\n");

    printf("Pós-ordem: ");
    post_order(tree->root);
    printf("\n");

    if (tree->root != NULL) {
        printf("Altura da raiz (%c): %d\n", tree->root->item, height(tree, tree->root->item));
    }

    destroy_tree(tree);
    return 0;
}
