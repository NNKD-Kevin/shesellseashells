#include "portscan.h"
#include <stdio.h> //fprintf,printf,stderr,getchar,perror
#include <string.h>  //strncmp,strtok
#include <stdlib.h> //malloc,realloc,free,exit,,execvp
#include <unistd.h> //fork(),chdir(),exec(),pid_t, pipe()
#include <sys/wait.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <errno.h>
int portscan(char** args){
    if (args[1]==NULL || args[2] ==NULL){
        printf("usage: portscan <ip address> <max port>\n");
        return 1;
    }
    int scan_range=atoi(args[2]);
    if (scan_range<=0){return 1;}
    if (scan_range>65535){scan_range=65535;}
    for (int i=1;i<=scan_range;i++){
        //Build socket
        int fd = socket(AF_INET, SOCK_STREAM, 0);
        //Build socket input
        struct sockaddr_in addr = {0};
        addr.sin_family = AF_INET;
        addr.sin_port = htons(i);               
        inet_pton(AF_INET, args[1], &addr.sin_addr); 
        //Connecting
        int result = connect(fd, (struct sockaddr *)&addr, sizeof(addr));
        if (result==0){printf("Port %d is open\n",i);}
        
        close(fd);
    }
    puts("Scanning completed");
    return 1;
}

int devicescan(char**args){
    int device_count=0;
    for (int host=1;host<255;host++){
        if (args[1] == NULL) {
    printf("usage: devicescan <network, e.g. 192.168.1>\n");
    return 1;
}
        //Build ID
        char ip[32];
        snprintf(ip,sizeof(ip),"%s.%d",args[1],host);
        printf("\rChecking %s   ", ip);
        fflush(stdout);
        //Build socket and set time
        int fd=socket(AF_INET,SOCK_STREAM,0);
        struct timeval tv = {0};
        tv.tv_usec = 200000;   
        setsockopt(fd, SOL_SOCKET, SO_SNDTIMEO, &tv, sizeof(tv));

        //Build socket input
        struct sockaddr_in addr = {0};
        addr.sin_family=AF_INET;
        addr.sin_port=htons(80);
        inet_pton(AF_INET, ip, &addr.sin_addr);

        //Connecting
        int result = connect(fd, (struct sockaddr *)&addr, sizeof(addr));
        if (result==0 || errno==ECONNREFUSED){printf("Device with IP %s is using the wifi\n",ip);device_count++;}
        close(fd);
    }
    printf("\nChecking completed. %d devices found on this network.\n",device_count);
    return 1;
}