/*
Name : Shubham Sanjay Chaudhari
Date : 05 / 12 / 2025
Batch Id: 25021C_306
language : C programming
Project :

Arbitrary Precision Calculator in C

The Arbitrary Precision Calculator is a software application developed in the C programming language to perform arithmetic operations on numbers of unlimited size, beyond the limits of standard data types such as int, long, or long long. Traditional data types suffer from overflow when handling very large numbers, but this project overcomes that limitation by representing numbers using doubly linked lists, where each node stores a single digit.

This calculator supports the following arithmetic operations:
    Addition
    Subtraction
    Multiplication
    Division
    Modulus

    - The input numbers and operators are accepted through command-line arguments, making the calculator efficient and user-friendly. Each operand is first validated to ensure it contains only numeric characters. The validated numbers are then converted into doubly linked lists for further processing.

    - Each arithmetic operation is implemented using custom algorithms that simulate manual arithmetic methods, such as repeated subtraction for division, carry-based addition, borrow-based subtraction, and digit-wise multiplication. This makes the calculator capable of handling very large integers with high accuracy.

    - The project also supports negative numbers, and correct sign handling is implemented for all operations. Leading zeros are removed automatically to maintain proper result formatting.

Key Features
    Handles very large numbers without size limitation
    Implements all basic arithmetic operations
    Supports positive and negative integers
    Uses Doubly Linked List for dynamic digit storage
    Avoids integer overflow
    Fully implemented using Data Structures and Algorithms (DSA)
    Command-line based execution
    Accurate and efficient computation

Applications
    Scientific and mathematical computing
    Cryptography and security systems
    Competitive programming
    Educational use for learning data structures
    Any system where large number arithmetic is required

Conclusion
    This Arbitrary Precision Calculator demonstrates the practical application of linked lists, dynamic memory allocation, and algorithm design to solve real-world problems related to large number computation. The project successfully eliminates the size limitations of built-in data types and provides accurate results for all supported arithmetic operations.

*/

#include "Info.h"   // Header file containing required declarations and function prototypes

