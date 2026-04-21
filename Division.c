/*******************************************************************************************************************************************************************
*Title			: Division
*Description		: This function performs division of two given large numbers and store the result in the resultant list.
*Prototype		: int division(Dlist **head1, Dlist **tail1, Dlist **head2, Dlist **tail2, Dlist **headR);
*Input Parameters	: head1: Pointer to the first node of the first double linked list.
            : tail1: Pointer to the last node of the first double linked list.
            : head2: Pointer to the first node of the second double linked list.
            : tail2: Pointer to the last node of the second double linked list.
            : headR: Pointer to the first node of the resultant double linked list.
*Output			: Status (SUCCESS / FAILURE)
*******************************************************************************************************************************************************************/
#include "Info.h"   // Header file that contains structure definitions and function prototypes

// Function to perform division of two numbers represented using doubly linked lists
Status division(Dlist *head1, Dlist *tail1, Dlist *head2, Dlist *tail2, Dlist **headR)
{

    // Check for division by zero condition
    if (head2->data == 0 && head2->next == NULL)
    {
        printf("Error : Division By Zero\n");  // Print error message
        return FAILURE;                       // Return failure status
    }

    Dlist *headrem = NULL;   // New list to store remainder head
    Dlist *tailrem = NULL;   // Tail pointer for remainder list

    Dlist *Quotienthead = NULL;   // Head pointer for quotient list
    Dlist *Quotienttail = NULL;   // Tail pointer for quotient list

    Dlist *Dividend = head1;    // Pointer to traverse dividend list

    // Loop through each digit/node of the dividend
    while (Dividend != NULL)
    {
        int data = Dividend->data;     // Extract current digit from dividend
        createnode_insert_at_last(&headrem, &tailrem, data);  // Append digit to remainder list
        removeTrail(&headrem);         // Remove leading zeros from remainder

        int count = 0;    // Stores how many times divisor fits into remainder

        // Repeated subtraction while remainder >= divisor
        while (headrem != NULL && Comparelist(headrem, head2) == SUCCESS)
        {
            Dlist *subresult = NULL;   // To store subtraction result
            Substraction(headrem, tailrem, head2, tail2, &subresult);  // Perform subtraction
            count++;   // Increment quotient count for current digit

            freelist(&headrem);   // Free previous remainder list

            headrem = subresult;   // Update remainder head
            Dlist *temp = subresult;

            // Traverse to find new tail of remainder
            while (temp->next != NULL)
            {
                temp = temp->next;
            }

            tailrem = temp;       // Update remainder tail
            removeTrail(&headrem); // Remove leading zeros again
        }

        // Store the quotient digit into quotient list
        createnode_insert_at_last(&Quotienthead, &Quotienttail, count);

        Dividend = Dividend->next;   // Move to next dividend digit
    }

    /* Remove leading zeros from quotient (most-significant side) */
    removeTrail(&Quotienthead);

    /*
     * The remainder `headrem` remains available if caller needs it; for
     * division we return the quotient list through headR.
     */
    *headR = Quotienthead;   // Store final quotient list in result pointer

    return SUCCESS;   // Return success status
}
