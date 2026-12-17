#include "apc.h"

// Subtracts the second number (tail2) from the first number (tail1)
int subtraction(Dlist *tail1,Dlist *tail2,Dlist **headR,Dlist **tailR)
{
	Dlist *temp1=tail1;   // Pointer to traverse the larger number from right to left
    Dlist *temp2=tail2;   // Pointer to traverse the smaller number from right to left
    int borrow=0,data=0;
    // Loop through both numbers from least significant to most significant digit
	while (temp1!=NULL || temp2!=NULL)
    {
		// Case 1: Both numbers still have digits left to subtract
        if(temp1!=NULL && temp2!=NULL)
		{
			int digit1=temp1->data;
			// Apply any borrow carried over from the previous column
			if(borrow==1)
			{
				digit1--;
				borrow=0;
			}
			// Handle underflow if digit1 was 0 before borrowing (0 - 1 becomes 9 with borrow 1)
			if(digit1<0)
			{
				digit1 +=10;
				borrow=1;
			}
			// If digit1 is smaller than digit2, borrow 10 from the next left column
			if(digit1 < temp2->data)
			{
				data=(digit1+10)-temp2->data;
				borrow=1;
			}
			else
			{
				data=digit1 - temp2->data;
			}
		}
		// Case 2: Only the first (larger) number has remaining digits
		else if(temp1!=NULL && temp2==NULL)
		{
			int digit1=temp1->data;
			// Apply any remaining borrow from the previous subtraction step
			if(borrow==1)
			{
				digit1--;
				borrow=0;
			}
			// Handle underflow if digit1 was 0 (e.g., 100 - 1)
			if(digit1 < 0)
			{
				digit1+=10;
				borrow=1;
			}
			data=digit1;
		}
		// Insert the calculated result digit at the front of the result list
        if (insert_first(headR,tailR, data) == FAILURE)
        {
            printf(RED"\nERROR: Insert operation failed\n"RESET);
            return FAILURE;
        }
		// Move both pointers one step to the left
        if(temp1!=NULL)
        {
            temp1=temp1->prev;
        }
        if(temp2!=NULL)
        {
            temp2=temp2->prev;
        }
    }
	// If flag is set (meaning the result is negative), apply '-' to the first non-zero digit
    if(flag==1 && *headR!=NULL)
	{
    	Dlist *temp=*headR;
		// Skip any leading zeros before attaching the negative sign
    	while(temp!=NULL && temp->data==0)
		{
        	temp=temp->next;
		}
    	if(temp!=NULL)
		{
        	temp->data*=-1;
		}
	}
    return SUCCESS;
}

