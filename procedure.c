#include <stdio.h> //fprintf,printf,stderr,getchar,perror
#include <string.h>  //strncmp,strtok
#include <stdlib.h> //malloc,realloc,free,exit,,execvp
#include <unistd.h> //fork(),chdir(),exec(),pid_t, pipe()
#include <sys/wait.h> //waitpid
#include <ctype.h>
#include <time.h>
#include "procedure.h"
#define buffersize 1024
char *read_input(void){
    int buf_size = buffersize;
    char*buffer=malloc(sizeof(char)*buf_size);
    int position=0;
    int reader;
    if (!buffer) {
    fprintf(stderr, "myshell: allocation error\n");
    exit(EXIT_FAILURE);}
    while(1){
        reader=getchar();
        if (reader==EOF && position==0){
            free(buffer);
            printf("\n");
            exit(EXIT_FAILURE);}
        if (reader==EOF || reader=='\n'){
            buffer[position]='\0';
            return buffer;}
        else{
            buffer[position]=reader;
        } 
        position++;
        if (position>=buf_size){
            buf_size+=buffersize;
            buffer=realloc(buffer,buf_size);
            if (!buffer) {
                fprintf(stderr, "myshell: allocation error\n");
                exit(EXIT_FAILURE);}
        }
    }
}

char** parsing(char* line){
    int buf_size=64,position=0;
    char**tokens=malloc(buf_size*sizeof(char*));
    char*token;

    if (!tokens) {
    fprintf(stderr, "myshell: allocation error\n");
    exit(EXIT_FAILURE);
  }
    token=strtok(line," \t\n");
    while (token!=NULL){
        tokens[position]=token;
        position++;
        if (position>=buf_size){
            buf_size+=64;
            tokens=realloc(tokens,buf_size*sizeof(char*));
            if (!tokens) {
                fprintf(stderr, "myshell: allocation error\n");
                exit(EXIT_FAILURE);
  }}
        token=strtok(NULL," \t\n");
        }
    tokens[position]=NULL;
    return tokens;
}

//Split input into separate commands by |
char** split_pipes(char* input, int* num_cmnds){
    *num_cmnds=1;
    for (int i=0;input[i];i++){
        if (input[i]=='|'){(*num_cmnds)++;}
    }
    char** cmds=malloc(*num_cmnds*sizeof(char*));
    char* token=strtok(input,"|");
    int i=0;
    while(token!=NULL && i<*num_cmnds){
        char* trimmed=token;
        //Find the starting point of the command
        while (*trimmed==' '| *trimmed=='\t' | *trimmed=='\n'){trimmed++;}
        char* end=trimmed+strlen(trimmed)-1;
        //Find the ending point of the command
        while(end>trimmed && (*end==' '| *end=='\t' | *end=='\n')){end--;}
        *(end+1)='\0';

        if (*trimmed){
            cmds[i]=trimmed;
            i++;}
        token=strtok(NULL,"|");
    }
    *num_cmnds=i;
    return cmds;
}








int launch(char** args){
    pid_t pid,wpid;
    int status;
    //Split into 2 processes
    pid=fork();
    
    //Child process
    if (pid==0){
        if (execvp(args[0],args)==-1){perror("myshell");}
    exit(EXIT_FAILURE);}
    //Forking error
    else if (pid<0){
        perror("myshell");
    }
    //Parent process
    else{
        do{
            wpid=waitpid(pid,&status,WUNTRACED);
        } while(!WIFEXITED(status) && !WIFSIGNALED(status)); 
    }
    return 1;
}
