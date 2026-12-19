#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
char *gets(char *s);

//This file is vulnerable to heap overflow
void win() {
    puts("You have won! Here is your shell:");
}
void setup() {
    setvbuf(stdout, NULL, _IONBF, 0);
    setvbuf(stdin, NULL, _IONBF, 0);
    setvbuf(stderr, NULL, _IONBF, 0);
}
int main() {
    setup();
    char *input=malloc(30);
    // char password[0x30] = "quit ";
    printf("> ");
    gets(input);
    free(input);
    // if (strncmp(input,password,4)==0) break;
    // else puts("Command not found");
    }