#include <stdio.h>
#include <string.h>

int main() {
    while(true){
    char input[64];
    char password[64] = "quit ";

    printf("Your command>");
    fgets(input, sizeof(input), stdin);
    if (strncmp(input,password,4)==0) break;
    else puts("Command not found");
    }}