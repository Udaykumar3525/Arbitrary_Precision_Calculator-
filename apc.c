#include "apc.h"   //Include header file containing structure definitions and function prototypes

// Function definitions

//Decides whether to perform addition or subtraction based on operator and operand signs
void operation_decider(node *head1, node *tail1,node *head2, node *tail2,node **headR, node **tailR) 
{
    int same_sign = (positive_flag1 && positive_flag2) || (negative_flag1 && negative_flag2);   //same sign check

    if (oper == '+'){    
        if (same_sign){     //Case 1: Same sign operands (+ + or - -)
            addition(tail1, tail2, headR, tailR);    //Perform normal addition of both numbers
            if (negative_flag1 && negative_flag2)   //If both numbers were negative, result will also be negative
                printf(GREEN "-" RESET);        //result -ve
        }
        else{      //Case 2: Operands have opposite signs (+ - or - +)
            int res = compare_list(head1, head2);   //decides which operand is bigger
            if (res == OPERAND1)                             //operand1 is greater -  perform operand1 - operand2
                subtraction(tail1, tail2, headR, tailR);
            else if (res == OPERAND2)                        // operand2 is greater, perform operand2 - operand1 -> so reverse the pasisng arguments 
                subtraction(tail2, tail1, headR, tailR);
            else{                                           //both operands are same, so directly 0
                printf(GREEN "0\n" RESET);
                return;
            }

            //Determine whether result should be negative or not
            if ((positive_flag1 && negative_flag2 && res == OPERAND2) || 
                (negative_flag1 && positive_flag2 && res == OPERAND1))
                printf(GREEN "-" RESET);            // result -ve
        }  
    }
    else if (oper == '-'){
        if (same_sign){                         // Same sign operands -> + +  OR  - -
            int res = compare_list(head1, head2);
            if (res == OPERAND1)                              //operand1 is greater -  perform operand1 - operand2
                subtraction(tail1, tail2, headR, tailR);
            else if (res == OPERAND2)                        //operand2 is greater, perform operand2 - operand1 
                subtraction(tail2, tail1, headR, tailR);
            else{                                           //both operands are same, so directly 0
                printf(GREEN "0\n" RESET);
                return;
            }
            //Determine sign of result based on operands
            if ((positive_flag1 && positive_flag2 && res == OPERAND2) || 
                (negative_flag1 && negative_flag2 && res == OPERAND1))
                printf(GREEN "-" RESET);
        }
        else   // + - OR - +
        {
            addition(tail1, tail2, headR, tailR);
            if (negative_flag1 && positive_flag2)
                printf(GREEN "-" RESET);
        }
    }
}

//Checks whether the operand contains valid digits and optional sign
int validate_operand(char *str)
{
    int i = 0;     //Determine sign of result based on operands
    if (str[0] == '+' || str[0] == '-')    //Skip the first character if it is '+' or '-'
        i = 1;              

    if (str[i] == '\0')     //If string contains only '+' or '-' without digits -> invalid
        return FAILURE;

    while (str[i] != '\0')    //Check remaining characters 
    {
        if (str[i] < '0' || str[i] > '9')   //can use - (!isdigit(str[i]))
            return FAILURE;                //if non numerical character
        i++;    //Move to next characte
    }
    return SUCCESS;    //Operand is valid
}

//Inserts a new node at the beginning of the linked list
int insert_first(node **head, node **tail, int data)
{
    node *newnode = malloc(sizeof(node));  //Allocating memory for new node
    newnode->data = data;     //Storing digit value
    newnode->prev = NULL;    //Initializing node pointers
    newnode->next = NULL;
    
    if (*head == NULL)   //list is empty
    {
        *head = *tail = newnode;   //Make newnode as both head and tail
        return SUCCESS;
    }
    else
    {
        newnode->next = *head;     //updating new node next with current 1st node (which will become 2nd node after inserting this newnode)
        (*head)->prev = newnode;  //establishing backward link, newnode and before 1st node
        *head = newnode;          //updating head with newnode address making newnode as 1st node
        return SUCCESS;
    }
}

