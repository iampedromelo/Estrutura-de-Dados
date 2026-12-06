//Integrante: Pedro Henrique Rocha Melo
#include <stdio.h>
#include <stdlib.h>
#include "binary_tree.h"

t_node* create_node(char item) {
    t_node *node = malloc(sizeof(t_node));
    node->item = item;
    node->left = NULL;
    node->right = NULL;
    return node;
}

void destroy_nodes(t_node *node) {
    if (node != NULL) {
        destroy_nodes(node->left);
        destroy_nodes(node->right);
        free(node);
    }
}

void destroy_tree(t_binary_tree *tree) {
    if (tree != NULL) {
        destroy_nodes(tree->root);
        free(tree);
    }
}

t_node* parse_node(char *expr, int *pos, int *error) {
    if (expr[*pos] != '(') {
        *error = 1;
        return NULL;
    }
    (*pos)++;

    if (expr[*pos] == ')') {
        (*pos)++;
        return NULL;
    }

    char item = expr[*pos];
    if (item == '\0' || item == '(' || item == ')' || item == ',') {
        *error = 1;
        return NULL;
    }
    (*pos)++;

    if (expr[*pos] != ',') {
        *error = 1;
        return NULL;
    }
    (*pos)++;

    t_node *node = create_node(item);
    node->left = parse_node(expr, pos, error);

    if (*error || expr[*pos] != ',') {
        *error = 1;
        destroy_nodes(node);
        return NULL;
    }
    (*pos)++;

    node->right = parse_node(expr, pos, error);

    if (*error || expr[*pos] != ')') {
        *error = 1;
        destroy_nodes(node);
        return NULL;
    }
    (*pos)++;

    return node;
}

t_binary_tree* create(char *expr) {
    char clean[1024];
    int j = 0;

    for (int i = 0; expr[i] != '\0' && j < 1023; i++) {
        if (expr[i] != ' ' && expr[i] != '\n' && expr[i] != '\r' && expr[i] != '\t') {
            clean[j++] = expr[i];
        }
    }
    clean[j] = '\0';

    int pos = 0;
    int error = 0;
    t_node *root = parse_node(clean, &pos, &error);

    if (error || clean[pos] != '\0') {
        destroy_nodes(root);
        return NULL;
    }

    t_binary_tree *tree = malloc(sizeof(t_binary_tree));
    tree->root = root;
    return tree;
}

void print_tree_rec(t_node *node, int level) {
    if (node == NULL) {
        return;
    }

    print_tree_rec(node->right, level + 1);

    for (int i = 0; i < level; i++) {
        printf("   ");
    }
    printf("%c\n", node->item);

    print_tree_rec(node->left, level + 1);
}

void print_tree(t_binary_tree *tree) {
    if (tree != NULL) {
        print_tree_rec(tree->root, 0);
    }
}

void pre_order(t_node *node) {
    if (node != NULL) {
        printf("%c ", node->item);
        pre_order(node->left);
        pre_order(node->right);
    }
}

void in_order(t_node *node) {
    if (node != NULL) {
        in_order(node->left);
        printf("%c ", node->item);
        in_order(node->right);
    }
}

void post_order(t_node *node) {
    if (node != NULL) {
        post_order(node->left);
        post_order(node->right);
        printf("%c ", node->item);
    }
}

t_node* search_node(t_node *node, char item) {
    if (node == NULL) {
        return NULL;
    }
    if (node->item == item) {
        return node;
    }

    t_node *found = search_node(node->left, item);
    if (found != NULL) {
        return found;
    }

    return search_node(node->right, item);
}

int node_height(t_node *node) {
    if (node == NULL) {
        return -1;
    }

    int left_h = node_height(node->left);
    int right_h = node_height(node->right);

    if (left_h > right_h) {
        return 1 + left_h;
    }
    return 1 + right_h;
}

int height(t_binary_tree *tree, char item) {
    if (tree == NULL) {
        return -1;
    }
    t_node *target = search_node(tree->root, item);
    return node_height(target);
}
