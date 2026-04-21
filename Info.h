#ifndef INFO_H
#define INFO_H

#include<stdio.h>
#include<string.h>
#include<stdlib.h>

typedef enum e1{
    FAILURE,
    SUCCESS
}Status;

typedef struct node{
    int data;
    struct node *prev;
    struct node *next;
}Dlist;

/* Utility and arithmetic function prototypes for arbitrary-precision
 * numbers represented as a doubly-linked list of digits (most-significant
 * digit at head, least-significant at tail). Each function follows the
 * convention of returning a `Status` and uses Dlist pointers for inputs
 * and outputs. See corresponding .c files for detailed behavior.
 */
Status createNodeInsertAtFirst(int data,Dlist **headR,Dlist **tailR);
Status isnumeric(char *str);
Status freelist(Dlist **head);
Dlist *stringtolist(char *str , Dlist **tail);
void printresult(Dlist *head);
Status addition(Dlist *head1, Dlist *tail1, Dlist *head2, Dlist *tail2, Dlist **headR);
Status Substraction(Dlist *head1,Dlist *tail1,Dlist *head2,Dlist *tail2,Dlist **headR);
int length(Dlist *head);
int isZero(Dlist *head);
Status Comparelist(Dlist *head1 ,Dlist *head2);
void removeTrail(Dlist **headR);
Status multiplication(Dlist *head1, Dlist *tail1, Dlist *head2, Dlist *tail2, Dlist **headR);
Status division(Dlist *head1, Dlist *tail1, Dlist *head2, Dlist *tail2, Dlist **headR);
void incrementList(Dlist **head,Dlist **tail);
Status createnode_insert_at_last(Dlist **head,Dlist **tail,int data);
Status modulus(Dlist *head1, Dlist *tail1, Dlist *head2, Dlist *tail2, Dlist **headR);

#endif