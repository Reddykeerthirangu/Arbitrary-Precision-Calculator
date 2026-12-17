#include "apc.h"

// Validates that the command-line operands are valid numbers (with optional + or -) and the operator is valid
int validation(int argc,char*argv[])
{
    // Loop through operand arguments (argv[1] and argv[3])
    for(int i=1;i<argc;i=i+2)
    {
        char *s=argv[i];
        int j=0;
        // Skip leading '+' or '-' sign if present
        if (s[0] == '+' || s[0] == '-')
        {
            j++;
        }
        // If the string only contained a sign and no digits, return FAILURE
        if (s[j] == '\0')
        {
            return FAILURE;
        }
        // Verify that all remaining characters are valid digits ('0' to '9')
        for( ;s[j]!='\0';j++)
        {
            if(!(s[j]>=48 && s[j]<=57))
            {
                return FAILURE;
            }
        }
    }
    // Check if the operator in argv[2] is one of the four supported symbols
    if(!(argv[2][0]=='+' || argv[2][0]=='-' || argv[2][0]=='X' || argv[2][0]=='/' ))
    {
        return FAILURE;
    }
    return SUCCESS;
}
// Converts the input operand strings into doubly linked lists and records their signs
void digit_to_list(Dlist **head1,Dlist **tail1,Dlist **head2,Dlist **tail2,char *argv[],int *sign1,int *sign2)
{
    char *str1 = argv[1]; 
    int i=0;
    // Check and store the sign of the first operand
    if(str1[0]=='-')
    {
        *sign1=-1;
        i++;
    }
    else if(str1[0]=='+')
    {
        *sign1=1;
        i++;
    }
    // Convert each character digit of operand 1 into an integer and append to list 1
    while(str1[i])
    {
        int data=str1[i]-'0';
        if(insert_last(head1,tail1,data)==FAILURE)
        {
            printf(RED"\nERROR: Insert operation failed\n"RESET);
            return;
        }
        i++;
    }
    print_list(*head1);
    printf("  %c  ",argv[2][0]);
    char *str2 = argv[3]; 
    i=0;
    // Check and store the sign of the second operand
    if(str2[0]=='-')
    {
        *sign2=-1;
        i++;
    }
    else if(str2[0]=='+')
    {
        *sign2=1;
        i++;
    }
    // Convert each character digit of operand 2 into an integer and append to list 2
    while(str2[i])
    {
        int data=str2[i]-'0';
        if(insert_last(head2,tail2,data)==FAILURE)
        {
            printf(RED"\nERROR: Insert operation failed\n"RESET);
            return;
        }
        i++;
    }
    print_list(*head2);
}
// Compares two linked list numbers by length first, then digit-by-digit from left to right
// Returns 1 if list1 > list2, -1 if list1 < list2, and 0 if they are equal
int list_compare(Dlist *head1,Dlist *head2)
{
    Dlist *temp1 = head1;
    Dlist *temp2 = head2;
    int c1=0,c2=0;
    // Count the number of digits in list 1
    while(temp1)
    {
        c1++;
        temp1 = temp1->next;
    }
    // Count the number of digits in list 2
    while(temp2)
    {
        c2++;
        temp2 = temp2->next;
    }
    // Compare lengths first
    if(c1>c2)
    {
        return 1;
    }
    else if (c1<c2)
    {
        return -1;
    }
    // If lengths are equal, compare digit by digit from most significant to least significant
    else
    {
        temp1 = head1;
        temp2 = head2;
        while(temp1 && temp2)
        {
            if(temp1->data > temp2->data)
            {
                return 1;
            }
            else if(temp1->data < temp2->data)
            {
                return -1;
            }
            temp1=temp1->next;
            temp2=temp2->next;
        }
    }
    return 0; // Both numbers are identical
}
// Allocates a new node and inserts it at the end (tail) of a doubly linked list
int insert_last(Dlist **head, Dlist **tail, int data)
{
    Dlist *new=malloc(sizeof(Dlist));
    if(!new)
    {
        return FAILURE;
    }
    new->data = data;
    new->prev=NULL;
    new->next=NULL;
    // If the list is currently empty, new node becomes both head and tail
    if(*head==NULL)
    {
        *head=new;
        *tail=new;
        return SUCCESS;
    }
    // Link new node after the current tail and update tail
    (*tail)->next=new;
    new->prev=*tail;
    *tail=new;
    return SUCCESS;
}
// Allocates a new node and inserts it at the beginning (head) of a doubly linked list
int insert_first(Dlist **head, Dlist **tail, int data)
{
    Dlist *new=malloc(sizeof(Dlist));
    if(!new)
    {
        return FAILURE;
    }
    new->data = data;
    new->prev=NULL;
    new->next=NULL;
    // If the list is currently empty, new node becomes both head and tail
    if(*head==NULL)
    {
        *head=new;
        *tail=new;
        return SUCCESS;
    }
    // Link new node before the current head and update head
    (*head)->prev=new;
    new->next=*head;
    *head=new;
    return SUCCESS;
}
// Prints the number stored in the linked list, skipping any leading zeros
int print_list(Dlist *head)
{
	if(head==NULL)
	{
		return FAILURE;
	}
	else
	{
        // Skip leading zeros so numbers like 0042 print cleanly as 42
        while(head!=NULL && head->data==0)
        {
            head=head->next;
        }
        int s=0;
        // Flag to track if at least one non-zero digit was printed
	    while(head)		
	    {
            s=1;
		    printf("%d", head -> data);
		    head = head -> next;
	    }
        // If all digits in the list were zero, print a single '0'
    	if(s==0)
        {
            printf("0");
        }
        //printf("\n");
    }
}
// Frees all nodes in a doubly linked list to prevent memory leaks
int delete_list(Dlist **head, Dlist **tail)
{
    if(*head==NULL)
    {
        return FAILURE;
    }
    Dlist *temp = *head;
    while (*head != NULL)
    {
        temp = *head;          
        *head = (*head)->next; 
        free(temp);            
    }
    *tail = NULL;
    return SUCCESS;
}
// Physically deletes leading zero nodes from the front of the list while preserving at least one node
void skip_zeros(Dlist **head)
{
    while (*head!=NULL && (*head)->data==0 && (*head)->next!=NULL)
    {
        Dlist *del=*head;
        *head=(*head)->next;
        (*head)->prev=NULL;
        free(del);
    }
}