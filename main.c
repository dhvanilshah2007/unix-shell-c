#include "mini_shell.h"

int run_command(struct command *cmd, char **env, char **initial_dir, size_t num_cmds)
{
    if (num_cmds > 1)
    {
        return pipeline_executor(cmd, env, num_cmds);
    }

    size_t cmd_idx = 0;
    char** args = cmd[cmd_idx].args;
    char* in_file = cmd[cmd_idx].in_file;
    char* out_file = cmd[cmd_idx].out_file;
    int to_append = cmd[cmd_idx].to_append;

    if (args[0] == NULL)
    {
        int saved_in = -1;
        int saved_out = -1;
        int has_redirect = (in_file != NULL || out_file != NULL);

        if (has_redirect)
        {
            fflush(stdout);
            saved_in = dup(STDIN_FILENO);
            saved_out = dup(STDOUT_FILENO);

            if (saved_in == -1 || saved_out == -1 || open_io(in_file, out_file, to_append) == -1)
            {
                if (saved_in != -1)
                {
                    dup2(saved_in, STDIN_FILENO);
                    close(saved_in);
                }
                if (saved_out != -1)
                {
                    dup2(saved_out, STDOUT_FILENO);
                    close(saved_out);
                }
                return 1;
            }
            fflush(stdout);
            dup2(saved_in, STDIN_FILENO);
            dup2(saved_out, STDOUT_FILENO);
            close(saved_in);
            close(saved_out);
        }
        return 0;
    }

    if (strcmp(args[0], "exit") == 0 || strcmp(args[0], "quit") == 0)
    {
        return -1;
    }

    int is_builtin = (strcmp(args[0], "cd") == 0 ||
                      strcmp(args[0], "pwd") == 0 ||
                      strcmp(args[0], "env") == 0 ||
                      strcmp(args[0], "echo") == 0 ||
                      strcmp(args[0], "which") == 0 ||
                      strcmp(args[0], "help") == 0);

    if (!is_builtin)
    {
        return executor(cmd, env, cmd_idx);
    }

    int saved_in = -1;
    int saved_out = -1;
    int to_redirect = (in_file != NULL || out_file != NULL);

    if (to_redirect)
    {
        fflush(stdout);
        saved_in = dup(STDIN_FILENO);
        saved_out = dup(STDOUT_FILENO);

        if (saved_in == -1 || saved_out == -1 || open_io(in_file, out_file, to_append) == -1)
        {
            if (saved_in != -1)
            {
                dup2(saved_in, STDIN_FILENO);
                close(saved_in);
            }
            if (saved_out != -1)
            {
                dup2(saved_out, STDOUT_FILENO);
                close(saved_out);
            }
            return 1;
        }
    }

    int status = 0;

    if (strcmp(args[0], "cd") == 0)
        status = command_cd(args, env, initial_dir);
    else if (strcmp(args[0], "pwd") == 0)
        status = command_pwd();
    else if (strcmp(args[0], "env") == 0)
        status = command_env(env);
    else if (strcmp(args[0], "echo") == 0)
        status = command_echo(args, env);
    else if (strcmp(args[0], "which") == 0)
        status = command_which(args, env);
    else if (strcmp(args[0], "help") == 0)
        status = command_help(args);

    if (to_redirect)
    {
        fflush(stdout);
        dup2(saved_in, STDIN_FILENO);
        dup2(saved_out, STDOUT_FILENO);
        close(saved_in);
        close(saved_out);
    }

    return status;
}

void run_shell(char **env)
{
    char *input = NULL;
    size_t input_size = 0;
    struct command *cmd = NULL;

    char *tmp = getcwd(NULL, 0);
    if (tmp == NULL)
    {
        perror("getcwd");
        exit(EXIT_FAILURE);
    }

    char *initial_dir = malloc(MAX_PATH * sizeof(char));
    if (initial_dir == NULL)
    {
        perror("malloc");
        free(tmp);
        exit(EXIT_FAILURE);
    }

    strcpy(initial_dir, tmp);

    int safe_run = 1;
    size_t num_cmds = 0;

    while (true)
    {
        safe_run = 1;
        num_cmds = 0;

        printf(C_MAGENTA "[mini_shell]" C_RESET "" C_MUTED "$ " C_RESET);
        if (getline(&input, &input_size, stdin) == -1) //-1 when EOF or ctrl+D
        {
            if (!feof(stdin))
                perror("getline");
            break;
        }

        cmd = input_parser(input, &num_cmds, &safe_run);
        if (safe_run)
        {
            if (run_command(cmd, env, &initial_dir, num_cmds) == -1)
            {
                free_cmds(cmd, num_cmds);
                break;
            }
        }
        else
        {
            printf("Syntax Error!\n");
        }

        free_cmds(cmd, num_cmds);
    }

    printf("\n");

    free(initial_dir);
    free(tmp);
}

int main(int argc, char **argv, char **env)
{
    (void)argc;
    (void)argv;

    printf("Welcome to a mini shell!\n");
    run_shell(env);

    return 0;
}