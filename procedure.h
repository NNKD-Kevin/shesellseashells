#ifndef PROCEDURE_H
#define PROCEDURE_H

char *read_input(void);
char** parsing(char* line);
char** split_pipes(char* input, int* num_cmnds);
int launch(char** args);

#endif