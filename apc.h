#ifndef APC_H
#define APC_H

// Global flag shared across files to track negative signs during operations
extern int flag;

#include <stdio.h>
#include <stdlib.h>
#include<string.h>

// ANSI Escape sequences for terminal output text colour modifications
#define RED     "\033[31m"
#define YELLOW  "\033[33m"
#define RESET   "\033[0m" // Resets terminal text colour back to default

// Return status codes used across all functions
#define SUCCESS 0
#define FAILURE -1

/* Structure representing a single node in a doubly linked list */
typedef struct node
{
	struct node *prev;
	int data;
	struct node *next;
}Dlist;

/* Converts command-line operand strings into doubly linked lists and extracts their signs */
void digit_to_list(Dlist **head1,Dlist **tail1,Dlist **head2,Dlist **tail2,char *argv[],int *sign1,int *sign2);

/* Compares two linked list numbers (returns 1 if num1 > num2, -1 if num1 < num2, 0 if equal) */
int list_compare(Dlist *head1,Dlist *head2);

/* Frees all allocated nodes in a doubly linked list and resets head and tail to NULL */
int delete_list(Dlist **head, Dlist **tail);

/* Adds two linked list numbers starting from their tails (least significant digits) */
int addition(Dlist *tail1,Dlist *tail2,Dlist **headR,Dlist **tailR);

/* Subtracts the second linked list number from the first starting from their tails */
int subtraction(Dlist *tail1,Dlist *tail2,Dlist **headR,Dlist **tailR);

/* Multiplies two linked list numbers and stores the product in headR/tailR */
int multiplication(Dlist *tail1,Dlist *tail2,Dlist **headR,Dlist **tailR);

/* Divides the first linked list number by the second using long division */
int division(Dlist *head1,Dlist *head2,Dlist *tail2,Dlist **headR,Dlist **tailR);

/* Validates command-line arguments for valid numeric operands and supported operators */
int validation(int argc,char*argv[]);

/* Inserts a new digit node at the beginning (head) of a doubly linked list */
int insert_first(Dlist **head, Dlist **tail, int data);

/* Inserts a new digit node at the end (tail) of a doubly linked list */
int insert_last(Dlist **head, Dlist **tail, int data);

/* Prints all digits stored in the linked list from head to tail */
int print_list(Dlist *head);

/* Removes unnecessary leading zeros from the front of a linked list number */
void skip_zeros(Dlist **head);
#endif
