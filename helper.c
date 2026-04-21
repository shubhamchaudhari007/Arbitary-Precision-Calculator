#include "Info.h"   // Header file containing structure definitions and function prototypes

//to avoid printing - sign on 0 result
int isZero(Dlist *head)
{
    if (head == NULL)
        return SUCCESS;

    while (head != NULL)
    {
        if (head->data != 0)
            return FAILURE;
        head = head->next;
    }
    return SUCCESS;
}
// Function to check whether the given string contains only numeric characters
Status isnumeric(char *str)
{
    int i = 0;   // Index variable to traverse the string
    while (str[i] != '\0')   // Loop until end of string
    {
        // Allow digits and optional sign characters (+ or -)
        if ((str[i] >= '0' && str[i] <= '9') || (str[i] == '-' || str[i] == '+'))
        {
            // Valid numeric character, do nothing
        }
        else
        {
            return FAILURE;   // Return failure if any invalid character is found
        }
        i++;   // Move to next character
    }
    return SUCCESS;   // Return success if entire string is numeric
}

// Function to convert a numeric string into a doubly linked list
Dlist *stringtolist(char *str, Dlist **tail)
{

    Dlist *head = NULL;   // Head pointer for linked list
    Dlist *temp = NULL;   // Temporary pointer to track last node

    int i = 0;   // Index to traverse string

    // Skip negative sign if present
    if (str[0] == '-')
        i = 1;

    // Traverse the string and create list nodes
    while (str[i] != '\0')
    {

        int data = str[i] - 48;   // Convert character to integer

        // Allocate memory for new node
        Dlist *new = (Dlist *)malloc(sizeof(Dlist));
        new->data = data;        // Store digit in node
        new->next = NULL;        // Set next pointer to NULL
        new->prev = temp;        // Link previous node

        // If first node, update head
        if (head == NULL)
        {
            head = new;
        }
        else
        {

            temp->next = new;    // Link previous node to new node
        }

        temp = new;   // Update temp to new last node
        i++;          // Move to next character
    }

    *tail = temp;   // Update tail pointer

    return head;    // Return head of created list
}

// Function to print the contents of the linked list
void printresult(Dlist *head)
{
    if (head == NULL)   // Check if list is empty
    {
        printf("LIST is Empty\n");
    }

    // Traverse and print each digit
    while (head != NULL)
    {
        printf("%d", head->data);
        head = head->next;
    }
    printf("\n");   // Print newline at the end
}

// Function to compare two linked lists representing numbers
Status Comparelist(Dlist *head1, Dlist *head2)
{

    int len1 = length(head1);   // Find length of first list
    int len2 = length(head2);   // Find length of second list

    // If first number has fewer digits, it is smaller
    if (len1 < len2)
        return FAILURE;

    // If both numbers have same length
    if (len1 == len2)
    {
        while (head1 != NULL && head2 != NULL)
        {
            // Compare each digit
            if (head1->data > head2->data)
            {
                return SUCCESS;
            }
            if (head1->data < head2->data)
            {
                return FAILURE;
            }
            head1 = head1->next;   // Move to next digit
            head2 = head2->next;
        }
        return SUCCESS;   // Numbers are equal
    }
    else
    {
        return SUCCESS;   // First list is longer, so it is greater
    }
}

// Function to find the length of a linked list
int length(Dlist *head)
{
    int len = 0;   // Counter for nodes
    while (head != NULL)
    {
        len++;                // Increment count
        head = head->next;   // Move to next node
    }
    return len;   // Return total number of nodes
}

// Function to remove leading zeros from the linked list
void removeTrail(Dlist **headR)
{
    // Remove zeros from the most significant side
    while ((*headR)->next != NULL && (*headR)->data == 0)
    {

        Dlist *temp = *headR;        // Store current head
        *headR = (*headR)->next;    // Move head to next node
        (*headR)->prev = NULL;      // Update previous pointer
        free(temp);                 // Free removed node
    }
}

// Function to insert a node at the beginning of the list
Status createNodeInsertAtFirst(int data, Dlist **headR, Dlist **tailR)
{
    Dlist *new = (Dlist *)malloc(sizeof(Dlist));   // Allocate memory for new node
    if (new == NULL)
    {
        printf("memory allocation failed");   // Display error if allocation fails
        return FAILURE;
    }

    new->data = data;    // Store data
    new->prev = NULL;   // First node has no previous
    new->next = *headR; // Link new node to current head

    // If list was empty, update tail
    if (*tailR == NULL)
    {
        *tailR = new;
    }

    // Update previous pointer of old head
    if (*headR != NULL)
    {
        (*headR)->prev = new;
    }

    *headR = new;   // Update head to new node
    return SUCCESS;
}

// Function to free entire linked list
Status freelist(Dlist **head)
{
    Dlist *temp = *head;   // Start from head
    while (temp != NULL)
    {
        Dlist *next = temp->next;   // Store next node
        free(temp);                 // Free current node
        temp = next;                // Move to next node
    }
    *head = NULL;   // Set head to NULL after freeing
}

// Function to increment the numeric value stored in the linked list by 1
void incrementList(Dlist **head, Dlist **tail)
{
    Dlist *temp = *tail;   // Start from the last digit

    while (temp != NULL)
    {

        // If digit is less than 9, simply increment it
        if (temp->data < 9)
        {
            temp->data += 1;
            return;
        }

        // If digit is 9, make it 0 and carry forward
        temp->data = 0;
        temp = temp->prev;
    }

    // If all digits were 9, insert new node with value 1 at the beginning
    Dlist *new = malloc(sizeof(Dlist));
    new->data = 1;
    new->prev = NULL;
    new->next = *head;
    (*head)->prev = new;
    *head = new;
}

// Function to insert a node at the end of the linked list
Status createnode_insert_at_last(Dlist **head, Dlist **tail, int data)
{
    Dlist *new = malloc(sizeof(Dlist));   // Allocate memory for new node
    new->data = data;   // Store data
    new->prev = NULL;   // Initialize previous pointer
    new->next = NULL;   // Initialize next pointer

    // If list is empty, new node becomes both head and tail
    if (*head == NULL)
    {
        *head = new;
        *tail = new;
    }
    else
    {
        // Attach new node at the end
        (*tail)->next = new;
        new->prev = *tail;
        *tail = (*tail)->next;
    }
    return SUCCESS;
}
