//to prevent multiple inclusion of this header file
#ifndef APC_H
#define APC_H

#include <stdio.h>
#include <string.h>    //library for string operations
#include <stdlib.h>
#include <ctype.h>

//Color Macros - These allow colored printing
// ANSI color codes for terminal output
#define RESET   "\033[0m"

#define RED     "\033[31m"
#define GREEN   "\033[32m"
#define YELLOW  "\033[33m"
#define BLUE    "\033[34m"
#define CYAN    "\033[36m"
#define MAGENTA "\033[35m"

//status macros - Used as return values for functions 
#define SUCCESS		1
#define FAILURE		0

//Global Variables - They are declared here but defined in main.c
extern char oper;
extern int positive_flag1, negative_flag1;
extern int positive_flag2, negative_flag2;

//Comparison Macros - used in compare_list()
#define SAME		0
#define OPERAND1	1
#define OPERAND2	2

typedef struct node       //Node Structure (Doubly Linked List)
{
    struct node *prev;
    int data;
    struct node *next;
}node;

//Arithmetic Function Prototypes - These functions perform arithmetic operations
void addition(node *tail1, node *tail2, node **headR, node **tailR);       // This Function Performs addition of two large numbers stored in linked lists
void subtraction(node *tail1, node *tail2, node **headR, node **tailR);      // Performs subtraction operation
void multiplication(node *tail1, node *tail2, node **headR, node **tailR);         // Performs multiplication operation
void division(node *headL1, node *head_OPR2, node *tail_OPR2, node **headR, node **tailR);     // Performs division operation

// Linked List Utility Functions
void create_list(char *opr, node **head, node **tail);    // Creates a linked list from the operand string
int insert_first(node **head, node **tail, int data);    // Inserts a new node at the beginning of the list
int insert_last(node **head, node **tail, int data);     // Inserts a new node at the end of the list
int delete_list(node **head, node **tail);              // Deletes all nodes in the linked list
void print_list(node *head);                           // Prints the digits stored in the linked list
int delete_first(node **head, node **tail);           // Deletes the first node of the list - useful for removing leading zeros

//Other utility functions
int compare_list(node *head1, node *head2);        // Compares two linked list numbers and returns which is larger
int list_len(node *head);                          // Returns the number of nodes (digits) in the list
void remove_pre_zeros(node **head, node **tail);   // Removes leading zeros from the number list
//to check the + and -, based on that operation will decide for addition and subtraction 
void operation_decider(node *head1, node *tail1,node *head2, node *tail2,node **headR, node **tailR);  
int validate_operand(char *str);        // Validates that the operand string contains only valid digits and optional sign
#endif
