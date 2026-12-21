#include "mini_shell.h"

int run_command(char **args, char **env, char **initial_dir, struct io_redirect *iof)
{
    if (args[0] == NULL)
    {
        return 0;
    }
    if (strcmp(args[0], "cd") == 0)
    {
        return command_cd(args, env, initial_dir);
    }
    else if (strcmp(args[0], "pwd") == 0)
    {
        return command_pwd();
    }
    else if (strcmp(args[0], "env") == 0)
    {
        return command_env(env);
    }
    else if (strcmp(args[0], "echo") == 0)
    {
        return command_echo(args, env);
    }
    else if (strcmp(args[0], "which") == 0)
    {
        return command_which(args, env);
    }
    else if (strcmp(args[0], "help") == 0)
    {
        return command_help(args);
    }
    else if (strcmp(args[0], "exit") == 0 || strcmp(args[0], "quit") == 0)
    {
        free_args(args);
        free(*initial_dir);
        exit(EXIT_SUCCESS);
    }
    else
    {
        return executor(args, env, iof);
    }
    return 0;
}

void run_shell(char **env)
{
    char *input = NULL;
    size_t input_size = 0;
    char **args = NULL;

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

    struct io_redirect *iof = calloc(1, sizeof(struct io_redirect));
    if (iof == NULL)
    {
        perror("calloc");
        exit(EXIT_FAILURE);
    }
    int safe_run = 1;

    while (true)
    {
        safe_run = 1;

        printf(C_AMBER "[mini_shell]" C_RESET "" C_MUTED "$ " C_RESET);
        if (getline(&input, &input_size, stdin) == -1) //-1 when EOF or ctrl+D
        {
            if (!feof(stdin))
                perror("getline");
            break;
        }

        args = input_parser(input, iof, &safe_run);
        if (safe_run)
            run_command(args, env, &initial_dir, iof);
        else
        {
            printf("Syntax Error!\n");
        }

        free(iof->input_file);
        free(iof->output_file);
        memset(iof, 0, sizeof(*iof));

        free_args(args);
    }

    printf("\n");

    free(iof);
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