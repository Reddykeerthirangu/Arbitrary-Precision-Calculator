#include "apc.h"

// Adds two numbers represented as doubly linked lists starting from their least significant digits (tails)
int addition(Dlist *tail1, Dlist *tail2, Dlist **headR,Dlist **tailR)
{
	Dlist *temp1 = tail1; // Pointer to traverse the first number from right to left
    Dlist *temp2 = tail2; // Pointer to traverse the second number from right to left
    int carry=0;          // Holds the carry-over value between digit columns
    // Loop until all digits from both numbers have been processed
    while(temp1!=NULL || temp2!=NULL)
    {
        // Case 1: Both numbers still have digits remaining
        if(temp1!=NULL && temp2!=NULL)
        {
            int data=temp1->data + temp2->data+carry;
            carry=0;
            int sum=data%10; // Extract the single digit for the current column
            carry=data/10;   // Calculate carry for the next left column
            if(insert_first(headR, tailR,sum)==FAILURE)
            {
                printf(RED"\nERROR: Insert operation failed\n"RESET);
                return FAILURE;
            }
            temp1=temp1->prev;  // Move left in the first number
            temp2=temp2->prev;  // Move left in the second number
        }
        // Case 2: Only the first number has remaining digits
        else if(temp1!=NULL && temp2==NULL)
        {
            int data=temp1->data + carry;
            carry=0;
            int sum=data%10;
            carry=data/10;
            if(insert_first(headR, tailR,sum)==FAILURE)
            {
                printf(RED"\nERROR: Insert operation failed\n"RESET);
                return FAILURE;
            }
            temp1=temp1->prev;
        }
        // Case 3: Only the second number has remaining digits
        else
        {
            int data=temp2->data+carry;
            carry=0;
            int sum=data%10;
            carry=data/10;
            if(insert_first(headR, tailR,sum)==FAILURE)
            {
                printf(RED"\nERROR: Insert operation failed\n"RESET);
                return FAILURE;
            }
            temp2=temp2->prev;  // Move left in the second number
        }
    }
    // If a carry remains after processing all digits, insert it at the front of the result
    if(carry != 0)
    {
        if(insert_first(headR, tailR, carry) == FAILURE)
        {
            printf(RED"\nERROR: Insert operation failed\n"RESET);
            return FAILURE;
        }
    }
    return SUCCESS;
}
