/*Subtraction (Description):
Performs subtraction by digit-by-digit comparison and borrowing when required. 
Assumes the first number is greater than or equal to the second.
Key Logic:
-> Traverse both lists from tail to head.
-> Subtract digit by digit with borrow handling. 
-> Insert result into result list from head.
*/
#include "main.h"
 
int Subtraction(Dlist *head1, Dlist *tail1, Dlist *head2, Dlist *tail2,Dlist **res_head, Dlist **res_tail)
{
    //borrow for subtraction 
    int borrow = 0,res; 
    int data1, data2;

    while (tail1 || tail2) // if any one of the linked list is not NULL
    {
        data1=0;
        data2=0;

        if (tail1)
        {
            data1 = (tail1->data)-borrow;
            tail1 = tail1->prev;
        }
        if (tail2)
        {
            data2 = (tail2->data);
            tail2 = tail2->prev;
        }
        // If borrow needed
        if(data1<data2)
        {
            res=(data1+10)-data2; 
            borrow=1; // set borrow for next digit
        }
        else
        {
            res=data1-data2;
            borrow=0;
        }
        //perform insert first operation
        if(insert_first(res_head,res_tail,res)==FAILURE)
        return FAILURE;
    }
    return SUCCESS;
}
