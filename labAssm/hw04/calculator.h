/* ---------------------------------------------------------------------------------------
 *
 * \file       calculator.h
 * \author     Kyaw Htet Lin
 * \date       2024/11/02
 * \brief      Calculator for large numbers under 100 digits
 *
 *  It can handle four basic calculation: addition, subtraction, multiplication, division.
 *  The desired operation is chosen by calculate(..) function
 *
--------------------------------------------------------------------------------------- */
 
#ifndef CALCULATOR_H
#define CALCULATOR_H


/* This function verifies if the input string is a number and return 0 */
int isnumber(char** pString, int count, int* neg); 


/* Converts operator string into int: 1-4; 0 is returned when error occurs */
int operationType(char* operator);


/* Adds two numbers and store it in <char* result> and return its size */
int add2Numbers(char** result, char** big_num, int max_size, char** small_num, int min_size);
/* ----------------------------------------------------
************************ INPUTS ***********************
result          : <char**> pointer to <char* result> string
big_num         : <char**> pointer to <char* big_num>
max_size        : <int> length of big_num
small_num       : <char**> pointer to <char* small_num>
min_size        : <int> length of small_num
************************ OUTPUTS **********************
result_size     : <int> length of result
---------------------------------------------------- */


/* Subtracts two numbers and store it in <char* result> and return its size */
int subtract2Numbers(char** result, char** big_num, int max_size, char** small_num, int min_size);
/* ----------------------------------------------------
************************ INPUTS ***********************
result          : <char**> pointer to <char* result> string
big_num         : <char**> pointer to <char* big_num>
max_size        : <int> length of big_num
small_num       : <char**> pointer to <char* small_num>
min_size        : <int> length of small_num
************************ OUTPUTS **********************
result_size     : <int> length of result
---------------------------------------------------- */


/* Multiply two numbers and store it in <char* result> and return its size */
int multiply2Numbers(char** result, char** big_num, int max_size, char** small_num, int min_size);
/* ----------------------------------------------------
************************ INPUTS ***********************
result          : <char**> pointer to <char* result> string
big_num         : <char**> pointer to <char* big_num>
max_size        : <int> length of big_num
small_num       : <char**> pointer to <char* small_num>
min_size        : <int> length of small_num
************************ OUTPUTS **********************
result_size     : <int> length of result
---------------------------------------------------- */


/* Divide two numbers and store it in <char* result> and return its size */
int divide2Numbers(char** result, char** operand1, int count1, char** operand2, int count2, int swap_operand, int max_size);
/* ----------------------------------------------------
************************ INPUTS ***********************
result          : <char**> pointer to <char* result> string
operand1        : <char**> pointer to <char* operand1> string
count1          : <int> length of operand1
operand2        : <char**> .. (same as operand1)
count2          : <int> ..
swap_operand    : <int> (operand1 >= operand2) ? 0 : 1
max_size        : <int> max(count1, count2)
************************ OUTPUTS **********************
result_size     : <int> length of result
---------------------------------------------------- */


/* Decide which operation to do, calculate, store it in <char* result> and returns error code */
int calculate(char** result, int operation, char** operand1, int count1, int neg1, char** operand2, int count2, int neg2);
/* ----------------------------------------------------
************************ INPUTS ***********************
result          : <char**> pointer to <char* result> string
operation       : <int> operation type; 1=add, 2=subtract, 3=multiply, 4=divide
operand1        : <char**> pointer to <char* operand1> string
count1          : <int> length of operand1
neg1            : <int> 0=postive, 1=negtive
operand2        : <char**> .. (same as operand1)
count2          : <int> ..
neg2            : <int> ..
************************ OUTPUTS **********************
error           : <int> 0=success, 2=wrong operation
---------------------------------------------------- */

#endif
