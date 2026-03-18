#include <stdio.h>
#include "Dll.h"
#include "Apc.h"

int division(Dlist **head1, Dlist **tail1, Dlist **head2, Dlist **tail2, Dlist **headR, Dlist **tailR)
{
    // Step 1: check for divide by zero condition
    if (*head2 == NULL || ((*head2)->data == 0 && (*head2)->next == NULL))
    {
        printf("Error: Division by Zero is not allowed..\n");  //print error msg if user tries dividing by 0
        return FAILURE;
    }

    long int count = 0;  //to store how many times we can subtract divisor from dividend
    int compare;     //used to store result of list comparison

    // Step 2: repeat subtraction while dividend >= divisor
    while ((compare = compare_lists(*head1, *head2)) >= 0)
    {
        Dlist *temp_head = NULL, *temp_tail = NULL;  //temporary list for subtraction result
        int is_negative = 0;   //flag for sign

        // Subtract divisor from dividend
        if (subtraction(head1, tail1, head2, tail2, &temp_head, &temp_tail, &is_negative) == FAILURE)
        {
            return FAILURE;
        }

        // Free old dividend and update with result of subtraction
        dl_delete_list(head1, tail1);
        *head1 = temp_head;
        *tail1 = temp_tail;

        // remove leading zeros from updated dividend
        while (*head1 && (*head1)->data == 0 && (*head1)->next)
        {
            dl_delete_first(head1, tail1);
        }

        count++;  //increment quotient count
    }

    // Step 3: if quotient is zero, insert 0 into return list
    if (count == 0)   //divisor is greater than dividend, so insert digits from msb to lsb
    {
        dl_insert_last(headR, tailR, 0);
    }
    else
    {
        int digits[20], i = 0;   //to store digits of quotient
        while (count)
        {
            digits[i++] = count % 10;  //extract digits in reverse
            count /= 10;
        }
        while (--i >= 0)   //insert digits into result list in correct order
        {
            dl_insert_last(headR, tailR, digits[i]);
        }
    }

    return SUCCESS;  //return Success when division completed
}