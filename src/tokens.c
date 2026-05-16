#include "tokens.h"

char* buffer;  // store the command

int get_command(){
    buffer = NULL;
    size_t n = 0;
    
    if (getline(&buffer, &n, stdin) == -1){
        perror("getline error");
        return 0;
    }
    buffer[strlen(buffer) - 1] = '\0';  // remove '\n'
    return 1;
}


int split_command(Command* cmd){
    char *tok;
    int i = 0;  // temperory counter for cmd->nums

    tok = strtok(buffer, " ");
    while (tok != NULL)
    {
        cmd->tokens[i++] = tok;
        tok = strtok(NULL, " ");
    }
    

    cmd->tokens[i++] = NULL;
    cmd->nums = i;
    return i;
}
