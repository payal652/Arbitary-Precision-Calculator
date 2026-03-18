# Arbitary-Precision-Calculator
Arbitrary Precision Calculator in C to perform operations on large numbers beyond standard data type limits

This project implements a calculator in C that can handle very large numbers beyond the limits of standard data types.

## Features:-
- Addition of large numbers
- subtraction of large numbers
- Handles numbers of arbitrary length

## Concepts Used:-
- Linked lists
- Dynamic Memory Allocation
- Pointers

## How it Works:-
Numbers are stored as linked lists where each node represents a digit. Arithmetic operations are performed digit by digit .

## Sample Output:-
gcc *.c
./a.out 30 + 10
Info: Operand1, Operator, Operand2 are validated successfully!!
Validated operator: +
Info: Operands stored in list1 and list2 successfully!!
Info: Addition Result: 30 + 10 = 40
