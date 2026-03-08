#include "apc.h"   

void addition(node *tail1, node *tail2, node **headR, node **tailR)
{
    //taking temporrary variables to traverse the two lists
    node *temp1 = tail1;
    node *temp2 = tail2;
    int digit1, digit2, sum, data, carry = 0;

    while (temp1 != NULL || temp2 != NULL)       //traversing two lists
    {
        //chceking before accesing data in list, whether it reached NULL or not
        digit1 = (temp1 != NULL) ? temp1->data : 0;
        digit2 = (temp2 != NULL) ? temp2->data : 0;

        sum = digit1 + digit2 + carry;
        data = sum%10;    // Store digit which is adding to list 
        carry = sum/10;   //carry - to add for next iteration data
        insert_first(headR, tailR, data);

        //for Traversing 
        if(temp1 != NULL)
            temp1 = temp1->prev;
        if(temp2 != NULL)
            temp2 = temp2->prev;
    }
    if (carry == 1)       //adds the last carry into the result list
        insert_first(headR, tailR, carry);
}
