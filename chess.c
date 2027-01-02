#include "cfour.h"
#include <stdio.h> //fprintf,printf,stderr,getchar,perror
#include <string.h>  //strncmp,strtok
#include <stdlib.h> //malloc,realloc,free,exit,,execvp
#include <unistd.h> //fork(),chdir(),exec(),pid_t, pipe()
#include <sys/wait.h>
#include <sys/socket.h>
#include <ctype.h>
#include <arpa/inet.h>
#include <errno.h>
#include <ifaddrs.h>
#include <net/if.h>
#include "game.h"


static void send_board(int fd,char board[8][8],char* side){
    send(fd, "\033[2J\033[H\n", strlen("\033[2J\033[H\n"), 0);
    send(fd,"BOARD\n",strlen("BOARD\n"),0);
    if (strcmp(side,"WHITE")==0){
        for (int r=0;r<8;r++){
            char line[64];
            snprintf(line,sizeof(line),"%.8s\n",board[r]);
            send(fd,line,strlen(line),0);
        }
    }
    else if (strcmp(side,"BLACK")==0){
        for (int r=0;r<8;r++){
            char line[64];
            snprintf(line,sizeof(line),"%.8s\n",board[7-r]);
            send(fd,line,strlen(line),0);
        }  
    }
    send(fd,"TEXT\n",strlen("TEXT\n"),0);
}

#define RESET  "\033[0m"
#define GREEN  "\033[42;30m"    // green background, black text
#define YELLOW "\033[43;30m"
#define GREY   "\033[100;37m"
#define BLUEW        "\033[48;5;75;37m"    
#define LIGHT_BLUEW  "\033[48;5;153;37m"
#define BLUEB       "\033[48;5;75;30m"    
#define LIGHT_BLUEB  "\033[48;5;153;30m"
#define BLUE "\033[48;5;75;38;5;75m"
#define LIGHT_BLUE  "\033[48;5;153;38;5;153m"
static void print_tile(char letter,int count) {
    if (isupper(letter)){
        if (count%2==0){const char*color=BLUEW;printf("%s %c " RESET, color, letter);}
        else{const char* color=LIGHT_BLUEW;printf("%s %c " RESET, color, letter);}
    }
    else if (islower(letter)){
        if (count%2==0){const char*color=BLUEB;printf("%s %c " RESET, color, toupper(letter));}
        else{const char* color=LIGHT_BLUEB;printf("%s %c " RESET, color,toupper(letter));}
    }
    else{
        if (count%2==0){const char*color=BLUE;printf("%s %c " RESET, color, letter);}
        else{const char* color=LIGHT_BLUE;printf("%s %c " RESET, color, letter);}
    }
}
void print_row(char* line,char* side){
    static int count=0;
    if (strcmp(side,"WHITE")==0){
        for (size_t i = 0; line[i] != '\0' && line[i] != '\n'; i++){print_tile(line[i],count);count++;}
    }
    else if (strcmp(side,"BLACK")==0){
        
        for (size_t i = 0; i<8; i++){print_tile(line[7-i],count);count++;}
    }
    count++;
    printf("\n");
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
    send(player2_id,"ISBLACK\n",strlen("ISBLACK\n"),0);
    send(player1_id,"You are White Player\n",strlen("You are White Player\n"),0);
    send(player1_id,instruction,strlen(instruction),0);
    send(player2_id,"You are Black Player\n",strlen("You are Black Player\n"),0);
    send(player2_id,instruction,strlen(instruction),0);

    char board[8][8]={
        "rnbqkbnr",
        "pppppppp",
        "........",
        "........",
        "........",
        "........",
        "PPPPPPPP",
        "RNBQKBNR"
    };
    while(1){
        //White turn
        send_board(player1_id,board,"WHITE");
        send(player1_id,"Your turn to go\n",strlen("Your turn to go\n"),0);
        send(player2_id,"Waiting for other player to go\n",strlen("Waiting for other player to go\n"),0);
        send(player1_id,"TURN\n",strlen("TURN\n"),0);
        char moves_1[64];
        if (!recv_line(player1_id, moves_1, sizeof(moves_1))) {
        puts("Player 1 disconnected");
        return 1;}
        //Validate moves

        send_board(player1_id,board,"WHITE");
        //Check win

        
        //Black turn
        send_board(player2_id,board,"BLACK");
        send(player2_id,"Your turn to go\n",strlen("Your turn to go\n"),0);
        send(player1_id,"Waiting for other player to go\n",strlen("Waiting for other player to go\n"),0);
        send(player2_id,"TURN\n",strlen("TURN\n"),0);
        char moves_2[64];
        if (!recv_line(player2_id, moves_2, sizeof(moves_2))) {
        puts("Player 2 disconnected");
        return 1;}
        //validate moves
        
        send_board(player2_id,board,"BLACK");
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
    char *mode="TEXT";
    char *side="WHITE";
    while(1){
        while (recv_line(fd, line, sizeof(line))) {
            if (strcmp(line,"ISWHITE")==0){side="WHITE";}
            else if (strcmp(line,"ISBLACK")==0){side="BLACK";}
            if (strcmp(line, "TURN") == 0) {
                char move[16];
                printf("Make your move:");
                fflush(stdout);
                if (fgets(move, sizeof(move), stdin) == NULL) break;
                send(fd, move, strlen(move), 0);
                }  
            else if (strcmp(line, "END") == 0) {break;}
            else {
                if (strcmp(line, "TEXT") == 0){mode="TEXT";}
                else if (strcmp(line, "BOARD") == 0){mode="BOARD";}
                else{
                    if (strcmp(mode, "TEXT") == 0){puts(line);}
                    else if (strcmp(mode,"BOARD")==0){print_row(line,side);}
                }
            }
        }
    }
    close(fd);
    return 1;

}