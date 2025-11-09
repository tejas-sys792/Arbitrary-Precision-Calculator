#ifndef APC
#define APC

#include<stdlib.h>
#include<stdio.h>
#include <string.h>
#define SUCCESS 0
#define FAILURE 1 

typedef struct node
{
    struct node*prev;
    int data; 
    struct node*next;
}Dlist;

void help(char *argv[]); 
int valid_arg(int argc,char *argv[]);
int create_list(Dlist **head,Dlist **tail, char * num);
int delete_list(Dlist **head, Dlist **tail);
void print_list(Dlist *head);
int insert_first(Dlist **res_head,Dlist **res_tail,int sum);
int delete_first(Dlist** res_head);
int compare(Dlist *head1, Dlist *head2);
void print_Result(Dlist *head);
int Addition(Dlist *head1, Dlist *tail1, Dlist *head2, Dlist *tail2,Dlist **res_head, Dlist **res_tail);
int Subtraction(Dlist *head1, Dlist *tail1, Dlist *head2, Dlist *tail2,Dlist **res_head, Dlist **res_tail);
int Division(Dlist *head1, Dlist *tail1, Dlist *head2, Dlist *tail2,Dlist **res_head, Dlist **res_tail );
int Multiplication(Dlist *head1, Dlist *tail1, Dlist *head2, Dlist *tail2,Dlist **res_head, Dlist **res_tail );
int mul(Dlist *temp1,Dlist **head, Dlist **tail, int multiplier,int zeros);
#endif