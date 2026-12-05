#ifndef _TREE_H_
#define _TREE_H_

#include <stdio.h>
#include <stdlib.h>

typedef struct tree
{
    int val;
    int nb_nodes;
    struct tree** nodes;
}Tree;

Tree create_root();

Tree* create_node(int val);

void tab_to_nodes(int tab[], int tab_size, Tree* tree);

void free_tree(Tree* tree);




#endif