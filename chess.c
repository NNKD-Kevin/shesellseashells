#include "cfour.h"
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
#include "game.h"


static void send_board(int fd,char board[8][8]){
    send(fd, "\033[2J\033[H\n", strlen("\033[2J\033[H\n"), 0);
    for (int r=0;r<6;r++){
        char line[32];
        snprintf(line,sizeof(line),"%.7s\n",board[r]);
        send(fd,line,strlen(line),0);
    }
}



int chesshost(char** args){
    int fd=socket(AF_INET,SOCK_STREAM,0);
    struct sockaddr_in addr={0};
    addr.sin_family=AF_INET;
    addr.sin_port=htons(8080);
    addr.sin_addr.s_addr=htonl(INADDR_ANY);
    if (bind(fd,(struct sockaddr *)&addr,sizeof(addr))==-1){
        perror("myshell"); return 1;
    }
    puts("THE MAJESTIC CHESS GAME HAS STARTED. WAITING FOR PLAYERS TO JOIN");
    print_room_code();
    if (listen(fd,2)==-1){perror("listen");return 1;}
    char instruction[]="Make a move by typing in chess notation. Capture your opponent's king to win.\n";
    int state=3;
    //Creating players
    int player1_id=accept(fd,NULL,NULL);
    send(player1_id,"You're in. Waiting for player 2.\n",strlen("You're in. Waiting for player 2.\n"),0);
    int player2_id=accept(fd,NULL,NULL);
    send(player2_id,"You're in.\n",strlen("You're in.\n"),0);
    send(player1_id,"You are White Player\n",strlen("You are White Player\n"),0);
    send(player1_id,instruction,strlen(instruction),0);
    send(player2_id,"You are Black Player\n",strlen("You are Black Player\n"),0);
    send(player2_id,instruction,strlen(instruction),0);

    char board[8][8];
    memset(board, '.', sizeof(board));
    while(1){
        //White turn
        
        send_board(player1_id,board);
        send(player1_id,"Your turn to go\n",strlen("Your turn to go\n"),0);
        send(player2_id,"Waiting for other player to go\n",strlen("Waiting for other player to go\n"),0);
        send(player1_id,"TURN\n",strlen("TURN\n"),0);
        char moves_1[64];
        if (!recv_line(player1_id, moves_1, sizeof(moves_1))) {
        puts("Player 1 disconnected");
        return 1;}
        //Validate moves

        
        send_board(player1_id,board);
        //Check win

        
        //Black turn
        send_board(player2_id,board);
        send(player2_id,"Your turn to go\n",strlen("Your turn to go\n"),0);
        send(player1_id,"Waiting for other player to go\n",strlen("Waiting for other player to go\n"),0);
        send(player2_id,"TURN\n",strlen("TURN\n"),0);
        char moves_2[64];
        if (!recv_line(player2_id, moves_2, sizeof(moves_2))) {
        puts("Player 2 disconnected");
        return 1;}
        //validate moves
        
  
        
        send_board(player2_id,board);
        //Check win  

        break;
    }
    send(player1_id, "END\n", strlen("END\n"), 0);
    send(player2_id, "END\n", strlen("END\n"), 0);
    close(fd);
    close(player1_id);
    close(player2_id);
    return 1;
}






int chessplay(char** args){
    if (args[1]==NULL ){
        printf("usage: chessplay <roomcode>\n");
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

    while (recv_line(fd, line, sizeof(line))) {
    if (strcmp(line, "TURN") == 0) {
        char move[16];
        printf("Column (1-7): ");
        fflush(stdout);
        if (fgets(move, sizeof(move), stdin) == NULL) break;
        send(fd, move, strlen(move), 0);
    } else if (strcmp(line, "END") == 0) {
        break;
    } else {
        puts(line);
    }
}
    close(fd);
    return 1;
}
