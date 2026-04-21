/*******************************************************************************************************************************************************************
*Title			: Addition
*Description		: This function performs addition of two given large numbers and store the result in the resultant list.
*Prototype		: int addition(Dlist **head1, Dlist **tail1, Dlist **head2, Dlist **tail2, Dlist **headR);
*Input Parameters	: head1: Pointer to the first node of the first double linked list.
            : tail1: Pointer to the last node of the first double linked list.
            : head2: Pointer to the first node of the second double linked list.
            : tail2: Pointer to the last node of the second double linked list.
            : headR: Pointer to the first node of the resultant double linked list.
*Output			: Status (SUCCESS / FAILURE)
*******************************************************************************************************************************************************************/
#include "Info.h"

Status addition(Dlist *head1, Dlist *tail1, Dlist *head2, Dlist *tail2, Dlist **headR)
{
    /* Definition goes here */
    *headR = NULL;
    Dlist *tailR = NULL;

    int carry = 0;
    while (tail1 != NULL || tail2 != NULL || carry)
    {
        int sum = carry;
        /* add digits from both lists (if present) plus carry */
        if (tail1 != NULL)
        {
            sum += tail1->data;
            tail1 = tail1->prev;
        }

        if (tail2 != NULL)
        {
            sum += tail2->data;
            tail2 = tail2->prev;
        }

        /* compute next carry and the digit to store */
        carry = sum / 10;
        int digit = sum % 10;

        /* insert computed digit at front of resultant list */
        if (createNodeInsertAtFirst(digit, headR, &tailR) == FAILURE)
        {
            printf("FAIL TO EVALUATE");
            return FAILURE;
        }
    }

    return SUCCESS;
}