int main(int argc, char *argv[])
{

    // Check if minimum required command-line arguments are provided
    if (argc < 4)
    {
        printf("================================================");
        printf("\nEnter valid Arguments !! \n");
        printf("Usage : ./a.out operand1 operator operand2 \n");   // Display correct usage
        printf("EX. ./a.out 120 + 250 \n");                        // Example usage
        printf("================================================\n");
    }
    else
    {

        // Validate whether both operands contain only numeric characters
        if (isnumeric(argv[1]) == FAILURE || isnumeric(argv[3]) == FAILURE)
        {
            printf("=================================================\n");
            printf("Error :\n");
            printf("Operand Only Contains Numeric Digits !!\n");   // Error for invalid input
            printf("==================================================\n");
        }
        else
        {

            // Check if the operator is valid
            if ((argv[2][0] == '+' || argv[2][0] == '-' || argv[2][0] == 'X' || argv[2][0] == 'x' || argv[2][0] == '/' || argv[2][0] == '%')&& argv[2][1] == '\0')
            {
                Dlist *tail1, *head1, *head2, *tail2, *headR;   // Linked list pointers
                int negative1 = 0, negative2 = 0;             // Flags to track negative operands

                // Check if first operand is negative
                if (argv[1][0] == '-')
                {
                    negative1 = 1;
                }

                // Convert first operand string into doubly linked list
                head1 = stringtolist(argv[1], &tail1);
                removeTrail(&head1);   // Remove leading zeros

                // Check if second operand is negative
                if (argv[3][0] == '-')
                {
                    negative2 = 1;
                }

                // Convert second operand string into doubly linked list
                head2 = stringtolist(argv[3], &tail2);
                removeTrail(&head2);   // Remove leading zeros

                char operator = argv[2][0];   // Store operator symbol

                printf("===========================================\n");
                printf("Operation : \n");

                // Select arithmetic operation based on operator
                switch (operator)
                {
                case '+':
                {
                    int signR = 0;   // Result sign flag

                    // Case: both operands positive
                    if (!negative1 && !negative2)
                    {
                        addition(head1, tail1, head2, tail2, &headR);
                        signR = 0;
                    }
                    // Case: both operands negative
                    else if (negative1 && negative2)
                    {
                        addition(head1, tail1, head2, tail2, &headR);
                        signR = 1;
                    }
                    // Case: first positive, second negative
                    else if (!negative1 && negative2)
                    {
                        if (Comparelist(head1, head2) == SUCCESS) // A ≥ B
                        {
                            Substraction(head1, tail1, head2, tail2, &headR);
                            signR = 0;
                        }
                        else // B > A
                        {
                            Substraction(head2, tail2, head1, tail1, &headR);
                            signR = 1;
                        }
                    }
                    // Case: first negative, second positive
                    else if (negative1 && !negative2)
                    {
                        if (Comparelist(head1, head2) == SUCCESS) // A > B
                        {
                            Substraction(head1, tail1, head2, tail2, &headR);
                            signR = 1;
                        }
                        else // B ≥ A
                        {
                            Substraction(head2, tail2, head1, tail1, &headR);
                            signR = 0;
                        }
                    }

                    removeTrail(&headR);   // Remove leading zeros from result

                    // Display formatted addition result
                    printf("\n   ");

                    if (negative1)
                        printf("-");
                    printresult(head1);

                    printf("+  ");

                    if (negative2)
                        printf("-");
                    printresult(head2);

                    printf("-------------------------------------\n   ");

                    if (signR && !isZero(headR))
                        printf("-");
                    printresult(headR);
                    printf("===========================================\n");
                }
                break;

                case '-':
                {
                    int signR = 0;   // Result sign flag

                    // Case: both operands negative
                    if (negative1 && negative2)
                    {
                        if (Comparelist(head1, head2) == FAILURE)
                        {
                            Substraction(head2, tail2, head1, tail1, &headR);
                            signR = 0;
                        }
                        else
                        {
                            Substraction(head1, tail1, head2, tail2, &headR);
                            signR = 1;
                        }
                    }
                    // Case: both operands positive
                    else if (!negative1 && !negative2)
                    {
                        if (Comparelist(head1, head2) == SUCCESS)
                        {
                            Substraction(head1, tail1, head2, tail2, &headR);
                            signR = 0;
                        }
                        else
                        {
                            Substraction(head2, tail2, head1, tail1, &headR);
                            signR = 1;
                        }
                    }
                    // Case: positive minus negative
                    else if (!negative1 && negative2)
                    {
                        addition(head1, tail1, head2, tail2, &headR);
                        signR = 0;
                    }
                    // Case: negative minus positive
                    else
                    {
                        addition(head1, tail1, head2, tail2, &headR);
                        signR = 1;
                    }

                    removeTrail(&headR);   // Remove leading zeros from result

                    // Display formatted subtraction result
                    printf("\n   ");
                    if (negative1)
                        printf("-");
                    printresult(head1);

                    printf("-  ");

                    if (negative2)
                        printf("-");
                    printresult(head2);

                    printf("-----------------------------------\n   ");

                    if (signR && !isZero(headR))
                        printf("-");
                    printresult(headR);
                    printf("===========================================\n");
                }
                break;

                case 'x':
                case 'X':
                {
                    // Perform multiplication
                    multiplication(head1, tail1, head2, tail2, &headR);
                    removeTrail(&headR);   // Remove leading zeros

                    // Display formatted multiplication result
                    printf("\n   ");
                    if (negative1)
                        printf("-");
                    printresult(head1);

                    printf("x  ");

                    if (negative2)
                        printf("-");
                    printresult(head2);

                    printf("-----------------------------------\n   ");

                    // Determine sign of multiplication result
                    if ((!negative1 && negative2) || (negative1 && !negative2) && !isZero(headR))
                        printf("-");
                    printresult(headR);
                    printf("===========================================\n");
                }
                break;

                case '/':
                    // Perform division operation
                    if (division(head1, tail1, head2, tail2, &headR) == SUCCESS)
                    {
                        printf("\n   ");
                        if (negative1)
                            printf("-");
                        printresult(head1);

                        printf("/  ");

                        if (negative2)
                            printf("-");
                        printresult(head2);

                        printf("-----------------------------------\n   ");

                        // Determine sign of division result
                        if ((!negative1 && negative2) || (negative1 && !negative2) && !isZero(headR))
                            printf("-");
                        printresult(headR);
                    }
                    printf("===========================================\n");
                    break;

                case '%':
                {
                    int signR = 0;          // Result sign flag
                    Dlist *headR2 = NULL;  // To store adjusted remainder result

                    // Perform modulus operation
                    if (modulus(head1, tail1, head2, tail2, &headR) == SUCCESS)
                    {
                        Dlist *tailR = NULL;
                        Dlist *temp = headR;

                        // Find tail of remainder list
                        while (temp->next != NULL)
                        {
                            temp = temp->next;
                        }
                        tailR = temp;

                        printf("\n   ");
                        if (negative1)
                            printf("-");
                        printresult(head1);

                        printf("%%  ");

                        if (negative2)
                            printf("-");
                        printresult(head2);

                        printf("-----------------------------------\n   ");

                        // Handle sign combinations for modulo result
                        if (!negative1 && !negative2)
                            printresult(headR);
                        else if (negative1 && !negative2)
                        {
                            printf("-");
                            printresult(headR);
                        }
                        else if (!negative1 && negative2)
                        {
                            Substraction(head2, tail2, headR, tailR, &headR2);
                            signR = 1;

                            if (signR)
                                printf("-");
                            printresult(headR2);
                        }
                        else
                        {

                            Substraction(head2, tail2, headR, tailR, &headR2);
                            signR = 1;

                            if (signR && !isZero(headR))
                                printf("-");
                            printresult(headR2);
                        }

                        printf("===========================================\n");
                    }
                }
                }
            }
            else
            {
                // Error message for invalid operator input
                printf("====================================================\n");
                printf("Please Enter Valid Operator !!\n");
                printf("Opeartors are : '+' , '-' , 'x' , '/' , '%%'  \n");
                printf("=====================================================\n");
            }
        }
    }

    return 0;   // Program termination
}
