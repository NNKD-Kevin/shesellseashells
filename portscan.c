#include "portscan.h"
#include <stdio.h> //fprintf,printf,stderr,getchar,perror
#include <string.h>  //strncmp,strtok
#include <stdlib.h> //malloc,realloc,free,exit,,execvp
#include <unistd.h> //fork(),chdir(),exec(),pid_t, pipe()
#include <sys/wait.h>
#include <sys/socket.h>
#include <arpa/inet.h>

int portscan(char** args){
    for (int i = 0; args[i] != NULL; i++) {
    printf("args[%d] = '%s'\n", i, args[i]);
}
    if (args[1]==NULL || args[2] ==NULL){
        printf("usage: portscan <ip address> <max port>\n");
        return 1;
    }
    int scan_range=atoi(args[2]);
    if (scan_range<=0){return 1;}
    if (scan_range>65535){scan_range=65535;}
    for (int i=1;i<=scan_range;i++){
        // 1. get a socket
        int fd = socket(AF_INET, SOCK_STREAM, 0);

        // 2. write down calling address
        struct sockaddr_in addr = {0};
        addr.sin_family = AF_INET;
        addr.sin_port = htons(i);                // which port
        inet_pton(AF_INET, args[1], &addr.sin_addr); // which IP

        // 3. call
        int result = connect(fd, (struct sockaddr *)&addr, sizeof(addr));
        if (result==0){printf("Port %d is open\n",i);}
        // 4. hang up
        close(fd);
    }
    puts("Scanning completed");
    return 1;
}