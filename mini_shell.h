#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>

#define MAX_INPUT 1024

char **input_parser(char *input);
void free_args(char **args);
int run_command(char **args, char **env, char *intial_dir);

// built-in commands
int command_cd(char **args, char *initial_dir);
int command_pwd();
int command_echo(char **args, char **env);
int command_which(char **args, char **env);
int command_env(char **env);