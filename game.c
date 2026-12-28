#include "game.h"
#include <stdio.h> //fprintf,printf,stderr,getchar,perror
#include <string.h>  //strncmp,strtok
#include <stdlib.h> //malloc,realloc,free,exit,,execvp
#include <unistd.h> //fork(),chdir(),exec(),pid_t, pipe()
#include <sys/wait.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <errno.h>
#include <ifaddrs.h>
#include <net/if.h>

int recv_line(int fd, char* buf,size_t size){
    size_t len=0;
    while (len<size-1){
        char c;
        if (recv(fd,&c,1,0)<=0){return 0;}
        if (c=='\n'){buf[len]='\0';return 1;}
        else{buf[len]=c;len++;}
    }
}

void print_room_code(void){
    struct ifaddrs *list, *p;
    if (getifaddrs(&list)==-1){perror("getifaddrs");return;}

    for (p=list;p!=NULL;p=p->ifa_next){
        //Check if the IP is not the correct type of IP
        if (p->ifa_addr==NULL||p->ifa_addr->sa_family!=AF_INET){continue;}
        //Check if it is not local IP
        if (p->ifa_flags & IFF_LOOPBACK ){continue;}
        struct sockaddr_in *a = (struct sockaddr_in *)p->ifa_addr;
        printf("Room code: %08X\n", (unsigned)ntohl(a->sin_addr.s_addr));
        break;
    }
    freeifaddrs(list);
}


int rpshost(char** args){
    int fd=socket(AF_INET,SOCK_STREAM,0);
    struct sockaddr_in addr={0};
    addr.sin_family=AF_INET;
    addr.sin_port=htons(8080);
    addr.sin_addr.s_addr=htonl(INADDR_ANY);
    if (bind(fd,(struct sockaddr *)&addr,sizeof(addr))==-1){
        perror("myshell"); return 1;
    }
    puts("THE AMAZING ROCK PAPER SCISSORS GAME HAS STARTED. WAITING FOR PLAYERS TO JOIN");
    print_room_code();
    if (listen(fd,2)==-1){perror("listen");return 1;}
    char instruction[]="Make a move. Type either rock, paper or scissors and hit Enter\n";
    int score_1=0;
    int score_2=0;
    int state=0;
    //Creating players
    int player1_id=accept(fd,NULL,NULL);
    send(player1_id,"You're in. Waiting for player 2.\n",strlen("You're in. Waiting for player 2.\n"),0);
    int player2_id=accept(fd,NULL,NULL);
    send(player2_id,"You're in.\n",strlen("You're in.\n"),0);
    send(player1_id,"You are Player 1\n",strlen("You are Player 1\n"),0);
    send(player1_id,instruction,strlen(instruction),0);
    send(player2_id,"You are Player 2\n",strlen("You are Player 2\n"),0);
    send(player2_id,instruction,strlen(instruction),0);

    //Game loop
    while (1){
    //Playing moves
    char moves_1[64];
    if (!recv_line(player1_id, moves_1, sizeof(moves_1))) {
        puts("Player 1 disconnected");
        return 1;}
    printf("Player 1 plays %s\n",moves_1);

    char moves_2[64];
    if (!recv_line(player2_id, moves_2, sizeof(moves_2))) {
        puts("Player 2 disconnected");
        return 1;}
    printf("Player 2 plays %s\n",moves_2);
    
    if (strcmp(moves_1,moves_2)==0){state=0;}
    else if ((strcmp(moves_1,"rock")==0&&strcmp(moves_2,"scissors")==0)
    ||    (strcmp(moves_1,"paper")==0&&strcmp(moves_2,"rock")==0)
    ||    (strcmp(moves_1,"scissors")==0&&strcmp(moves_2,"paper")==0)
){state=1;}
    else {state=2;}
    if (state==0){
        send(player1_id,"Draw!\n",strlen("Draw!\n"),0);
        send(player2_id,"Draw!\n",strlen("Draw!\n"),0);
        puts("Draw!");
    }
    if (state==1){
        send(player1_id,"You won!\n",strlen("You won!\n"),0);
        send(player2_id,"You lost!\n",strlen("You lose!\n"),0);
        puts("Player 1 won!");
        score_1++;
        printf("Scores: %d:%d",score_1,score_2);
    }
    if (state==2){
        send(player2_id,"You won!\n",strlen("You won!\n"),0);
        send(player1_id,"You lost!\n",strlen("You lose!\n"),0);
        puts("Player 2 won!");
        score_2++;
        printf("Scores: %d:%d\n",score_1,score_2);
    }
    char out1[64];
    char out2[64];
    snprintf(out1, sizeof(out1), "Score: you %d, opponent %d\n", score_1, score_2);
    snprintf(out2, sizeof(out2), "Score: you %d, opponent %d\n", score_2, score_1);
    send(player1_id, out1, strlen(out1), 0);
    send(player2_id,out2,strlen(out2),0);
    send(player1_id,"Rematch? Type y/n\n",strlen("Rematch? Type y/n\n"),0);
    send(player2_id,"Rematch? Type y/n\n",strlen("Rematch? Type y/n\n"),0);
    char dec_1[64];
    if (!recv_line(player1_id, dec_1, sizeof(dec_1))) {
        puts("Player 1 disconnected");
        return 1;}
    printf("Player 1 chooses %s\n",dec_1);
    char dec_2[64];
    if (!recv_line(player2_id, dec_2, sizeof(dec_2))) {
        puts("Player 1 disconnected");
        return 1;}
    printf("Player 2 chooses %s\n",dec_2);
    int again = strcmp(dec_1, "y") == 0 && strcmp(dec_2, "y") == 0;
    const char *verdict = again ? "Next round!\n" : "Game over\n";
    send(player1_id, verdict, strlen(verdict), 0);
    send(player2_id, verdict, strlen(verdict), 0);
    if (!again) break;
}
    close(fd);
    close(player1_id);
    close(player2_id);
    return 1;
}







