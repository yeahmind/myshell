#include <stdio.h>
#include "tokens.h"
#include "parse.h"

int get_command();
int split_command(Command* cmd);
int excute_command(Command* cmd, char* envp[]);

int main(int argc, char* argv[], char* envp[]){
    
    Command cmd;
    cmd.nums = 0; 

    while (1) {
        printf("asd>");
        if (get_command()){
            split_command(&cmd);
        }

        excute_command(&cmd,envp);
        
    }

}