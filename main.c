/* 
*   Author : Tejas B Gowda 
*   Date : 23/09/25
*   Description : The program that help user to perform mathematical operations(addition,subtraction,multiplication and division).
*   Prerequisits : Linked lists, Structures, Functions, Enums and 2D array concepts
*   Sample input : ./a.out 1234 + 5678 
*   Sample output :          Head -> 1 <-> 2 <-> 3 <-> 4 <- Tail
*                    +       Head -> 5 <-> 6 <-> 7 <-> 8 <- Tail
*                    ---------------------------------------------------
*                    Solution : 6912
*                    ---------------------------------------------------
*    Sample input : ./a.out 2 + 
*    Sample output : ERROR: Incorrect format of command line arguments.
*                    Use ./a.out  [operand1] [operator] [operand2]                   
*/
#include <stdio.h> 
#include "main.h"
#include <string.h>
 
int negative1;
int negative2;
int minus;
int main(int argc, char *argv[])
{
    // if argument cout is invalid
    if (argc != 4)
    {
        help(argv); // display help function
        return FAILURE;
    }  

    // validate the command line arguments
    if (valid_arg(argc, argv) == FAILURE)
    {
        help(argv); // display help function
        return FAILURE;
    }

    // first operand list
    Dlist *head1 = NULL;
    Dlist *tail1 = NULL;

    // Second operand list
    Dlist *head2 = NULL;
    Dlist *tail2 = NULL;

    // Result list
    Dlist *res_head = NULL;
    Dlist *res_tail = NULL;

    // create linked list for first operand
    if (create_list(&head1, &tail1, argv[1]) == FAILURE)
    {
        printf("Unable to create linked list for first operand\n");
        return FAILURE;
    }
    print_list(head1);

    // create linked list for second operand
    if (create_list(&head2, &tail2, argv[3]) == FAILURE)
    {
        printf("Unable to create linked list for Second operand\n");
        return FAILURE;
    }
    switch(argv[2][0])
    {
        case '+' : printf("+");break;
        case '-' : printf("-");break;
        case 'x' : printf("x");break;
        case '/' : printf("/");break;
    }
    print_list(head2);

    // To perform operation based on input operator
    switch (argv[2][0])
    {

    // Addition
    case '+':

        int negative_res = 0;
        // If signs are different, perform subtraction
        if (negative1 ^ negative2)
        {
            if (compare(head1, head2))
            {
                if (negative1)
                    negative_res = 1;

                if (Subtraction(head1, tail1, head2, tail2, &res_head, &res_tail) == FAILURE)
                    return FAILURE;
            }
            else
            {
                if (negative2)
                    negative_res = 1;

                if (Subtraction(head2, tail2, head1, tail1, &res_head, &res_tail) == FAILURE)
                    return FAILURE;
            }
        }
        // If both signs are same, do  addition
        else
        {
            if (Addition(head1, tail1, head2, tail2, &res_head, &res_tail) == FAILURE)
            {
                printf("Failed to add two numbers!!!\n");
                return FAILURE;
            }
            if (negative1 && negative2)
                negative_res = 1;
        }
        printf("---------------------------------------------------\n");
        printf("Solution : ");
        if (negative_res)
            printf("-");
         // To remove zero's in the front
        delete_first(&res_head);
        print_Result(res_head);
        break;

    // Subtraction
    case '-':
        minus = 0;

        // Eg: 5 - (-2) = 7 (Perform Addition)
        if (!negative1 && negative2)
        {
            if (Addition(head1, tail1, head2, tail2, &res_head, &res_tail) == FAILURE)
                return FAILURE;
        }
        // Eg: -5 - 2 = -7 (Perform Addition)
        else if (negative1 && !negative2)
        {
            if (Addition(head1, tail1, head2, tail2, &res_head, &res_tail) == FAILURE)
                return FAILURE;

            minus = 1;
        }
        else if (negative1 && negative2)
        {
            // Eg: -2 - (-5) = 3
            if (compare(head2, head1))
            {
                if (Subtraction(head2, tail2, head1, tail1, &res_head, &res_tail) == FAILURE)
                    return FAILURE;
            }
            // Eg: -5 - (-2) = -3
            else
            {
                minus = 1;
                if (Subtraction(head1, tail1, head2, tail2, &res_head, &res_tail) == FAILURE)
                    return FAILURE;
            }
        }
        // if both operand is positive
        else
        {
            // Eg: 5 - 2 = 3
            if (compare(head1, head2))
            {
                if (Subtraction(head1, tail1, head2, tail2, &res_head, &res_tail) == FAILURE)
                    return FAILURE;
            }
            // Eg: 2 - 5 = -3
            else
            {
                minus = 1;
                if (Subtraction(head2, tail2, head1, tail1, &res_head, &res_tail) == FAILURE)
                    return FAILURE;
            }
        }
       
        printf("---------------------------------------------------\n");
        printf("Solution : ");
        if (minus)
            printf("-");
        // To remove zero's in the front
        delete_first(&res_head);
        print_Result(res_head);
        break;

    // Multiplication
    case 'x':
    case 'X':
        printf("---------------------------------------------------\n");
        printf("Solution : ");
         // If signs differ, result is negative
        if (negative1 ^ negative2)
            printf("-");

        if (Multiplication(head1, tail1, head2, tail2, &res_head, &res_tail) == FAILURE)
        {
            printf("Failed to Multiply two numbers!!!\n");
            return FAILURE;
        }
        // To remove zero's in the front
        delete_first(&res_head);
        print_Result(res_head);
        break;

    // Division    
    case '/':
        printf("---------------------------------------------------\n");
        printf("Solution : ");

        // If fist operand is smaller, then result is zero
        if (!compare(head1, head2))
        {
            printf("0\n");
            printf("---------------------------------------------------\n");
            break; 
        }
        // If signs differ, result is negative
        if (negative1 ^ negative2)
            printf("-");
        if (Division(head1, tail1, head2, tail2, &res_head, &res_tail) == FAILURE)
        {
            printf("Failed to divide two numbers!!!\n");
            return FAILURE;
        }
        print_Result(res_head);
        break;
    }

    return SUCCESS;
}