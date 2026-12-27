#include "game.h"
#include <stdio.h> //fprintf,printf,stderr,getchar,perror
#include <string.h>  //strncmp,strtok
#include <stdlib.h> //malloc,realloc,free,exit,,execvp
#include <unistd.h> //fork(),chdir(),exec(),pid_t, pipe()
#include <sys/wait.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <errno.h>











int rpsserver(char** args){
    int fd=socket(AF_INET,SOCK_STREAM,0);
    struct sockaddr_in addr={0};
    addr.sin_family=AF_INET;
    addr.sin_port=htons(8080);
    addr.sin_addr.s_addr=htonl(INADDR_ANY);
    if (bind(fd,(struct sockaddr *)&addr,sizeof(addr))==-1){
        perror("myshell"); return 1;
    }
    puts("THE AMAZING ROCK PAPER SCISSORS GAME HAS STARTED. WAITING FOR PLAYERS TO JOIN");
    if (listen(fd,2)==-1){perror("listen");return 1;}
    char instruction[]="Make a move. Type either rock, paper or scissors and hit Enter\n";
    int score_1=0;
    int score_2=0;
    //Creating players
    int player1_id=accept(fd,NULL,NULL);
    send(player1_id,"You're in. Waiting for player 2.\n",strlen("You're in. Waiting for player 2.\n"),0);
    int player2_id=accept(fd,NULL,NULL);
    send(player1_id,"You are Player 1\n",strlen("You are Player 1\n"),0);
    send(player1_id,instruction,sizeof(instruction),0);
    send(player2_id,"You are Player 2\n",strlen("You are Player 2\n"),0);
    send(player2_id,instruction,sizeof(instruction),0);
    
    //Playing moves
    char moves_1[64];
    ssize_t n1=recv(player1_id,moves_1,sizeof(moves_1)-1,0);
    if (n1==-1){perror("recv");return 1;}
    if (n1==0){puts("Player 1 disconnected");}
    printf("Player 1 plays %s\n",moves_1);

    char moves_2[64];
    ssize_t n2=recv(player2_id,moves_2,sizeof(moves_2)-1,0);
    if (n2==-1){perror("recv");return 1;}
    if (n2==0){puts("Player 2 disconnected");}
    printf("Player 2 plays %s\n",moves_2);

    close(fd);
    close(player1_id);
    close(player2_id);
    return 1;
}

int rpsplay(char** args){
    if (args[1]==NULL ){
        printf("usage: rpsplay <ip address> <max port>\n");
        return 1;
    }
    
    //Build a socket
    int fd=socket(AF_INET,SOCK_STREAM,0);
    struct sockaddr_in addr = {0};
    addr.sin_family=AF_INET;
    addr.sin_port=htons(8080);
    inet_pton(AF_INET, args[1], &addr.sin_addr);
    //Connect to server
    if (connect(fd,(struct sockaddr *)&addr,sizeof(addr))){perror("connect");}
    char line[128];
    if (recv_line(fd, line, sizeof(line))) puts(line);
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
    send(fd,move,sizeof(move),0);
    close(fd);
    return 1;
}