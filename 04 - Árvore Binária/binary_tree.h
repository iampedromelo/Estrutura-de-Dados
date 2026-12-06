#ifndef BINARY_TREE_H
#define BINARY_TREE_H

typedef struct _node {
    char item;
    struct _node *left;
    struct _node *right;
} t_node;

typedef struct {
    t_node *root;
} t_binary_tree;

t_binary_tree* create(char *expr);
t_node* create_node(char item);
void print_tree(t_binary_tree *tree);
void pre_order(t_node *node);
void in_order(t_node *node);
void post_order(t_node *node);
int height(t_binary_tree *tree, char item);
void destroy_tree(t_binary_tree *tree);

#endif
