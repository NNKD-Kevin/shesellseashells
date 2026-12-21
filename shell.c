#include <stdio.h> //fprintf,printf,stderr,getchar,perror
#include <string.h>  //strncmp,strtok
#include <stdlib.h> //malloc,realloc,free,exit,,execvp
#include <unistd.h> //fork(),chdir(),exec(),pid_t, pipe()
#include <sys/wait.h> //waitpid
#include <ctype.h>
#include <time.h>
#include "words.h"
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


//Built-in Shell Commands (Need to be execute by the shell)
int cd(char**args);
int help(char**args);
int quit(char**args);
int wordle(char **args);
char* builtin_str[]={"cd","help","quit","wordle"};
int (*builtin_func[])(char**)={&cd,&help,&quit,&wordle};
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

int load_words(char words[][6], int max){
    char *buf = malloc(wordle_words_txt_len + 1);
    memcpy(buf, wordle_words_txt, wordle_words_txt_len);
    buf[wordle_words_txt_len] = '\0';          // xxd's array has no terminator

    int n = 0;
    for (char *t = strtok(buf, " \r\n\t"); t && n < max; t = strtok(NULL, " \r\n\t")){
        if (strlen(t) == 5) strcpy(words[n++], t);   // length check prevents overflow
    }
    free(buf);
    return n;
}
#define RESET  "\033[0m"
#define GREEN  "\033[42;30m"    // green background, black text
#define YELLOW "\033[43;30m"
#define GREY   "\033[100;37m"
void print_tile(char letter, int state) {   // 2 = green, 1 = yellow, 0 = grey
    const char *color = state == 2 ? GREEN : state == 1 ? YELLOW : GREY;
    printf("%s %c " RESET, color, letter);
}

int wordle(char** args){
    char words[3000][6];
    int num_words=load_words(words,3000);
    int pick=rand()%num_words;
    char* ans=words[pick];
    int tries=6;
    int correct=1;
    char guess[64];
    //printf("%s\n",ans);
    printf("Enter a 5-letter words to guess the secret word\n");
    
    while (correct!=0 && tries>0){
        printf("$");
        fgets(guess, sizeof(guess), stdin);
        guess[strcspn(guess, "\n")] = '\0';
        if (strlen(guess) != 5){
            puts("Enter a 5-letter word.");
            continue;}
        int valid=1;
        for(int i=0;guess[i];i++){
            if  (!isalpha(guess[i])){valid=0;}
        if (!valid){puts("Enter a 5-letter word.");continue;}
        }
        for (int i=0;guess[i];i++){
            guess[i]=toupper((unsigned char)guess[i]);
        }
        correct=strncmp(guess,ans,5);
        tries--;
        int checked[5];
        int states[5];
        //Reset
        int freq[26] = {0};
        for (int i=0;guess[i];i++){checked[i]=0;}
        for (int i=0;ans[i];i++){
        freq[ans[i] - 'A']++;}
        //Check correct
        for (int i=0;guess[i];i++){
            if (guess[i]==ans[i]){
                checked[i]=1;
                states[i]=2;
                freq[ans[i] - 'A']--;
            }
        }
        //Check others
        for (int i=0;guess[i];i++){
            if (checked[i]!=1){
                if (freq[guess[i]-'A']==0){states[i]=0;}
                else{states[i]=1;freq[guess[i] - 'A']--;}
            }
        }
        //Print results
        for (int i=0;guess[i];i++){
            print_tile(guess[i],states[i]);
        }
        printf(" Remaining chances: %d\n",tries);
    }
    if (correct){printf("\nYou lose! The word is %s\n",ans);}
    else{puts("\nYou won!");}
    return 1;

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
