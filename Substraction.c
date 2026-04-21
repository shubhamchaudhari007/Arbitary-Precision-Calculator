/*******************************************************************************************************************************************************************
*Title			: Subtraction
*Description		: This function performs subtraction of two given large numbers and store the result in the resultant list.
*Prototype		: int subtraction(Dlist **head1, Dlist **tail1, Dlist **head2, Dlist **tail2, Dlist **headR);
*Input Parameters	: head1: Pointer to the first node of the first double linked list.
            : tail1: Pointer to the last node of the first double linked list.
            : head2: Pointer to the first node of the second double linked list.
            : tail2: Pointer to the last node of the second double linked list.
            : headR: Pointer to the first node of the resultant double linked list.
*Output			: Status (SUCCESS / FAILURE)
*******************************************************************************************************************************************************************/

#include "Info.h"

Status Substraction(Dlist *head1, Dlist *tail1, Dlist *head2, Dlist *tail2, Dlist **headR)
{
    *headR = NULL;

    int borrow = 0;
    while (tail1 != NULL || tail2 != NULL)
    {
        Dlist *tailR = NULL;
        /* take digit from each operand (0 if not present) */
        int data1 = tail1 ? tail1->data : 0;
        int data2 = tail2 ? tail2->data : 0;
        int sub;
        /* apply previous borrow to data1 */
        data1 = data1 - borrow;
        if (data1 < data2)
        {
            /* need to borrow from higher digit */
            sub = (data1 + 10) - data2;
            borrow = 1;
        }
        else
        {
            sub = data1 - data2;
            borrow = 0;
        }

        /* insert computed digit at front of result list */
        if (createNodeInsertAtFirst(sub, headR, &tailR) == FAILURE)
        {
            printf("FAIL TO EVALUATE");
            return FAILURE;
        }

        /* move to next higher digit on both operands if available */
        if (tail1)
        {
            tail1 = tail1->prev;
        }
        if (tail2)
        {
            tail2 = tail2->prev;
        }
    }
    return SUCCESS;
}