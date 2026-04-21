/*******************************************************************************************************************************************************************
*Title			: Multiplication
*Description		: This function performs multiplication of two given large numbers and store the result in the resultant list.
*Prototype		: int multiplication(Dlist **head1, Dlist **tail1, Dlist **head2, Dlist **tail2, Dlist **headR);
*Input Parameters	: head1: Pointer to the first node of the first double linked list.
            : tail1: Pointer to the last node of the first double linked list.
            : head2: Pointer to the first node of the second double linked list.
            : tail2: Pointer to the last node of the second double linked list.
            : headR: Pointer to the first node of the resultant double linked list.
*Output			: Status (SUCCESS / FAILURE)
*******************************************************************************************************************************************************************/
#include "Info.h"

Status multiplication(Dlist *head1, Dlist *tail1, Dlist *head2, Dlist *tail2, Dlist **headR)
{
    /* Definition goes here */
    Dlist *headR1 = NULL;
    Dlist *tailR1 = NULL;

    *headR = NULL;
    int count = 0; /* used to add trailing zeros for each shifted partial product */

    Dlist *temp1;
    /* Multiply every digit of second operand (tail2) with first operand (tail1)
       producing shifted partial products that are accumulated into headR1 */
    while (tail2 != NULL)
    {
        Dlist *tailR2 = NULL;
        Dlist *headR2 = NULL;

        temp1 = tail1;

        int carry = 0;
        int flag = 1;
        while (temp1 != NULL)
        {
            /* start with carry then add product of current digit pair */
            int data = carry;                  // adding carry on multiplication
            data += temp1->data * tail2->data; // multiply two digits

            carry = data / 10; // compute new carry
            data = data % 10;  // single digit to insert

            /* add `count` zeros for positional shift (only once per partial product) */
            if (flag)
            {
                for (int i = 0; i < count; i++)
                { // count means number of zeros to prepend
                    int digit = 0;
                    createNodeInsertAtFirst(digit, &headR2, &tailR2); // zeros will be added
                }
                flag = 0; // flag cleared after zeros are added once
            }
            createNodeInsertAtFirst(data, &headR2, &tailR2); // store current product digit
            temp1 = temp1->prev;                             // move to next higher digit of operand1
        }
        if (carry) // if leftover carry remains, insert it as most-significant digit
        {
            createNodeInsertAtFirst(carry, &headR2, &tailR2);
        }

        /* add the partial product to the running total */
        addition(headR1, tailR1, headR2, tailR2, headR);
        freelist(&headR2); // free temporary partial-product list
        freelist(&headR1); // free previous running total before reassigning

        headR1 = *headR; // update running total head
        /* compute tailR1 for next addition */
        Dlist *temp = *headR;
        while (temp->next != NULL)
        {
            temp = temp->next;
        }
        tailR1 = temp; // update the tailR1 with tail of result

        count++;             // increase shift for next partial product
        tail2 = tail2->prev; // move to next digit of operand2
    }
    *headR = headR1; // final result stored in headR
    return SUCCESS;
}