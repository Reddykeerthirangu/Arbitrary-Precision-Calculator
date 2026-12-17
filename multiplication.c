#include "apc.h"

// Multiplies two numbers represented as doubly linked lists
int multiplication(Dlist *tail1,Dlist *tail2,Dlist **headr,Dlist **tailr)
{
	Dlist *temp2=tail2;    // Pointer to traverse the second number from right to left
	Dlist *headr1 = NULL;  // Accumulates the running total product
	Dlist *tailr1 = NULL;
    Dlist *headr2 = NULL;  // Holds the current partial product for one digit
	Dlist *tailr2 = NULL;
	int carry=0;
	int count=0;           // Tracks the positional place value (number of trailing zeros)
	// Loop through each digit of the second operand (multiplier)
	while(temp2)
	{
		Dlist *temp1=tail1;   // Reset pointer to the end of the first operand (multiplicand)
		// Append trailing zeros to the partial product based on current digit position
		for(int i=0;i<count;i++)
		{
			if(insert_first(&headr2,&tailr2,0)==FAILURE)
			{
				printf(RED"\nERROR: Insert operation failed\n"RESET);
                return FAILURE;
			}
		}
		// Multiply the current digit of operand 2 with every digit of operand 1
		while(temp1)
		{
			int data=(temp1->data * temp2->data) + carry;
			carry=0;
			int sum=data%10;   // Single digit to store
			carry=data/10;     // Carry forward to the next digit
			// For the very first digit (count == 0), store directly into headr1
			if(count==0)
			{
				if(insert_first(&headr1,&tailr1,sum)==FAILURE)
            	{
                	printf(RED"\nERROR: Insert operation failed\n"RESET);
                	return FAILURE;
            	}
			}
			// For subsequent digits, store the partial product into headr2
			else
			{
				if(insert_first(&headr2,&tailr2,sum)==FAILURE)
            	{
                	printf(RED"\nERROR: Insert operation failed\n"RESET);
                	return FAILURE;
            	}
			}
			temp1=temp1->prev;
		}
		// If a carry remains after multiplying all digits of operand 1, insert it at the front
		if(carry != 0)
        {
            if(count == 0)
            {
                if(insert_first(&headr1, &tailr1, carry) == FAILURE)
				{
					printf(RED"\nERROR: Insert operation failed\n"RESET);
                	return FAILURE;
				}
            }
            else
            {
                if(insert_first(&headr2, &tailr2, carry) == FAILURE)
				{
					printf(RED"\nERROR: Insert operation failed\n"RESET);
                	return FAILURE;
				}
            }
        }
		carry = 0;   // Reset carry for the next outer loop iteration
		// Add the newly computed partial product (headr2) to the running total (headr1)
		if(count!=0)
		{
			addition(tailr1,tailr2,headr,tailr);
			// Free the old temporary lists and update headr1/tailr1 with the new sum
			delete_list(&headr1,&tailr1);
			delete_list(&headr2,&tailr2);
			headr1=*headr;
			tailr1=*tailr;
			*headr=NULL;
			*tailr=NULL;
		}

		temp2=temp2->prev; // Move left to the next digit in operand 2
		count++;           // Assign the final accumulated product list to the output pointers
	}
	*headr = headr1;
	*tailr = tailr1;
    return SUCCESS;
}
