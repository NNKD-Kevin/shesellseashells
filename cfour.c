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


void send_board(int fd,char board[6][7]){
    send(fd, "\033[2J\033[H\n", strlen("\033[2J\033[H\n"), 0);
    for (int r=0;r<6;r++){
        char line[32];
        snprintf(line,sizeof(line),"%.7s\n",board[r]);
        send(fd,line,strlen(line),0);
    }
}

int count_dir(char board[6][7], int row, int col, int dr, int dc){
    int count=0;
    char piece=board[row][col];
    int r=row+dr,c=col+dc;
    while (r>=0 && r<6 && c>=0 && c<7 && board[r][c]==piece){
        count++;
        r+=dr;
        c+=dc;
    }
    return count;
}

int check_win(char board[6][7],int row, int col){
    int dirs[4][2]={{0,1},{1,0},{1,1},{1,-1}};
    for (int i=0;i<4;i++){
        int dr=dirs[i][0],dc=dirs[i][1];
        if (1+count_dir(board,row,col,dr,dc)+count_dir(board,row,col,-dr,-dc)>=4){
            return 1;
        }
    }
    return 0;
}


int cfourhost(char** args){
    int fd=socket(AF_INET,SOCK_STREAM,0);
    struct sockaddr_in addr={0};
    addr.sin_family=AF_INET;
    addr.sin_port=htons(8080);
    addr.sin_addr.s_addr=htonl(INADDR_ANY);
    if (bind(fd,(struct sockaddr *)&addr,sizeof(addr))==-1){
        perror("myshell"); return 1;
    }
    puts("THE FANTASTIC CONNECT FOUR GAME HAS STARTED. WAITING FOR PLAYERS TO JOIN");
    print_room_code();
    if (listen(fd,2)==-1){perror("listen");return 1;}
    char instruction[]="Choose a column to drop your sign. Getting 4 signs in a straight line wins,\n";
    int state=3;
    //Creating players
    int player1_id=accept(fd,NULL,NULL);
    send(player1_id,"You're in. Waiting for player 2.\n",strlen("You're in. Waiting for player 2.\n"),0);
    int player2_id=accept(fd,NULL,NULL);
    send(player2_id,"You're in.\n",strlen("You're in.\n"),0);
    send(player1_id,"You are Player 1\n",strlen("You are Player X\n"),0);
    send(player1_id,instruction,strlen(instruction),0);
    send(player2_id,"You are Player 2\n",strlen("You are Player O\n"),0);
    send(player2_id,instruction,strlen(instruction),0);

    char board[6][7];
    int filled=0;
    int col;
    memset(board, '.', sizeof(board));
    int height[7]={0};
    while(state==3){
        //X turn
        while(1){
        send_board(player1_id,board);
        send(player1_id,"Your turn to go\n",strlen("Your turn to go\n"),0);
        send(player2_id,"Waiting for other player to go\n",strlen("Waiting for other player to go\n"),0);
        send(player1_id,"TURN\n",strlen("TURN\n"),0);
        char moves_1[64];
        if (!recv_line(player1_id, moves_1, sizeof(moves_1))) {
        puts("Player 1 disconnected");
        return 1;}
        col=atoi(moves_1)-1;
        if (col >= 0 && col < 7 && height[col] < 6){break;}
        else{send(player1_id,"Please enter a number from 1 to 7\n",strlen("Please enter a number from 1 to 7\n"),0);}
}
        int row=5-height[col];
        board[row][col]='X';
        filled++;
        height[col]++;
        send_board(player1_id,board);
        if (check_win(board, row, col)) {
            send_board(player2_id, board);
            send(player1_id, "You win!\n", strlen("You win!\n"), 0);
            send(player2_id, "You lose!\n", strlen("You lose!\n"), 0);
             break;  
}
        
        //O turn
        while(1){
        send_board(player2_id,board);
        send(player2_id,"Your turn to go\n",strlen("Your turn to go\n"),0);
        send(player1_id,"Waiting for other player to go\n",strlen("Waiting for other player to go\n"),0);
        send(player2_id,"TURN\n",strlen("TURN\n"),0);
        char moves_2[64];
        if (!recv_line(player2_id, moves_2, sizeof(moves_2))) {
        puts("Player 2 disconnected");
        return 1;}
        col=atoi(moves_2)-1;
        if (col >= 0 && col < 7 && height[col] < 6){break;}
        else{send(player2_id,"Please enter a number from 1 to 7\n",strlen("Please enter a number from 1 to 7\n"),0);}
}       
        row=5-height[col];
        board[row][col]='O';
        filled++;
        height[col]++;
        send_board(player2_id,board);
        if (check_win(board, row, col)) {
            send_board(player1_id, board);
            send(player2_id, "You win!\n", strlen("You win!\n"), 0);
            send(player1_id, "You lose!\n", strlen("You lose!\n"), 0);
            break;  
}
        if (filled>=42){
            send(player1_id,"Draw!\n",strlen("Draw!\n"),0);
            send(player2_id,"Draw!\n",strlen("Draw!\n"),0);
            break;
        }
    }
    send(player1_id, "END\n", strlen("END\n"), 0);
    send(player2_id, "END\n", strlen("END\n"), 0);
    close(fd);
    close(player1_id);
    close(player2_id);
    return 1;
}






int cfourplay(char** args){
    if (args[1]==NULL ){
        printf("usage: cfourplay <roomcode  >\n");
        return 1;
    }
    
    //Build a socket
    int fd=socket(AF_INET,SOCK_STREAM,0);
    struct sockaddr_in addr = {0};
    addr.sin_family=AF_INET;
    addr.sin_port=htons(8080);
    unsigned long code=strtoul(args[1], NULL, 16);
    addr.sin_addr.s_addr=htonl(code);
    int state=3;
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
