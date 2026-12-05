#include <stdio.h>
#include <stdlib.h>
#include "tree.h"


Tree create_root()
{
    Tree t = {0,0,NULL};
    return t;
}

Tree* create_node(int val)
{
    Tree* node = malloc(sizeof(Tree));
    if(node == NULL)
    {
        fprintf(stderr,"erreur allocation dynamique, tree\n");
        return NULL;
    }
    node->val = val;
    node->nb_nodes = 0;
    node->nodes = NULL;
    return node;
}

void tab_to_nodes(int tab[], int tab_size, Tree* tree)
{
    tree->nb_nodes = tab_size;
    tree->nodes = malloc(sizeof(Tree*)*tab_size);
    if(tree->nodes == NULL)
    {
        fprintf(stderr,"erreur allocation dynamique, tree\n");
        return;
    }
    for(int i = 0; i < tab_size; i++)
    {
        Tree* t = create_node(tab[i]);
        tree->nodes[i] = t;
    }
}

void free_tree(Tree* tree)
{
    if(tree->nodes == NULL)
    {
        free(tree);
        return;
    }
    for(int i = 0; i<tree->nb_nodes ;i++)
    {
        free_tree(tree->nodes[i]);
    }
    free(tree->nodes);
    free(tree);
}