//Inserts a node at the end of the list
int insert_last(node **head, node **tail, int data)
{
    node *newnode = malloc(sizeof(node));   //Allocating memory for new node
    newnode->data = data;
    newnode->prev = NULL;
    newnode->next = NULL;
    
    if (*head==NULL){              // if list is empty, directly update head and tail with newnode
        *head = *tail = newnode;
        return SUCCESS;
    }
    
    //use (*tail)-> , beacuse without that it do's tail->next and derefernce, but we are derefercing the adddress
    (*tail)->next=newnode;    //forward link established
    newnode->prev=*tail;     //abckward link established
    *tail=newnode;        //updating tail with newnode which is last node address
    return SUCCESS;

}

//Deletes all nodes from the linked list
int delete_list(node **head, node **tail)
{
    if (*head == NULL){   //list is empty
        return FAILURE;
    }
    
    else if (*tail == *head){     //single node in list
            *head=*tail=NULL;
            return SUCCESS;
    }
    
    else
    {   while (*tail != *head)   //when noth equal it get terminated
       {
            node *temp = *head;
            *head = temp->next;
            temp->prev = NULL;
       }
       *head=*tail=NULL;     // deleting first node which is last node
       return SUCCESS;
    }
}

//Prints the number stored in linked list
void print_list(node *head)
{ 
	if (head == NULL)       //Cheking the list is empty or not
	{
		printf("INFO : List is empty\n");
	}
	else
	{
	    while (head)		   //Traversing through list
	    {
		    printf(GREEN"%d"RESET, head -> data);       //Printing the digit

		    head = head -> next;       //Travering in forward direction - Move to next node
	    }
        printf("\n");    //New line after printing number
    }
}

//Deletes the first node of the linked list
int delete_first(node **head, node **tail)
{
    if (*head == NULL){   //list is empty
        return FAILURE;
    }
    else
    {
        if (*tail == *head){     //single node in list
            *head=*tail=NULL;
            return SUCCESS;
        }
        
        node *temp = *head;
        *head = temp->next;    // storing head with 2nd node address which is present in 1st node next
        (*head)->prev = NULL;     //making updated 1st node previous as null
        free(temp);           // fresing old 1st node
        return SUCCESS;
    }
}

//Removes unnecessary leading zeros from number
void remove_pre_zeros(node **head, node **tail)
{   
    if ((*head)==NULL)    //if list is empty, nothing to remove
        return;

    //Continue deleting while first digit is 0 and list has more nodes
    while ( (*head)->data == 0 && (*head)->next != NULL)
        delete_first(head, tail);
    
} 

//To find the length of opearnds (Returns number of digits stored in linked list - operand)
int list_len(node *head)
{
    node *temp=head;    //temporary pointer
    int count=0;        //digits couting varibale
    while (temp != NULL){     //Traverse list
        count++;             //Increment counter
        temp = temp->next;  //move to next node 
    }
    return count;    //Return total nodes
}

//for comparing the each characters in operands (or two numbers stored in linked lists)
int compare_list(node *head1, node *head2)
{
    //Find lengths of both numbers or lists
    int list1_len = list_len(head1);
    int list2_len = list_len(head2);
    //printf("length of list1 = %d and list2 = %d\n",list1_len, list2_len);

    if (list1_len > list2_len)   //operand1 has more digits it is greater
        return OPERAND1;
    else if (list1_len < list2_len)   //operand2 has more digits it is greater
        return OPERAND2;
    else                      //If lengths equal compare digit by digit
    {
        node *temp1 = head1;
        node *temp2 = head2;
        while (temp1 != NULL || temp2 != NULL){   //Traverse both lists and compare digits
            if (temp1->data > temp2->data) return OPERAND1;
            else if (temp1->data < temp2->data) return OPERAND2;
            else{                     //Move to next digits
                temp1 = temp1->next;
                temp2 = temp2->next;
            }
        }
        
    }
    return SAME;     //Numbers are equal
}