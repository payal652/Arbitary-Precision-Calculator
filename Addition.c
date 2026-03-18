#include "Dll.h"
#include "Apc.h"
#include<stdio.h>


int addition(Dlist **head1, Dlist **tail1, Dlist **head2, Dlist **tail2, Dlist **headR, Dlist **tailR)
{
    Dlist *temp1 = *tail1;   //start from lsb of first number
    Dlist *temp2 = *tail2;   //start from lsb of second number
    int num1, num2, sum, carry = 0;   //initialize the variables

    //Add digits from lsb to msb until both numbers are done
    while(temp1 != NULL || temp2 != NULL)
    {
        if(temp1 != NULL)  //if digit exist in first number
        {
            num1 = temp1->data;   //get digit
            temp1 = temp1->prev;   //move to previous digit
        }
        else
        {
            num1 = 0;   //if no digit left treat as 0
        }
        if(temp2 != NULL)   //if digit exist in second number
        {
            num2 = temp2->data;   //get digit
            temp2 = temp2->prev;   //move to previous digit
        }
        else
        {
            num2 = 0;   //if no digit left treat as 0
        }
        sum = num1+num2+carry;  //add digits and carry
        carry = sum/10;   //update carry for next digit
        sum = sum%10;  

        //insert result at begining
        if(dl_insert_first(headR, tailR, sum) == FAILURE)
        {
            printf("Error: Failed to insert result into the list..\n");
            return FAILURE;
        }
    }
    //if carry remains after the loop insert it too
    if(carry > 0)
    {
        if(dl_insert_first(headR, tailR, carry) == FAILURE)
        {
            printf("Error: Failed to insert final carry\n");   //print error msg if failed to insert carry
            return FAILURE;
        }
    }
    return SUCCESS;   //return Success after addition completes
}


