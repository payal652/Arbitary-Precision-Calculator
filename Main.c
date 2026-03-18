/*

Student Name: Bijayalakshmi Patra
Student Id: 24038_044
Project Title: APC PROJECT(Performs the arithmetic operation)

*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "Dll.h"
#include "Apc.h"


int main(int argc, char *argv[])
{

    int is_negative = 0;   //flag to store sign
    Dlist *head1 = NULL, *tail1 = NULL;   //pointers for operand1 DLL
    Dlist *head2 = NULL, *tail2 = NULL;   //pointers for operand2 DLL
    Dlist *headR = NULL, *tailR = NULL;   //pointers for result DLL

    char operator;   //variable to store the operator

    // Validate input arguments and get the operator
    if (read_and_validate(argc, argv, &operator) == FAILURE)
    {
        return FAILURE;   //exit if validation fails
    }
    printf("Info: Operand1, Operator, Operand2 are validated successfully!!\n");   //print the msg if validated successfully
    printf("Validated operator: %c\n", operator);   //print the validated operator

    // Convert operands to integers
    int operand1 = atoi(argv[1]);
    int operand2 = atoi(argv[3]);

    int result_value;   //to store actual arithmetic result 

    // Perform the arithmetic operation 
    switch (operator)
    {
        case '+':
            result_value = operand1 + operand2;   //addition
            break;
        case '-':
            result_value = operand1 - operand2;   //subtraction
            break;
        case '*':
            result_value = operand1 * operand2;   //multiplication
            break;
        case '/':
            if (operand2 == 0)   //check for division by zero
            {
                printf("Error: Division by zero is not allowed.\n");   //print error msg if user tries to divide by 0
                return FAILURE;  
            }
            result_value = operand1 / operand2;   //division
            break;
        default:
            printf("Error: Invalid operator!!\n");   //invalid operator
            return FAILURE;
    }


    // Proceed to build DLLs for big number arithmetic
    if (store_operands_to_list(argv, &head1, &tail1, &head2, &tail2) == FAILURE)
    {
        printf("Error: Failed to store operands!!\n");   //print error msg if operands failed to store
        return FAILURE;
    }
    printf("Info: Operands stored in list1 and list2 successfully!!\n");  //print info msg if all are stored successfully

    // Perform the operation on DLLs
    switch (operator)
    {
        case '+':
            if(addition(&head1, &tail1, &head2, &tail2, &headR, &tailR) == SUCCESS)
            {
                printf("Info: Addition Result: %d %c %d = %d\n", operand1, operator, operand2, result_value);  //Addition result
            }
            else
            {
                printf("Error: Addition operation Failed!!\n");   //print error msg when addition result failed
            }
            break;

        case '-':
            if(subtraction(&head1, &tail1, &head2, &tail2, &headR, &tailR,&is_negative) == SUCCESS)
            {
                printf("Info: Subtraction Result: %d %c %d = %d\n", operand1, operator, operand2, result_value);  //print subtraction result
            }
            else
            {
                printf("Error: Subtraction failed!!\n");  //print error msg when subtraction fails
            }
            break;

        case '*':
             if(multiplication(&head1, &tail1, &head2, &tail2, &headR, &tailR) == SUCCESS)
             {
                printf("Info: Multiplication Result: %d %c %d = %d\n", operand1, operator, operand2, result_value);  //print multiplication result
             }
             else
             {
                printf("Error: Multiplication Failed!!\n");   //print error msg when multiplication fails
             }
             break;
            
        case '/':
               if(division(&head1, &tail1, &head2, &tail2, &headR, &tailR) == SUCCESS)
               {
                printf("Info: Division Result: %d %c %d = %d\n", operand1, operator, operand2, result_value);  //print division result
               }
               else
               {
                printf("Error: Division Failed!!\n");  //print error msg when division fails
               }
               break;
    }

    return SUCCESS;   //return Success when everything is done successfully
}