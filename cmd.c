#include <stdio.h> //fprintf,printf,stderr,getchar,perror
#include <string.h>  //strncmp,strtok
#include <stdlib.h> //malloc,realloc,free,exit,,execvp
#include <unistd.h> //fork(),chdir(),exec(),pid_t, pipe()
#include <sys/wait.h> //waitpid
#include <ctype.h>
#include <time.h>
#include "cmd.h"
#include "wordle.h"
#include "portscan.h"
#include "game.h"
#include "cfour.h"
#include "chess.h"
char* builtin_str[]={"cd","help","quit","wordle","portscan","devicescan","rpshost","rpsplay","cfourhost","cfourplay","chesshost","chessplay"};
int (*builtin_func[])(char**)={&cd,&help,&quit,&wordle,&portscan,&devicescan,&rpshost,&rpsplay,&cfourhost,&cfourplay,&chesshost,&chessplay};
int num_builtins(){return sizeof(builtin_str)/sizeof(char*);}

int cd(char**args){
    char *dir=args[1];
    if (dir==NULL){
        dir=getenv("HOME");
        if (dir==NULL){
            fprintf(stderr,"myshell: cd: HOME not set\n");
            return 1;
        }
    }
    if (chdir(dir)!=0){
        perror("myshell");
    }
    return 1;
}


int help(char**args){
    int i;
    printf("Kevin's Brilliant Shell\n");
    printf("Type program names and arguments, and hit enter.\n");
    printf("The following are built in:\n");

    for (i=0;i<num_builtins();i++){
        printf(" %s\n",builtin_str[i]);
    }
    printf("Use the man command for information on other programs.\n");
    return 1;
}

int quit(char** args){
    return 0;
}
