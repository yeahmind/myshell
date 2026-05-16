#include "parse.h"

char* full_path;


int check_filepath(Command* cmd, char* envp[]){
    
    if ( strlen(cmd->tokens[0]) <= 1 ){
        return 0;
    }

    char *c = cmd->tokens[0];  // command name

    // situation 1 : 
    if ( c[0] == '/' || (c[0] == '.' && c[1] == '/') ) {
        if ( access(c, F_OK) == -1 ) return 0;
        return 1;
    }
        

    // situation 2 :
    // find index of PATH in envp
    int pos = 0;
    while( envp[pos] != NULL ){
        if (strstr(envp[pos],"PATH") != NULL ) break;
        pos++;
    }

    // cut $PATH into tokens using delimiter colon
    int i = 0;
    char* path[256];
    
    char* PATH_bak = (char*)malloc( (strlen(envp[pos])-5) * sizeof(char)); // skip "PATH="
    strncpy(PATH_bak, envp[pos]+5, strlen(envp[pos]+5));
    char* tok = strtok(PATH_bak, ":"); 
    while (tok != NULL)
    {
        path[i++] = tok;
        tok = strtok(NULL, ":");
    }
    path[i] = NULL; // set NULL
    

    // check if file path is exsist
    i = 0;
    
    full_path = (char *) malloc(128*sizeof(char));
    while ( path[i] != NULL )
    {
        snprintf(full_path, 128, "%s/%s", path[i], c);
        i++;
        if ( access(full_path, F_OK) != -1 ) break;
    }

    if ( path == NULL ) return 0;

    return 1;
}

int excute_command(Command* cmd, char* envp[]){
    
    if ( !check_filepath(cmd, envp) ){
        return 0;
    }
    
    if ( fork() == 0){
        execve(full_path, &cmd->tokens[0], envp);
        perror("myshell: execve completely failed");
    }

    wait(NULL);

    return 0;
}