#include "header.h"

typedef struct 
{
    uint32_t data;
    node *prev;
    node *next;
} node;

node * insert_after(node *head, uint32_t val)
{
    if(!head)
        return NULL;

    node *new_node = (node *)malloc(sizeof(node));
    if(new_node == NULL)
        return NULL;
    
    new_node->data = val;

    new_node->prev = head;
    new_node->next = head->next;

    if(new_node->next != NULL)
    {
        head->next->prev = new_node;
    }

    head->next = new_node;

    return head;
}

node * delete_node(node *head)
{
    if(head == NULL)
        return NULL;

    if(head->prev != NULL)
    {
        head->prev->next = head->next;
    }

    if(head->next != NULL)
    {
        head->next->prev = head->prev;
    }

    return head;
}