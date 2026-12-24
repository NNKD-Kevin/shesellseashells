#include <stdio.h> //fprintf,printf,stderr,getchar,perror
#include <string.h>  //strncmp,strtok
#include <stdlib.h> //malloc,realloc,free,exit,,execvp
#include <unistd.h> //fork(),chdir(),exec(),pid_t, pipe()
#include <sys/wait.h> //waitpid
#include <ctype.h>
#include <time.h>
#include "words.h"
#include "wordle.h"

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
