/*
Division (Description):
Performs division using repeated subtraction method and compares intermediate values. 
Maintains a counter list to store the quotient. 
Supporting Functions:
-> compare(...): Compares two linked-list numbers.
-> is_zero(...): Checks if number is zero.
-> count(...): Increments quotient result via Addition.
*/
 
#include "main.h" 

//Function to check all node in list is zero or not
int is_zero(Dlist *head)
{
    while (head)
    {
        if (head->data != 0)
        return 0;
        head = head->next;
    }
    return 1;
}

// Increments the count list by 1 using addition logic
int count(Dlist **head, Dlist **tail)
{
    //Creating second list for incrementing 1  
    Dlist *temp2_head = NULL;
    Dlist *temp2_tail = NULL;
    Dlist *new2 = malloc(sizeof(Dlist));
    new2->data = 1;
    new2->next = NULL;
    new2->prev = NULL;
    temp2_head = temp2_tail = new2;

    Dlist *temp1_head = NULL;
    Dlist *temp1_tail = NULL;
    if (*head == NULL)
    {
        //Initializing list as 0 for first addition
        Dlist *new1 = malloc(sizeof(Dlist));
        new1->data = 0;
        new1->next = NULL;
        new1->prev = NULL;
        temp1_head = temp1_tail = new1;
    }
    else
    {
        //swappping logic
        temp1_head = *head;
        temp1_tail = *tail;
        *head = NULL;
        *tail = NULL;
    }
    //Calling addition logic
    if (Addition(temp1_head, temp1_tail, temp2_head, temp2_tail, head, tail) == FAILURE)
    return FAILURE;
}
int compare(Dlist *head1, Dlist *head2)
{
    // Skip  zeros 
    while (head1 && head1->data == 0) head1 = head1->next;

    int count1 = 0, count2 = 0;
    Dlist *temp1 = head1, *temp2 = head2;

    //Counting total no of digit head1
    while (temp1) 
    {
        count1++;
        temp1 = temp1->next;
    }

    //Counting total no of digit head2
    while (temp2) 
    {
        count2++;
        temp2 = temp2->next;
    }

    //if first number is smalller then return 0  or if greater return 1
    if (count1 < count2) 
    return 0;
    if (count1 > count2) 
    return 1;

    // If lengths are equal
    while (head1 && head2) 
    {
        if (head1->data < head2->data) 
        return 0;
        else if (head1->data > head2->data)
        return 1;

        head1 = head1->next;
        head2 = head2->next;
    }
    return 1;
}

// Performs division using repeated subtraction
int Division(Dlist *head1, Dlist *tail1, Dlist *head2, Dlist *tail2, Dlist **res_head, Dlist **res_tail)
{
    Dlist *temp_head = NULL;
    Dlist *temp_tail = NULL;
    while (!is_zero(head1) && compare(head1, head2))
    {
        if (Subtraction(head1, tail1, head2, tail2, &temp_head, &temp_tail) == FAILURE)
        return FAILURE;

        head1=NULL;
        tail1=NULL;
        // Replace dividend with result of subtraction
        head1 = temp_head;
        tail1 = temp_tail;
        temp_head=NULL;
        temp_tail=NULL;

        if (count(res_head, res_tail) == FAILURE)
        return FAILURE;
    }
    return SUCCESS;
}