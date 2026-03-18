#include "Dll.h"
#include "Apc.h"
#include<stdio.h>

int subtraction(Dlist **head1, Dlist **tail1, Dlist **head2, Dlist **tail2, Dlist **headR, Dlist **tailR, int *is_negative)
{
    int borrow = 0, num1, num2, result;  //initialize borrow and digits

    //check which number is bigger
    if(compare_lists(*head1, *head2) < 0)
    {
        //swap if operand1 < operand2
        Dlist *temp;

        //swap head pointers
        temp = *head1;  
        *head1 = *head2;
        *head2 = temp;

        //swap tail pointers
        temp = *tail1;
        *tail1 = *tail2;
        *tail2 = temp;

        //mark result as negative
        *is_negative = 1;
    }
    Dlist *temp1 = *tail1; //start from lsb  of 1st number
    Dlist *temp2 = *tail2;  //start from lsb of 2nd number
    while(temp1 != NULL || temp2 != NULL) //loop until both numbers are fully traversed
    {
        if(temp1 != NULL)
        {
            num1 = temp1->data; //get digit from 1st number
            temp1 = temp1->prev; //move to next digit left
        }
        else
        {
            num1 = 0; //if no digit left, use 0
        }
        if(temp2 != NULL)
        {
            num2 = temp2->data;  //get digit from second number
            temp2 = temp2->prev; //move to next digit left
        }
        else
        {
            num2 = 0;  //if no digit left, use 0
        }
        num1 -= borrow; //subtract borrow from current digit
        if(num1 < num2)
        {
            num1 += 10; //borrow from next digit (carry)
            borrow = 1; //set borrow for next iteration
        }
        else
        {
            borrow = 0;
        }
        result = num1 - num2;  //result after subtraction

        if(dl_insert_first(headR, tailR, result) == FAILURE)
        {
            printf("Error: Failed to insert node into result list\n");
            return FAILURE;
        }
    }
    //Remove leading zeros from result
    remove_leading_zeros(headR, tailR);

    return SUCCESS;   //return Success after subtraction completion
}