/*
Multiplication (Description):
Implements multiplication similar to manual multiplication:
-> Multiplies each digit of one operand with the full second operand.
-> Each intermediate result is shifted with zero-padding.
-> Uses Addition function to sum all intermediate results.
*/ 

#include "main.h" 

int Multiplication(Dlist *head1, Dlist *tail1, Dlist *head2, Dlist *tail2, Dlist **res_head, Dlist **res_tail)
{
    
    int null = 0; // To track  how many zeros to pad
    int count = 0; 

    Dlist *res_head1 = NULL;
    Dlist *res_tail1 = NULL;

    Dlist *res_head2 = NULL;
    Dlist *res_tail2 = NULL;

    Dlist *res_head3 = NULL;
    Dlist *res_tail3 = NULL; 

    Dlist *temp1;

    // Loop each digit of second number
    while (tail2)
    {
        //for first itration only
        if (tail2->next == NULL)
        {
            temp1 = tail1;
            mul(temp1, &res_head1, &res_tail1, tail2->data, null);
            res_head3 = res_head1;
            res_tail3 = res_tail1;
            tail2 = tail2->prev;
            null++;
            continue;
        }
        res_head1 = res_head3;
        res_tail1 = res_tail3;
        res_head3 = NULL;
        res_tail3 = NULL;

        // Multiply current digit of multiplier with multiplicand
        temp1 = tail1;
        mul(temp1, &res_head2, &res_tail2, tail2->data, null);

        tail2 = tail2->prev;

        // Add previous result with current multiplication result
        if (Addition(res_head1, res_tail1, res_head2, res_tail2, &res_head3, &res_tail3) == FAILURE)
        return FAILURE;

        //increment the zeros for next digit
        null++;

        //clear results
        res_head1 = NULL;
        res_tail1 = NULL;
        res_head2 = NULL;
        res_tail2 = NULL;
    }
    // Final result
    *res_head = res_head3;
    *res_tail = res_tail3;

    return SUCCESS;
}

int mul(Dlist *temp1, Dlist **head, Dlist **tail, int multiplier, int null)
{
    while(null)
    {
        if (insert_first(head, tail, 0) == FAILURE)
        return FAILURE;
        null--;
    }
    int multiplicant;
    int mul;
    int temp;
    int carry = 0;
    while (temp1)
    {
        multiplicant = temp1->data;
        mul = multiplicant * multiplier + carry;

        if (mul > 9)
        {
            temp = mul % 10;
            carry = mul / 10;
            mul = temp;
        }
        else
            carry = 0;

        if (insert_first(head, tail, mul) == FAILURE)
            return FAILURE;

        temp1 = temp1->prev;
    }
    if (carry)
    {
        if (insert_first(head, tail, carry) == FAILURE)
        return FAILURE;
    }
}