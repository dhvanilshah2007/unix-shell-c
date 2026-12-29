#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <signal.h>
#include <stdbool.h>
#include <fcntl.h>
#include <errno.h>
#include <sys/wait.h>
#include <sys/stat.h>

#define MAX_INPUT 64
#define MAX_PATH 1024
#define MAX_CMDS 4
#define MAX_JOBS 64

#define C_RESET "\033[0m"
#define C_SKY "\033[1;38;5;75m"
#define C_MAGENTA "\033[1;95m"
#define C_AMBER "\033[1;38;5;214m"
#define C_MUTED "\033[38;5;244m"

struct command
{
    char **args;
    char *in_file;
    char *out_file;
    int to_append;
};

struct bg
{
    int id;
    pid_t *pid;
    size_t num_pids;
    char *cmd_name;
    int active;
};

enum redir_state
{
    REDIR_NONE = 0,
    REDIR_IN = 1,
    REDIR_OUT_TRUNC = 2,
    REDIR_OUT_APPEND = 3
};

// input parsing
struct command *input_parser(char *input, size_t *num_cmds, int *safe_run, int *is_bg);
void free_cmds(struct command *cmd, size_t num_cmds);
char *next_token(char *input, size_t *i);
int is_delim(const char *s, char c);

// main command runner in shell loop
int run_command(struct command *cmd, char **env, char **initial_dir, size_t num_cmds, int is_bg);

// pipeline executors
int pipeline_executor(struct command *cmd, char **env, size_t num_cmds, int is_bg);
int run_pipeline_builtin(struct command *cmd, char **env, size_t idx);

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
int is_builtin_cmd(const char *name);

// external command executor (for single command)
int executor(struct command *cmd, char **env, size_t cmd_idx, int is_bg);
int child_process(struct command *cmd, char **env, size_t cmd_idx);
int open_io(char *in_file, char *out_file, int to_append);

// background processes
int add_bg_job(pid_t *pids, size_t num_pids, const char *cmd_name);
void reap_bg_jobs(void);

// signal handling
void setup_shell_signals(void);
void reset_child_signals(void);