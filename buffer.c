/*
Validates command-line arguments:
-> Ensures correct number format (digits only).
-> Checks for supported operators: +, -, x, /
-> Handles signs and division-by-zero.
-> Displays usage help if invalid input is detected.
*/ 
 
#include "main.h"

extern int negative1;
extern int negative2;

void help(char *argv[])
{
    printf("ERROR: Incorrect format of command line arguments.\n");
    printf("Use %s  [operand1] [operator] [operand2]\n", argv[0]);
}

int valid_arg(int argc, char *argv[])
{
    int i = 0;
    if (argv[1][i] == '+')
    {
        i++;
    }
    else if (argv[1][i] == '-')
    {
        negative1 = 1;
        i++;
    }

    // Validating first operand
    while (argv[1][i])
    {
        if (!(argv[1][i] >= '0' && argv[1][i] <= '9'))
        {
            return FAILURE;
        }
        i++;
    }
    // validate operator
    if (!((strlen(argv[2]) == 1) && (argv[2][0] == '+' || argv[2][0] == '-' || argv[2][0] == 'X' || argv[2][0] == 'x' || argv[2][0] == '/')))
    {
        return FAILURE;
    }

    // validate 2nd operand
    i = 0;
    if (argv[3][i] == '+')
    {
        i++;
    }
    else if (argv[3][i] == '-')
    {
        negative2 = 1;
        i++;
    } 
    // Validating 2nd operand
    while (argv[3][i])
    {
        if (!(argv[3][i] >= '0' && argv[3][i] <= '9'))
        {
            return FAILURE;
        }
        i++;
    }

    // validate for division if first operand is zero
    if (argv[2][0] == '/')
    {
        if (argv[3][0] == '0')
        {
            printf("Operand2 should not be Zero\n");
            return FAILURE;
        }
    }

    // return success if all arguments are valid
    return SUCCESS;
}

int create_list(Dlist **head,Dlist **tail, char * num)
{
   
    int i=0;
    //perform insert_last approach
    while(num[i])
    {
        if(!(num[i]>='0' && num[i]<='9'))
        {
            i++;
            continue;
        }
        Dlist *new = malloc(sizeof(Dlist));
        if(new==NULL)
           return FAILURE;
        new->prev=NULL;
        new->next=NULL;
        new->data=num[i]-48;

        if(*head==NULL)
            *head=*tail=new;
        else
        {
         new->prev=*tail;
         (*tail)->next=new;
         *tail=new;
        }
        i++;
    }
}

int insert_first(Dlist **res_head,Dlist **res_tail,int sum)
{
        Dlist *new = malloc(sizeof(Dlist));
        if (new == NULL)
            return FAILURE;
        new->next = NULL;
        new->prev = NULL;
        new->data =sum;
      // if list is empty
        if (*res_head == NULL)
        {
            *res_head = new;
            *res_tail = new;
        }
        else
        {
            // if list is not empty
            new->next = *res_head;
            (*res_head)->prev = new;
            *res_head = new;
        }
}

int delete_first(Dlist** res_head)
{
    if((*res_head)->data!=0 || (*res_head)->next==NULL)
      return SUCCESS;

    Dlist *temp=*res_head;
    while((*res_head)->next && (*res_head)->data==0)
    {
        *res_head=(*res_head)->next;
        free((*res_head)->prev);
    }
}

void print_list(Dlist *head)
{
    printf("\tHead -> ");
	while (head)		
	{
		printf("%d <-", head -> data);
		head = head -> next;
		if (head)
		printf("> ");
	}
    printf(" Tail\n");
}

void print_Result(Dlist *head)
{
    while (head)		
	{
		printf("%d", head -> data);
		head = head -> next;
	}
    printf("\n---------------------------------------------------\n");
}

int delete_list(Dlist **head, Dlist **tail)
{
    if(*head==NULL)
    return FAILURE;
      
    Dlist *temp=*head;
     
    while(*head!=NULL)
    {
        temp=*head;
        *head=(*head)->next;
        if(temp->next==NULL)
        {
            temp->prev=NULL;
            free(temp);
            break;
        }
        temp->next->prev=NULL;
        free(temp);
        
    }
    
    *head=*tail=NULL;
    return SUCCESS;
}

