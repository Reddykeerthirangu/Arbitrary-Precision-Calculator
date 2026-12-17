#include "apc.h"

// Global variables to track negative sign flags for operands and results
int flag = 0;
int sign1=1;
int sign2=1;
int main(int argc,char *argv[])
{
    /* Check if the minimum required command-line arguments are provided */
	if(argc<4)
    {
        printf(RED"\nERROR: Enter valid no.of arguments\n"RESET);
        return FAILURE;
    }
    /* Validate the input numbers and operator format */
	if(validation(argc,argv)==FAILURE)
	{
		printf(RED"\nERROR: Please Enter valid arguments\n"RESET);
		return FAILURE;
	}
    // Initialize head and tail pointers for operand 1, operand 2, and the result list
    Dlist *head1 = NULL;
	Dlist *tail1 = NULL;
    Dlist *head2 = NULL; 
	Dlist *tail2 = NULL; 
    Dlist *headr = NULL; 
	Dlist *tailr = NULL; 
    flag=0;
    // Extract the operator character from the second argument
    char ch=argv[2][0];
    switch(ch)
    {
        // ==================== ADDITION ====================
        case '+':
		{
            printf(YELLOW"\n====== Addition ======\n\n"RESET);
            // Convert input strings into doubly linked lists and check their signs
			digit_to_list(&head1,&tail1,&head2,&tail2,argv,&sign1,&sign2);
            if (sign1==sign2)
            {
                flag=0;
                addition(tail1, tail2, &headr, &tailr);
                // If both numbers were negative, make the first digit of the result negative
                if(sign1==-1 && headr!=NULL)
                {
                    headr->data*=-1;
                }
            }
            // If numbers have different signs (+/- or -/+), perform subtraction
            else
            {
                int cmp=list_compare(head1,head2);
                if(cmp==0)   
                {
                    // Numbers are equal with opposite signs, so result is 0
                    insert_last(&headr,&tailr,0);
                }
                else if(cmp>0)
                {
                    // First number is larger; subtract second from first and keep first's sign
                    flag=(sign1==-1);
                    subtraction(tail1,tail2,&headr,&tailr);
                }
                else
                {
                    // Second number is larger; subtract first from second and keep second's sign
                    flag=(sign2==-1);
                    subtraction(tail2,tail1,&headr,&tailr);
                }
            }
            printf("\n");
            printf(YELLOW"\nRESULT: \n\n"RESET);
            print_list(headr);
            printf("\n\n");
            break;
		}
        // ==================== SUBTRACTION ====================
        case '-':
		{
            printf(YELLOW"\n====== SUBTRACTION ======\n\n"RESET);
            // Convert input strings into doubly linked lists and capture their signs
			digit_to_list(&head1,&tail1,&head2,&tail2,argv,&sign1,&sign2);
            // Flip the sign of the second operand (since A - B is equivalent to A + (-B))
            sign2=sign2*(-1);
            // If effective signs match, add the magnitudes
            if (sign1==sign2)
            {
                flag=0;
                addition(tail1,tail2,&headr,&tailr);
                if (sign1==-1 && headr!=NULL)
                {
                    headr->data*=-1;
                }
            }
            // If effective signs differ, subtract the smaller magnitude from the larger one
            else
            {
                int cmp=list_compare(head1,head2);
                if (cmp==0)   
                {
                    insert_last(&headr,&tailr,0);
                }
                else if(cmp>0)
                {
                    flag=(sign1==-1);
                    subtraction(tail1,tail2,&headr,&tailr);
                }
                else
                {
                    flag=(sign2==-1);
                    subtraction(tail2,tail1,&headr,&tailr);
                }
            }
            printf("\n");
            printf(YELLOW"\nRESULT: \n\n"RESET);
            print_list(headr);
            printf("\n\n");
            break;
		}
        // ==================== MULTIPLICATION ====================
        case 'X':
        {
            printf(YELLOW"\n====== MULTIPLICATION ======\n\n"RESET);
            digit_to_list(&head1,&tail1,&head2,&tail2,argv,&sign1,&sign2);
            multiplication(tail1,tail2,&headr,&tailr);
            // If operands have opposite signs, apply a negative sign to the first non-zero digit
            if (sign1!=sign2 && headr!=NULL)
            {
                Dlist *temp=headr;
                while (temp!=NULL && temp->data==0)
                temp=temp->next;
                if(temp!=NULL)
                {
                    temp->data*=-1;
                }
            }
            printf("\n");
            printf(YELLOW"\nRESULT: \n\n"RESET);
            print_list(headr);
            printf("\n\n");
            break;
        }
        // ==================== DIVISION ====================
        case '/':
        {
            printf(YELLOW"\n====== DIVISION ======\n\n"RESET);
            digit_to_list(&head1,&tail1,&head2,&tail2,argv,&sign1,&sign2);
            flag=0;
            // Proceed only if division succeeds (e.g., no division by zero)
            if(division(head1,head2,tail2,&headr,&tailr)==SUCCESS)
            {
                // Apply negative sign to the first non-zero digit if signs differ
                if (sign1!=sign2 && headr!=NULL)
                {
                    Dlist *temp=headr;
                    while(temp!=NULL && temp->data==0)
                    {
                        temp=temp->next;
                    }
                    if(temp!=NULL)
                    {
                        temp->data*=-1;
                    }
                }
                printf("\n");
                printf(YELLOW"\nRESULT: \n\n"RESET);
                print_list(headr);
                printf("\n\n");
            }
            break;
        }
        // ==================== INVALID OPERATOR ====================
        default:
            printf(RED"\nERROR: Invalid operator\n"RESET);
    }
	return 0;
}
