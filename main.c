#include "apc.h"    //Include header file containing structure definitions and function prototypes

// flags for operation decider
char oper;
int positive_flag1 = 0, negative_flag1=0;
int positive_flag2 = 0, negative_flag2=0;

int main(int argc, char *argv[])
{
	printf(MAGENTA "---> Welcome to the Arbitrary Precision Calculator - where numbers have no limits <---\n" RESET);
    node *head1 = NULL, *tail1 = NULL, *head2 = NULL, *tail2 = NULL, *headR = NULL, *tailR = NULL;   //Linked List Pointers

    // Command line arguments Validation
	if (argc != 4){
		printf(RED"  ERROR: Incorrect number of arguments provided!\n"RESET);
		printf(RED"  Usage: a.out <operand1> <operator> <operand2>\n"RESET);
		printf(RED"  Example for Addition: ./a.out 123 + 456\n" RESET);
		return 0;
	}

	//operand validations - Ensures only digits (and optional sign) - (alphas, special chars not allowed)
	if (validate_operand(argv[1]) == FAILURE){
		printf(RED "  ERROR: Operand1 has non numerical characters\n" RESET);
        printf(RED "  Usage: Operand must contain only digits (Optional + or - sign is allowed at beginning)\n"RESET);
        return 0;
	}
	if (validate_operand(argv[3]) == FAILURE){
		printf(RED "  ERROR: Operand2 has non numerical characters\n" RESET);
        printf(RED "  Usage: Operand must contain only digits (Optional + or - sign is allowed at beginning)\n"RESET);
        return 0;
	}

	//Sign Detection - Checks first character of operands - Based on that Sets sign flags
	if (argv[1][0]=='+')      positive_flag1 = 1;
	else if(argv[1][0]=='-')  negative_flag1 = 1;
	else if (argv[1][0] >= '0' && argv[1][0] <= '9')  positive_flag1 = 1;     // number without sign
	else{
		printf(RED"  Invalid sign before operand1!"RESET);
		return 0;
	}

	if (argv[3][0]=='+')      positive_flag2 = 1;
	else if(argv[3][0]=='-')  negative_flag2 = 1;
	else if (isdigit(argv[3][0]))  positive_flag2 = 1;     // number without sign
	else{
		printf(RED"  Invalid sign before operand2!"RESET);
		return 0;
	}

    // List Creation - Stores digits in linked list
	int i=0;
	if (argv[1][0]=='+' || argv[1][0]=='-')   i=1;   //skipping
	while (argv[1][i] != '\0')      //running loop till operand1 null, to exract digits
	{
		int digit = argv[1][i] - '0';        //converting numerical char to digit
		insert_last(&head1, &tail1, digit);  //inserting that converted digit to list1
		i++;
	}

    i=0;
	if (argv[3][0]=='+' || argv[3][0]=='-')   i=1;
	while (argv[3][i] != '\0')      //running loop till operand2 null, to exract digits
	{
		int digit = argv[3][i] - '0';
		insert_last(&head2, &tail2, digit);
		i++;
	}

	printf("  Operand 1 : " YELLOW "%s\n" RESET, argv[1]);
	printf("  Operator  : " YELLOW "%s\n" RESET, argv[2]);
    printf("  Operand 2 : " YELLOW "%s\n" RESET, argv[3]);

    // Remove Leading Zeros  - to avoid comparison errors 
	remove_pre_zeros(&head1, &tail1);
	remove_pre_zeros(&head2, &tail2);

    oper = argv[2][0];    //Operator Extraction

	printf(GREEN "  Processing high-precision arithmetic...\n" RESET);

    switch(oper)    //Switch Case - Handles Arithematic operation
    {
		case '+':
		case '-':{
			printf("  Your Final Calculation Result : ");
			operation_decider(head1, tail1, head2, tail2, &headR, &tailR);     //Decides which operation to perform depending on signs
			if (headR != NULL){
				remove_pre_zeros(&headR, &tailR);    //to remove the zeros before the result
			    print_list(headR);
			}
			break;
		}
	
		case 'x':
		case 'X':{
			printf("  Your Final Calculation Result : ");
			if ((head1 == tail1 && head1->data==0) || (head2 == tail2 && head2->data==0)){    //means operand1 or operand2 has only one digit which is 0
				printf(GREEN "0\n" RESET);     //multiplication of any number with 0 will become 0 as result 
				return 0;
			}
			if ((positive_flag1 && negative_flag2) || (negative_flag1 && positive_flag2))  printf("-");
			multiplication(tail1,tail2, &headR, &tailR);
			print_list(headR);
			break;
		}

		case '/':{
			printf("  Your Final Calculation Result : ");
			if (head1 == tail1 && head1->data==0)   //means operand 1 has only one digit which is 0
				printf(GREEN "0\n" RESET);
			else if(head2 == tail2 && head2->data==0)       //when operand2 is zero
				printf("  INFO: Cannot divide by Zero\n");
			else if(compare_list(head1, head2) == OPERAND2)   //if operand1 is less than  operand2
				printf(GREEN "0\n" RESET);
			else{
				if ((positive_flag1 && negative_flag2) || (negative_flag1 && positive_flag2)) printf("-");
				division(head1, head2, tail2, &headR, &tailR);
				print_list(headR);
			}
			break;
		}

		default:  printf(RED "   ERROR: Invalid operator\n" RESET);
	}
}



