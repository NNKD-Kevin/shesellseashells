#ifndef GAME_H
#define GAME_H
#include <stddef.h>
int rpshost(char** args);
int rpsplay(char** args);
int recv_line(int fd, char* buf,size_t size);
void print_room_code(void);
#endif