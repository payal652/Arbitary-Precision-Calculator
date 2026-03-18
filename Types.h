#ifndef TYPES_H
#define TYPES_H

#define SUCCESS 1
#define FAILURE 0

typedef struct Dlist  // Doubly linked list node
{
    int data;    // store integer data in the node
    struct Dlist *prev;   // pointer to the previous node
    struct Dlist *next;   // pointer to the next node
}Dlist;

#endif



