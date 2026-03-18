#ifndef DLL_H
#define DLL_H

#include "types.h"

/* Insert a new node at the begining of the list */
int dl_insert_first(Dlist **head, Dlist **tail, int data);

/* Insert a new node at the end of the list */
int dl_insert_last(Dlist **head, Dlist **tail, int data);

/* Delete the last node of the list */
int dl_delete_last(Dlist **head, Dlist **tail);

int dl_delete_list(Dlist **head, Dlist **tail);

int dl_delete_first(Dlist **head, Dlist **tail);

/* print the list */
void print_list(Dlist *head);

int list_length(Dlist *head);

#endif
