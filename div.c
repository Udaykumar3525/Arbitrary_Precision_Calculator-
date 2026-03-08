#include "apc.h"

void division(node *headL1, node *head_OPR2, node *tail_OPR2, node **headR, node **tailR)
{
    node *head_OPR1 = NULL, *tail_OPR1 = NULL;    // List to store the digits of operand1 
    node *head_SR = NULL, *tail_SR = NULL;      //Temporary list to store the result of Subtraction operation
    node *tempL1 = headL1;                      //temporary variable to traverse the operand1
    int sub_count;                 //temporary variable used to count how many times subtraction is done
    //Initial statement 
    insert_last(&head_OPR1, &tail_OPR1, headL1->data);

    while (compare_list(head_OPR1, head_OPR2) == OPERAND2 && tempL1 != NULL)   //Loop runs until operand1 will become greater than operand2
    {
        tempL1 = tempL1->next;       //moving to next digit in operand1 using temp variable
        insert_last(&head_OPR1, &tail_OPR1, tempL1->data);   //inserting digit from operand1 to temporary list of operand1
    }

    while (tempL1 != NULL)        //loop to travesrse the operand1 till last digit
    {
        sub_count = 0;         //resetting subtraction count for each operation
        //subtraction loop runs till operand1 >= operand2, when operand1 become less than operand2 , it stops , means cannot do subtraction
        int compare = compare_list(head_OPR1, head_OPR2);
        while (compare == OPERAND1 || compare == SAME)
        { 
            subtraction(tail_OPR1, tail_OPR2, &head_SR, &tail_SR);     //callling subtraction function
            delete_list(&head_OPR1, &tail_OPR1);                     //deleting operand1, means deleting old data
            head_OPR1 = head_SR;                   //updating operand1 list with subtraction result, means new data fro next operation
            tail_OPR1 = tail_SR;                //this will allows to reuse the same list again & again without creating new list each time
            remove_pre_zeros(&head_OPR1, &tail_OPR1);   //removes any pre zeros in from result of subtraction
            head_SR = tail_SR = NULL;    //de-linking the temporary subtraction list and making NULl - making empty for next operation
            sub_count++;               //tells how many times operand1 can divisible by operand2
            
            compare = compare_list(head_OPR1, head_OPR2);   //updating compare for loop
        }

        insert_last(headR, tailR, sub_count);    //updating the current sub_count(which is nothing but Quotient) in result list
        tempL1 = tempL1->next;
        if (tempL1 != NULL){      //to avoid segmentation fault (may occur at last step/digit)
            insert_last(&head_OPR1, &tail_OPR1, tempL1->data); //inserting 1st element from operand1 for next iteration
            remove_pre_zeros(&head_OPR1, &tail_OPR1);         // to avoid the error in comparing operand1 & operand2
        }

    }
}