#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>

#define MAX_INPUT 64

char **input_parser(char *input);
void free_args(char **args);
int run_command(char **args, char **env, char *intial_dir);

// built-in commands
int command_cd(char **args, char *initial_dir);
int command_pwd();
int command_echo(char **args, char **env);
int command_which(char **args, char **env);
int command_help(char **args);
int command_env(char **env);

// helper functions
char *my_getenv(const char *name, char **env);

// external command executor
int executor(char **args, char **env);