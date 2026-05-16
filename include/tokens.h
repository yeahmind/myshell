#ifndef TOKEN_H
#define TOKEN_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TOKENS 128

typedef struct 
{
    char *tokens[MAX_TOKENS];  // store all tokens
    int nums;                  // indicate that how much tokens
}Command;


int get_command();  // get command from terminal, if true return 1 or 0
int split_command(Command* cmd);            // spilt command into a sequence of tokens, if true return how much tokens we split or -1 

#endif // TOKEN_H