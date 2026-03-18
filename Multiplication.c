#include<stdio.h>
#include "Apc.h"
#include "Dll.h"

int multiplication(Dlist **head1, Dlist **tail1, Dlist **head2, Dlist **tail2, Dlist **headR1, Dlist **tailR1)
{
    int num1, num2, product, carry = 0, count = 0;
    Dlist *temp1 = *tail1;
    Dlist *temp2 = *tail2;
    Dlist *headR2 = NULL, *tailR2 = NULL;  //temp result (partial result of num1 * one of digit of num2)
    Dlist *backup_headR = NULL, *backup_tailR = NULL;  //to store final result(stores the total after addition)

    while(temp2 != NULL)
    {
        num2 = temp2->data;  //(we're picking one digit of num2 at a time)
        temp1 = *tail1;    //reset temp1 to end of first number
        carry = 0;
        //insert count zeros in result list
        for(int i=0; i<count; i++)
        {
            dl_insert_first(&headR2, &tailR2, 0); //(we're inserting 0s 1st time -> 0 zeros, 2nd digit -> 1 zeros)
        }
        //multiply one digit from num2 with entire num1
        while(temp1 != NULL)
        {
            num1 = temp1->data;
            product = num1 * num2 + carry;
            carry = product / 10;
            int digit = product % 10;
//(Multiply digit from num2 with every digit of num1, keep track of carry, & store each digit in headR2)
            dl_insert_first(&headR2, &tailR2, digit);
            temp1 = temp1->prev;
        }
        //if carry is left use it
        if(carry > 0)
        {
            dl_insert_first(&headR2, &tailR2, carry);
        }

        //add headR1 and headR2 and store in backup_headR, backup_tailR
        addition(headR1, tailR1, &headR2, &tailR2, &backup_headR, &backup_tailR);

        dl_delete_list(headR1, tailR1);  //clear old headR1
        dl_delete_list(&headR2, &tailR2); //clear old headR2
        *headR1 = backup_headR;
        *tailR1 = backup_tailR;
        backup_headR = NULL;  //reset backup
        backup_tailR = NULL;

        temp2 = temp2->prev;   //move to next digit in num2
        count++;
    }
    return SUCCESS;    //return success after multiplication completes
}