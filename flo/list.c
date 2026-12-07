#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include "list.h"

List create_list()
{
    List l = {0,NULL};
    return l;
}

void push_front(List* lst, ltype val)
{
    if(val == NULL)
        return;
    int chr_len = strlen(val);
    ltype new_val = malloc(sizeof(ltype)*chr_len);
    if(new_val == NULL)
    {
        fprintf(stderr,"erreur allocation memoire\n");
        return;
    }


    strcpy(new_val,val);

    Node* n = malloc(sizeof(Node));
    if(n == NULL)
    {
        fprintf(stderr,"erreur allocation memoire\n");
        return;
    }
    n->val = new_val;
    n->next = lst->node;
    lst->node = n;
    lst->len +=1;
}

ltype pop_back(List* lst)
{
    if(lst->node == NULL)
        return NULL;
    if(lst->node->next == NULL)
    {
        ltype v = lst->node->val;
        free(lst->node);
        lst->node = NULL;
        lst->len = 0;
        return v;
    }
    Node* n = lst->node;

    while(n->next->next != NULL){n = n->next;}
    
    Node* tmp = n->next;
    n->next = NULL;
    ltype v = tmp->val;
    free(tmp);
    lst->len -= 1;
    return v; 
}

ltype pop_front(List* lst)
{
    if(lst->node == NULL)
        return NULL;

    ltype v = lst->node->val;
    Node* tmp = lst->node;
    lst->node = tmp->next;
    free(tmp);
    lst->len -=1;
    return v;
}

void destroy(List* lst)
{
    if(lst == NULL || lst->node == NULL)
        return;
    Node* n = lst->node;
    while(n!= NULL)
    {
        Node * tmp = n->next;
        free(n->val);
        free(n);
        n = tmp;
    }
    lst->len = 0;
    lst->node = NULL;
}
