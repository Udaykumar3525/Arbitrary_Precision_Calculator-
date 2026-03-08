#include "apc.h"

void multiplication(node *tail1, node *tail2, node **headR, node **tailR)
{
    node *temp1 = tail1;               //used to traverse operand1 (from last digit)
    node *temp2 = tail2;               //used to traverse operand2 (from last digit), for each digit of operand 1
    int count = 0, mul, data, carry=0;
    node *headR1 = NULL, *tailR1 = NULL;   //stores final accumulated result (adding pervious mul result with current iteration mul result)
    node *headR2 = NULL, *tailR2 = NULL;   //stores current multiplication result

    while(temp2 != NULL)  // Traverse operand2 from last digit to first digit
    {
        int i = count;
        carry = 0;         //resting carry
        while(i>0){                            //Insert shifting zeros, adds zeros for next digits multiplications
            insert_first(&headR2, &tailR2, 0);
            i--;
        }
        
        //multiply single digit of operand2 with entire operand1
        while(temp1 != NULL)   
        {
            mul = temp2->data * temp1->data + carry;    //multiplication
            data = mul%10;          //Extract single digit - last digit of multiplication result
            carry = mul/10;       //Updating carry
            if (count==0)       //for 1st iteration , directly store in headR1
                insert_first(&headR1, &tailR1, data);
            else
                insert_first(&headR2, &tailR2, data);   //For next iterations, store in headR2 (partial result)

            temp1 = temp1->prev;    // Move to previous digit of operand1
        }
        if (carry != 0){
            if (count==0)   insert_first(&headR1, &tailR1, carry);
            else            insert_first(&headR2, &tailR2, carry);
        }

        if (count>0){       //If this is not first iteration,add partial result (headR2) + with previous result (headR1)
            node *headAR = NULL, *tailAR = NULL;
            addition(tailR1, tailR2, &headAR, &tailAR);    // Add previous result + current partial result
            delete_list(&headR1, &tailR1);     // Delete old lists, R1 and R2
            delete_list(&headR2, &tailR2);
            headR1 = headAR;                 // Updating result list
            tailR1 = tailAR;
            headAR = tailAR = NULL;     //reset temporary pointers for next iteration
        }
        count++;           //Increase shift count for next digit
        temp1 = tail1;           //Reset temp1 to last digit of operand1 - for traversal
        temp2 = temp2->prev;    //Moving  temp to next digit of operand2
    }
    //Assigning final result to output pointers
    (*headR) = headR1;
    (*tailR) = tailR1;
}
