#include "apc.h"

void subtraction(node *tail1, node *tail2, node **headR, node **tailR)
{
    node *temp1 = tail1;     //pointer varibale for traversing the operand1
    node *temp2 = tail2;     //pointer varibale for traversing the operand2
    int digit1, digit2, res=0, borrow_flag = 0;    

    while (temp1 != NULL)  //operand1 is larger than op2, so this will reach NULL last, so this only enough for outer lopp traverse condition
    {
        digit1 = temp1->data;
        digit2 = (temp2 != NULL) ? temp2->data : 0;    //checking to avoid segmentation fault
        if (borrow_flag){          //if in previous operation borrow is used, 
            digit1 = digit1 - 1;   //then decrement the current digit by 1
            borrow_flag = 0;     //again updating it , for next operation
        }

        if (digit1 < digit2){    //checking whether subtracting element is greater than subtractor
            digit1 = digit1 + 10;  //if greater, taking the barrow from next number
            borrow_flag = 1;     //and updating flag variable, to decrement the next iteration number by 1  
        } 

        res = digit1 - digit2;            //subtracting 
        insert_first(headR, tailR, res);   //calling insert first logic function , to insert the result in result list
        temp1 = temp1->prev;         //updating temp, moving to prev number in list (subtracting is done from right -> left, so prev)
        if(temp2 != NULL)         //operand 2 is smaller than op1, so it may reach NULL before than op1,
           temp2 = temp2->prev;   //if it reached NULl, this line leads to segmenation fault, for this we checking the conidtion before moving op2 to prev
    } 
}
