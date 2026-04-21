#include "Info.h"

/*
 * modulus
 * Performs modulus operation: computes remainder of head1 / head2 using
 * the same long-division style algorithm used in `division`.
 * The function appends digits of the dividend to a running remainder list
 * (`headrem`) and repeatedly subtracts the divisor while it fits.
 * The final remainder list is returned via `headR`.
 * Note: This function intentionally mirrors the division logic but returns
 * the remainder instead of the quotient.
 */
Status modulus(Dlist *head1, Dlist *tail1, Dlist *head2, Dlist *tail2, Dlist **headR)
{

    /* Guard: divisor must not be zero (single-node zero handled) */
    if (head2->data == 0 && head2->next == NULL)
    {
        printf("Error : Division By Zero\n");
        return FAILURE;
    }

    /*
     * headrem/tailrem: temporary list holding the current running remainder
     * Quotienthead/Quotienttail: used to build the quotient digits (not returned)
     * Dividend: iterator over the digits of the dividend (most-significant to least)
     */
    Dlist *headrem = NULL; // created new list to store remainder head
    Dlist *tailrem = NULL; // tail of remainder list

    Dlist *Quotienthead = NULL; // quotient result build-up (not used for modulus)
    Dlist *Quotienttail = NULL;

    Dlist *Dividend = head1;

    /* Iterate over each digit of the dividend, append to remainder and
       subtract divisor as many times as possible to compute quotient digit */
    while (Dividend != NULL)
    {
        int data = Dividend->data;
        /* append current digit to running remainder */
        createnode_insert_at_last(&headrem, &tailrem, data);
        /* remove leading zeros from remainder (most-significant side) */
        removeTrail(&headrem);

        int count = 0; /* count how many times divisor fits into current remainder */
        while (headrem != NULL && Comparelist(headrem, head2) == SUCCESS)
        {
            Dlist *subresult = NULL;
            /* subtract divisor from remainder */
            Substraction(headrem, tailrem, head2, tail2, &subresult);
            count++;

            /* free old remainder and replace with subtraction result */
            freelist(&headrem);

            headrem = subresult;
            /* update tailrem to the new tail of subresult */
            Dlist *temp = subresult;
            while (temp->next != NULL)
            {
                temp = temp->next;
            }
            tailrem = temp;
            /* trim leading zeros again after subtraction */
            removeTrail(&headrem);
        }

        /* store quotient digit (not used for modulus return) */
        createnode_insert_at_last(&Quotienthead, &Quotienttail, count);

        Dividend = Dividend->next;
    }

    /* clean leading zeros on quotient and remainder */
    removeTrail(&Quotienthead);
    removeTrail(&headrem);
    /* return remainder through headR */
    *headR = headrem;

    return SUCCESS;
}