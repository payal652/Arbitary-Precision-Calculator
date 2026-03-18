#include<stdio.h>    //for i/p & o/p functions
#include<stdlib.h>   //for memory allocation functions
#include<string.h>   //for string related functions
#include<ctype.h>    //for types check like isdigit..
#include "types.h"   //success,failure & Dlist structure
#include "Dll.h"     //Doubly linked list operations
#include "Apc.h"     //Arithmetic operation header

/* Read And Validate Arguments */
int read_and_validate(int argc, char *argv[], char *op)
{
    //step 1: check the number of command line arguments
    if(argc != 4)
    {
        printf("Error: Expected format: ./a.out operand1 operator operand2\n");   //print error msg if it doesn't match the expectations
        return FAILURE;   //return FAILURE if the number of arguments is incorrect
    }

    //step 2: validate operand 1 (check if all char are digits)
    int i = 0;
    while(argv[1][i] != '\0')
    {
        if(!isdigit(argv[1][i]))  //If any char is not a digit
        {
            printf("Error: Operand 1 must be a positive integer.\n");
            return FAILURE;  //return FAILURE if a non-digit character is found
        }
        i++;
    }

    //step 3: validate operand 2 
    i = 0;
    while(argv[3][i] != '\0')
    {
        if(!isdigit(argv[3][i]))  //check if each character is a digit
        {
            printf("Error: Operand 2 must be a positive integer.\n");   //print error msg if not a digit
            return FAILURE;   //return FAILURE if a non-digit character is found
        }
        i++;
    }

    //step 4: validate the operator (must exactly be one valid symbol)
    if(strlen(argv[2]) != 1)  //The operator should be exactly one character
    {
        printf("Error: Operator must be one character.\n"); //print error msg if it is not valid
        return FAILURE;
    }
    if(!(argv[2][0] == '+' || argv[2][0] == '-' || argv[2][0] == '*' || argv[2][0] == '/'))
    {
        printf("Error: Operator must be one of '+', '-', '*', '/'\n");
        return FAILURE;
    }

    //store the valid operator in *op
    *op = argv[2][0];
    return SUCCESS;  //return SUCCESS if all validation pass
}


/* Store operands to the list */
int store_operands_to_list(char *argv[], Dlist **head1, Dlist **tail1, Dlist **head2, Dlist **tail2)
{
    //storing Operand 1 digits to list1
    int i = 0;
    while(argv[1][i] != '\0')
    {
        int digit = argv[1][i] - '0';  //character to integer
        dl_insert_last(head1, tail1, digit);  //Insert digit at end of list1
        i++;
    }

    //storing Operand 2 into list2
    i = 0;
    while(argv[3][i] != '\0')
    {
        int digit = argv[3][i] - '0';  //character to integer
        dl_insert_last(head2, tail2, digit);  //insert digit at end of list2
        i++;
    }
    return SUCCESS;  //return Success if everything is stored properly
}

/* Compare the list head1 and head2 */
int compare_lists(Dlist *head1, Dlist *head2)
{
    int len1 = 0, len2 = 0;
    Dlist *temp1 = head1;
    Dlist *temp2 = head2;

    //calculate length of list1
    while(temp1)
    {
        len1++;
        temp1 = temp1->next;
    }
    //calculate length of list2
    while(temp2)
    {
        len2++;
        temp2 = temp2->next;
    }

    //compare both the lengths
    if(len1 > len2)
    {
        return 1;   //list1 is greater
    }
    else if(len1 < len2)
    {
        return -1;  //list2 is greater
    }

    //if lengths are equal compare digit by digit
    temp1 = head1;
    temp2 = head2;
    while(temp1 && temp2)
    {
        if(temp1->data > temp2->data)
        {
            return 1;  //list1 is greater
        }
        else if(temp1->data < temp2->data)
        {
            return -1;  //list2 is greater
        }
        temp1 = temp1->next;
        temp2 = temp2->next;
    }

    //if all digits are equal
    return 0;
}


/* Remove  the leading zeros */
void remove_leading_zeros(Dlist **head, Dlist **tail)
{
    //remove leading zero's until meaningful digit is found
    while(*head && (*head)->data == 0 && (*head)->next)
    {
        Dlist *temp = *head;
        *head = (*head)->next;
        (*head)->prev = NULL;
        free(temp);  //free the zero node
    }
    //if all nodes are zero insert a single zero node
    if(*head == NULL)
    {
        dl_insert_first(head, tail, 0);
    }
}


