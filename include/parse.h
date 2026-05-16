#ifndef PARSE_H
#define PARSE_H

#include "tokens.h"
#include <unistd.h>
#include <string.h>
#include <sys/wait.h>

int parse_command(Command* cmd);
int check_filepath(Command* cmd, char* envp[]);
int excute_command(Command* cmd, char* envp[]);

#endif