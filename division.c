#include "apc.h"

// Divides two numbers represented as doubly linked lists using long division
int division(Dlist *head1,Dlist *head2,Dlist *tail2,Dlist **headR,Dlist **tailR)
{
	int count=0;          // Tracks how many times the divisor fits into the current dividend part
	Dlist *temp=head1;    // Pointer to bring down digits from the dividend one by one
	Dlist *head3=NULL;    // Holds the current partial dividend (working remainder)
	Dlist *tail3=NULL;
	Dlist *head4=NULL;    // Temporary list to hold the result of each repeated subtraction
	Dlist *tail4=NULL;
	// Check for division by zero
	if(head2 == NULL || (head2->data == 0 && head2->next == NULL))
    {
        printf("Floating point exception: Cannot divide by zero\n");
        return FAILURE;
    }
	// If the dividend is 0, the quotient is immediately 0
	if(head1 == NULL || (head1->data == 0 && head1->next == NULL))
    {
        if(insert_last(headR, tailR,0) == FAILURE)
		{
			printf(RED"\nERROR: Insert operation failed\n"RESET);
            return FAILURE;
		}
		return SUCCESS;
    }
	// Traverse the dividend from left to right (most significant to least significant digit)
	while(temp)
	{
		// Bring down the next digit of the dividend into the current partial dividend (head3)
		if(insert_last(&head3,&tail3,temp->data)==FAILURE)
		{
			printf(RED"\nERROR: Insert operation failed\n"RESET);
            return FAILURE;
		}
		// Remove any leading zeros from the partial dividend before comparing
		skip_zeros(&head3);
		// Repeatedly subtract the divisor (head2) while the partial dividend is >= divisor
		while(list_compare(head3,head2)>=0)
		{
			if(subtraction(tail3,tail2,&head4,&tail4)==FAILURE)
			{
				printf(RED"\nERROR:Subtraction operation failed\n"RESET);
            	return FAILURE;
			}
			count++;   // Increment quotient digit for each successful subtraction
			// Replace the old partial dividend (head3) with the new remainder (head4)
			delete_list(&head3,&tail3);
			head3=head4;
			tail3=tail4;
			head4=NULL;
			tail4=NULL;
			// Clean up any leading zeros produced after subtraction
			skip_zeros(&head3);
		}
		// Append the calculated quotient digit to the final result list
		if(insert_last(headR, tailR, count) == FAILURE)
		{
			printf(RED"\nERROR: Insert operation failed\n"RESET);
            return FAILURE;
		}
        count=0;   // Reset quotient counter for the next digit position
        temp=temp->next;   // Move to the next digit in the dividend
	}
	// Remove any leading zeros from the final quotient (e.g., 005 -> 5)
	skip_zeros(headR);
	// Free the leftover remainder list to prevent memory leaks
	delete_list(&head3,&tail3);
	return SUCCESS;
}