int rpsplay(char** args){
    if (args[1]==NULL ){
        printf("usage: rpsplay <room code>\n");
        return 1;
    }
    
    //Build a socket
    int fd=socket(AF_INET,SOCK_STREAM,0);
    struct sockaddr_in addr = {0};
    addr.sin_family=AF_INET;
    addr.sin_port=htons(8080);
    unsigned long code=strtoul(args[1], NULL, 16);
    addr.sin_addr.s_addr=htonl(code);
    //Connect to server
    if (connect(fd,(struct sockaddr *)&addr,sizeof(addr))){perror("connect");}
    char line[128];
    if (recv_line(fd, line, sizeof(line))) puts(line); //You're in
    if (recv_line(fd, line, sizeof(line))) puts(line);   // "You are Player N"
    if (recv_line(fd, line, sizeof(line))) puts(line);   // the instruction
    //Take moves
    while(1){
        char move[64];
        while (1) {
        printf("rock, paper or scissors? ");
        fflush(stdout);
        if (fgets(move, sizeof(move), stdin) == NULL) return 1;  
        move[strcspn(move, "\n")] = '\0';

        if (strcmp(move, "rock") == 0 ||
            strcmp(move, "paper") == 0 ||
            strcmp(move, "scissors") == 0) {
            break;          
        }
        puts("Invalid move, try again.");
    }   
        char out[70];
        snprintf(out, sizeof(out), "%s\n", move);
        send(fd, out, strlen(out), 0);
        if (recv_line(fd, line, sizeof(line))) puts(line); //Game result
        if (recv_line(fd, line, sizeof(line))) puts(line); //Score
        if (recv_line(fd, line, sizeof(line))) puts(line); //Retry ?
            //Take Retries
        char retry[8];
        while (1) {
        printf("Retry?");
        fflush(stdout);
        if (fgets(retry, sizeof(retry), stdin) == NULL) return 1;  
        retry[strcspn(retry, "\n")] = '\0';

        if (strcmp(retry, "y") == 0 || strcmp(retry, "n") == 0) {
            break;          
        }
        puts("Invalid decision, try again.");
    }   
        char decision[8];
        snprintf(decision, sizeof(decision), "%s\n", retry);
        send(fd, decision, strlen(decision), 0);
        if (!recv_line(fd, line, sizeof(line))){break;}
        puts(line);
        if (strcmp(line, "Game over") == 0) break;
}
    close(fd);
    return 1;
}