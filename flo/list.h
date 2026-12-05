#ifndef _LIST_H_
#define _LIST_H_

#include <stdlib.h>
#include <stdio.h>
#include <string.h>

typedef struct node
{
    char* val;
    struct node* next;
}Node;

typedef struct list
{
    int len;
    Node* node;
}List;

List create_list();

void push_front(List* lst, char* val);

char* pop_back(List* lst);

char* pop_front(List* lst);

void destroy(List* lst);

#endif