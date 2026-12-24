#include <stdio.h> //fprintf,printf,stderr,getchar,perror
#include <string.h>  //strncmp,strtok
#include <stdlib.h> //malloc,realloc,free,exit,,execvp
#include <unistd.h> //fork(),chdir(),exec(),pid_t, pipe()
#include <sys/wait.h> //waitpid
#include <ctype.h>
#include <time.h>
#include "procedure.h"
#include "cmd.h"
#define buffersize 1024



int execute(char** args){
    int i;
    //Return if no command is found
    if (args[0]==NULL){return 1;}
    
    for (i=0;i<num_builtins();i++){
        if (strcmp(args[0],builtin_str[i])==0){
            return (*builtin_func[i])(args);
        }
    }
    return launch(args);
}

int main(){
    srand(time(NULL)); 
    char* line;
    char** args;
    int status =1;
    puts("Welcome to Kevin's Brilliant Shell");
    do{
    char** args=NULL;
    printf("> ");
    line = read_input();
    int num_cmds;
    char** cmds=split_pipes(line,&num_cmds);

    if (num_cmds==0){
        free(line);
        free(cmds);
        continue;
    }

    if (num_cmds==1){
        args=parsing(cmds[0]);
        status=execute(args);
    }

    else{
        int num_pipes=num_cmds-1;
        int pipes[num_pipes][2];
        int pids[num_cmds];
        int fd[2];
        int idx=0;
        //Create all the pipes first
        for (int i=0;i<num_pipes;i++){
            if (pipe(pipes[i])==-1){
                perror("pipe");
                exit(1);
            }
        }
        //Create and adjust all the child processes
        for (int i=0;i<num_cmds;i++){
            pid_t pid=fork();
            if (pid==-1){perror("fork");exit(1);}
            if (pid==0){
                if (i>0){
                    dup2(pipes[i-1][0],STDIN_FILENO);}
                if (i<num_cmds-1){
                    dup2(pipes[i][1],STDOUT_FILENO);}
                for(int j=0;j<num_pipes;j++){
                    close(pipes[j][0]);
                    close(pipes[j][1]);
                }
                char** args=parsing(cmds[i]);
                if (execvp(args[0],args)==-1){
                    perror("myshell");
                    exit(EXIT_FAILURE);
                }
            }
            pids[i]=pid;
        }
        for (int i=0;i<num_pipes;i++){
            close(pipes[i][0]);
            close(pipes[i][1]);
        }
        for (int i=0;i<num_cmds;i++){
            waitpid(pids[i],NULL,0);
        }
        
    }
    free(line);
    free(cmds);
    free(args);} while (status);
}
