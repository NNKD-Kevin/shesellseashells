#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#define buffersize 1024
char *read_input(void){
    int buf_size = buffersize;
    char*buffer=malloc(sizeof(char)*buf_size);
    int position=0;
    int reader;

    while(1){
        reader=getchar();
        if (reader==EOF || reader=='\n'){
            buffer[position]='\0';
            return buffer;}
        else{
            buffer[position]=reader;
        } 
        position++;
        if (position>=buf_size){
            buf_size+=buffersize;
            buffer=realloc(buffer,buf_size);
        }
    }

}
int main(){
    char quitcode[0x20]="quit";
    bool running=true;
    while (running){
    printf("> ");
    char *input = read_input();
    if (strncmp(input,quitcode,4)==0){running=false;}
    printf("%s\n",input);
    free(input);}
}