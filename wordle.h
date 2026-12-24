#ifndef WORDLE_H
#define WORDLE_H
int load_words(char words[][6], int max);
void print_tile(char letter, int state);
int wordle(char** args);

#endif