#include <stdio.h> //fprintf,printf,stderr,getchar,perror
#include <string.h>  //strncmp,strtok
#include <stdlib.h> //malloc,realloc,free,exit,,execvp
#include <unistd.h> //fork(),chdir(),exec(),pid_t
#include <sys/wait.h> //waitpid
#define buffersize 1024
char *read_input(void){
    int buf_size = buffersize;
    char*buffer=malloc(sizeof(char)*buf_size);
    int position=0;
    int reader;

    while(1){
        reader=getchar();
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
        }
    }
}

#define TOKEN_DELIM " \t\r\n\a"
char** parsing(char* line){
    int buf_size=64,position=0;
    char**tokens=malloc(buf_size*sizeof(char*));
    char*token;
    
    token=strtok(line,TOKEN_DELIM);
    while (token!=NULL){
        tokens[position]=token;
        position++;
        if (position>=buf_size){
            buf_size+=64;
            tokens=realloc(tokens,buf_size*sizeof(char*));}
        token=strtok(NULL,TOKEN_DELIM);
        }
    tokens[position]=NULL;
    return tokens;
}

int launch(char** args){
    pid_t pid,wpid;
    int status;
    //Split into 2 processes
    pid=fork();
    
    //Child process
    if (pid==0){
        if (execvp(args[0],args)==-1){perror('Error');}
    exit(EXIT_FAILURE);}
    //Forking error
    else if (pid<0){
        perror("Error");
    }
    //Parent process
    else{
        do{
            wpid=waitpid(pid,&status,WUNTRACED);
        } while(!WIFEXITED(status) && !WIFSIGNALED(status)); 
    }
    return 1;
}




int main(){
    char* line;
    char** args;
    int status;
    char quitcode[0x20]="quit";
    bool running=true;
    while (status){
    printf("> ");
    line = read_input();
    args=parsing(line);
    status=launch(args);
    if (strncmp(line,quitcode,4)==0){status=0;}
    printf("%s\n",line);
    free(line);
    free(args);}
}