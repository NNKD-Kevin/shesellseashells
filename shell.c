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
    if (!buffer) {
    fprintf(stderr, "myshell: allocation error\n");
    exit(EXIT_FAILURE);}
    while(1){
        reader=getchar();
        if (reader==EOF && position==0){
            fprintf(stderr, "myshell: allocation error\n");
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

#define TOKEN_DELIM " \t\r\n\a"
char** parsing(char* line){
    int buf_size=64,position=0;
    char**tokens=malloc(buf_size*sizeof(char*));
    char*token;

    if (!tokens) {
    fprintf(stderr, "myshell: allocation error\n");
    exit(EXIT_FAILURE);
  }
    token=strtok(line,TOKEN_DELIM);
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

//Built-in Shell Commands (Need to be execute by the shell)
int cd(char**args);
int help(char**args);
int quit(char**args);

char* builtin_str[]={"cd","help","quit"};
int (*builtin_func[])(char**)={&cd,&help,&quit};
int num_builtins(){return sizeof(builtin_str)/sizeof(char*);}


int cd(char**args){
    if (args[1]==NULL){fprintf(stderr,"Error: Expected argument to \"cd\"\n");}
    else{
        if (chdir(args[1])!=0){
            perror("myshell");
        }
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
    char* line;
    char** args;
    int status = false;
    do{
    printf("> ");
    line = read_input();
    args=parsing(line);
    status=execute(args);
    free(line);
    free(args);} while (status);
}