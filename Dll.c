#include<stdio.h>
#include<stdlib.h>
#include "Dll.h"

int dl_insert_first(Dlist **head, Dlist **tail, int data)
{
    Dlist *new = malloc(sizeof(Dlist));
    if(new == NULL)
    {
        return FAILURE;
    }

    new->data = data;
    new->prev = NULL;
    new->next = NULL;

    if(*head == NULL)
    {
        *head = new;
        *tail = new;
    }

    else
    {
        new->next = *head;
        (*head)->prev = new;
        *head = new;
    }

    return SUCCESS;
}



int dl_insert_last(Dlist **head, Dlist **tail, int data)
{
    Dlist *new = malloc(sizeof(Dlist));
    if(new == NULL)
    {
        return FAILURE;
    }
    new->data = data;
    new->prev = new->next = NULL;

    //if list is empty
    if(*head == NULL)
    {
        *head = *tail = new;  //new node is both tail and head
        return SUCCESS;
    }

    //if list is not empty add the new node at the end
    (*tail)->next = new;
    new->prev = *tail;
    *tail = new;

    return SUCCESS;
}

int dl_delete_first(Dlist **head, Dlist **tail)
{
    // check if list is empty
    if(*head == NULL)
    {
        return FAILURE;
    }
    
    // check if there is only one node in list
    if(*head == *tail)
    {
        free(*head);
        *head = *tail = NULL;
        return SUCCESS;
    }
    
    Dlist *temp = *head;
    *head = (*head)->next;
    (*head)->prev = NULL;
    free(temp);
    return SUCCESS;
}


int dl_delete_last(Dlist **head, Dlist **tail)
{
    //If list is empty
    if(*head == NULL)
    {
        return FAILURE;
    }

    //If there is only one node in the list
    if(*head == *tail)
    {
        free(*head);  //free the single node
        *head = *tail = NULL;  //set head and tail to NULL
        return SUCCESS;
    }

    Dlist *temp = *tail;  //if there is more than one node store current tail
    *tail = (*tail)->prev;  //move tail pointer to previous node
    (*tail)->next = NULL;  //set the new tail next pointer to NULL
    free(temp);  //free the old tail node

    return SUCCESS;
}

int dl_delete_list(Dlist **head, Dlist **tail)
{
    {
    // check if list is empty
    if(*head == NULL)
    {
        return FAILURE;
    }
    
    Dlist *temp;
    while(*head != NULL)
    {
        temp = *head;
        *head = (*head)->next;
        free(temp);
    }
    *tail = NULL;
    return SUCCESS;
  }
}

int list_length(Dlist *head)
{
    int length = 0;
    Dlist *temp = head;
    while(temp != NULL)
    {
        length++;
        temp = temp->next;
    }
    return length;
}

void print_list(Dlist *head)
{
	/* Cheking the list is empty or not */
	if (head == NULL)
	{
		printf("INFO : List is empty\n");
	}
	else
	{
	    printf("Head -> ");
	    while (head)		
	    {
		    /* Printing the list */
		    printf("%d <-", head -> data);

		    /* Travering in forward direction */
		    head = head -> next;
		    if (head)
		        printf("> ");
	    }
    	printf(" Tail\n");
    }
}