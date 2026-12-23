#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <signal.h>
#include <stdbool.h>
#include <fcntl.h>
#include <sys/wait.h>
#include <sys/stat.h>

#define MAX_INPUT 64
#define MAX_PATH 1024

#define C_RESET "\033[0m"
#define C_SKY "\033[1;38;5;75m"
#define C_MAGENTA "\033[1;95m"
#define C_AMBER "\033[1;38;5;214m"
#define C_MUTED "\033[38;5;244m"

struct io_redirect
{
    int to_append;
    char *input_file;
    char *output_file;
};

enum redir_state
{
    REDIR_NONE = 0,
    REDIR_IN = 1,
    REDIR_OUT_TRUNC = 2,
    REDIR_OUT_APPEND = 3
};

// input parsing
char **input_parser(char *input, struct io_redirect *iof, int *safe_run);
void free_args(char **args);
char *next_token(char *input, size_t *i);
int is_delim(const char* s, char c);

int run_command(char **args, char **env, char **intial_dir, struct io_redirect *iof);

// built-in commands
int command_cd(char **args, char **env, char **initial_dir);
int command_pwd();
int command_echo(char **args, char **env);
int command_which(char **args, char **env);
int command_help(char **args);
int command_env(char **env);

// helper functions
char *my_getenv(const char *name, char **env);
int file_exist(const char *path, const char *filename);
char *get_path(char **env);
char **split_paths(char *path_val, size_t *num_paths);

// external command executor
int executor(char **args, char **env, struct io_redirect *iof);
int child_process(char **args, char **env, struct io_redirect *iof);
int open_io(struct io_redirect *iof);
