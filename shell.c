#include <stdio.h>
#include <string.h>
int main(){
    char quitcode[0x20]="quit";
    while (true){
        char input[0x20];
        printf("> ");
        fgets(input,sizeof(input),stdin);
        if (strncmp(input,quitcode,4)==0){break;}
        else {puts("command not found");}
    }

}