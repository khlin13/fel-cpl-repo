#ifndef NUMERIC_H
#define NUMERIC_H

typedef struct numberDictTag{
        char in_word[50];
        int numeric;
} NumberDict;


int read_dict(char *filepath, NumberDict numbers_word[]);

int perform_calculation(char input[], NumberDict numbers_word[], int num_count, NumberDict orders_word[], int orders_count);


#endif
