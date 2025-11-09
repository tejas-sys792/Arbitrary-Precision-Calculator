/*Addition (Description):
Performs addition of two large integers represented as doubly linked lists from least significant digit (LSD) 
to most significant digit (MSD), maintaining carry between additions.
Key Logic:
-> Traverse both lists from tail to head. 
-> Add corresponding digits and carry.
-> Insert result at the beginning of result list.
*/
#include "main.h"

int Addition(Dlist *head1, Dlist *tail1, Dlist *head2, Dlist *tail2, Dlist **res_head, Dlist **res_tail)
{
    // Carry for addition   
    int carry = 0;
    int sum;

    // if any one of the linked list is not NULL
    while (tail1 || tail2)
    {
        sum = 0;
        if (tail1)
        {
            sum += tail1->data;
            tail1 = tail1->prev;
        }
        if (tail2)
        {
            sum += tail2->data;
            tail2 = tail2->prev;
        }
        // Add carry from previous sum
        sum += carry;
        // If sum is more than 9, set carry as 1 for next digit
        if (sum > 9)
        {
            // Keep only the last digit
            sum = sum % 10;
            carry = 1;
        }
        else
        {
            carry = 0;
        }
        // insert first operation
        if (insert_first(res_head, res_tail, sum) == FAILURE)
            return FAILURE;
    }
    // If carry remains after full addition, add carry
    if (carry == 1)
    {
        if (insert_first(res_head, res_tail, 1) == FAILURE)
        return FAILURE;
    }
}