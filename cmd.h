#ifndef CMD_H
#define CMD_H
extern char* builtin_str[];
extern int (*builtin_func[])(char**);
int num_builtins();
int cd(char**args);
int help(char**args);
int quit(char**args);

#endif