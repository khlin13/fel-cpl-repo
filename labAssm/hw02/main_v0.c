#include <stdio.h>
 
int char2int(char operand[], int size, long long int* op_int, short int* multiplier, short int* is_negative) {
    int i = 0;
    if (operand[0] == '-') { // if negative
        *is_negative = 1;
        i++;
    }
    if (operand[i] == '0') { // setting multiplier for x and o
        if (operand[i+1] == 'x') { // hexadecimal
            *multiplier = 16;
            i = i+2;
        }
        else { // octadecimal
            *multiplier = 8;
            i++;
        }
    }
    //printf("multiplier: %d\n", *multiplier);  
    while (operand[i] != '\0' && i < size) {
        int num;
        if ('0' <= operand[i] && operand[i] <= '9') num = operand[i] - '0';
        else if ('A' <= operand[i] && operand[i] <= 'F') num = operand[i] - 'A' + 10;
        else return 1;
        if (num < *multiplier) *op_int = (*op_int)*(*multiplier) + num; 
        else return 1;
        //printf("itr: %d, op_int: %d\n", i, *op_int);
        i++;
    }
    //printf("operand value in decimal: %lld\n", *op_int);
    return 0;
}
 
int main(int argc, char *argv[]) {
    char otype;
    if (argc>1) otype = *(argv[1]);  // output number system    
    else {
        printf("Error: no CMD argument\n"); 
        return 1;
    }
 
    // INPUTS
    // ----------------------------------
    // operand1: 2^-31<=n<2^31 <d, x, o>
    // operator: string <+, -< *, />
    // operand2: 2^-31<=n<2^31 <d, x, o>
    // ----------------------------------   
     
    char operand1[33];
    char operand2[33];
    char operator[10];
    int sf = scanf("%s\n%s\n%s", operand1, operator, operand2);
     
    if (sf == 3) {  // checking if there are three inputs
        if (operator[1] == '\0') { // should only contain one char
            // assign operation type
            int operation;
            if (operator[0] == '+') operation = 1;
            if (operator[0] == '-') operation = 2;
            if (operator[0] == '*') operation = 3;
            if (operator[0] == '/') operation = 4;
            long long int op1 = 0;  // operand1 in decimal
            long long int op2 = 0;  // operand2 in decimal
            short int mp1 = 10;  // set decimal as default
            short int mp2 = 10;  // set decimal as default
            short int neg1 = 0;  // negative? (true or false)
            short int neg2 = 0;  // same fro operand2
 
            // check 1st operand
            int error;
            error = char2int(operand1, 33, &op1, &mp1, &neg1);
            //printf("op1: %lld\n", op1);
            //printf("neg1: %d\n", neg1);
            if (error) {
                printf("Error: wrong operands\n"); 
                return 3;
            }
 
            // check 2nd operand
            error = char2int(operand2, 33, &op2, &mp2, &neg2);
            //printf("op2: %lld\n", op2);
            //printf("neg2: %d\n", neg2);
            if (error) {
                printf("Error: wrong operandsi\n"); 
                return 3;
            }
 
            // perform four basic calculation
            long long int result;
            switch (operation) {
            case 1:  // add
                if (neg1) op1 = -op1;
                if (neg2) op2 = -op2;
                result = op1 + op2;
                break;
            case 2:  // subtract
                if (neg1) op1 = -op1;
                if (neg2) op2 = -op2;
                result = op1 - op2;
                break;
            case 3:  // multiply
                result = op1 * op2;
                if (neg1 != neg2) result = -result;
                break;
            case 4:  // divide
                if (op2 == 0) {
                    printf("Error: Division by zero\n"); 
                    return 3;
                }
                result = op1 / op2;
                if (neg1 != neg2) result = -result;
                break;
            default:
                printf("Error: wrong operator\n");
                return 2;
            }
             
            // printing the result in desired format <d, o, x>
            if (otype == 'd') printf("%lld\n", result);
            else if (otype == 'o') {
                char result_o[33];
                int i = 0;
                long long int temp = result;
                 
                if (temp < 0) { // checking if temp is negative
                    temp = -temp;
                    printf("-");
                }
                while (temp > 8 && i < 33) {
                    result_o[i] = '0' + (temp % 8);
                    temp = temp / 8;
                    i++;
                }
                result_o[i] = '0' + temp;
                printf("0");  // printig prefix
                for (; i >= 0; i--) printf("%c", result_o[i]);
            }
            else if (otype == 'x') {
                char result_x[33];
                int i = 0;
                long long int temp = result;
                int r;  // remainder
                if (temp < 0) { // checking if temp is negative
                    temp = -temp;
                    printf("-");
                }
                while (temp > 16 && i < 33) {
                    r = temp % 16;
                    if (r < 10) result_x[i] = '0' + r;
                    else result_x[i] = 'A' + r - 10;
                    temp = temp / 16;
                    i++;
                }
                if (temp < 10) result_x[i] = '0' + temp;
                else result_x[i] = 'A' + temp - 10;
                printf("0");  // printing prefix
                printf("x");  // printing prefix
                for (; i >= 0; i--) printf("%c", result_x[i]);
            }
            else {
                printf("Error: unknown error\n"); 
                return 1;
            }
        }
        else {
            printf("Error: wrong operator\n"); 
            return 2;
        }
    }
    else {
        printf("Error: unknown error\n"); 
        return 1;
    }
    return 0;
}
