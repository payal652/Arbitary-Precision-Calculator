#ifndef APC_H
#define APC_H
#include "types.h"  //include the header where Dlist is defined

/* validates argument counts and operator */
int read_and_validate(int argc, char *argv[], char *op);

/* Store operands to list */
int store_operands_to_list(char *argv[], Dlist **head1, Dlist **tail1, Dlist **head2, Dlist **tail2);  // Converts the input no. into linked list

/* Addition Operation (Adds two numbers stored in the linked list) */
int addition(Dlist **head1, Dlist **tail1, Dlist **head2, Dlist **tail2, Dlist **headR, Dlist **tailR);

/* Subtraction operation (subtracts one number from another & show's result is -ve) */
int subtraction(Dlist **head1, Dlist **tail1, Dlist **head2, Dlist **tail2, Dlist **headR, Dlist **tailR, int *is_negative);

/* Multiplication Operation (Multiplies two numbers stored in the list) */
int multiplication(Dlist **head1, Dlist **tail1, Dlist **head2, Dlist **tail2, Dlist **headR1, Dlist **tailR1);

/* Division Operation (Divides one list number by another) */
int division(Dlist **head1, Dlist **tail1, Dlist **head2, Dlist **tail2, Dlist **headR, Dlist **tailR);

/* Compare two linked list to see which one is bigger */
int compare_lists(Dlist *head1, Dlist *head2);

/* Remove any unnecessary zero's from begining of a number list */
void remove_leading_zeros(Dlist **head, Dlist **tail);


#endif
