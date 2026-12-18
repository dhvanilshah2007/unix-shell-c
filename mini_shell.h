#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#define MAX_INPUT 1024

char **input_parser(char *input);
void free_args(char **args);