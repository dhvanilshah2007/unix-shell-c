#include "mini_shell.h"

int run_command(char **args, char **env, char **initial_dir)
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
        return executor(args, env);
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

    while (true)
    {
        printf("[mini_shell]> ");
        if (getline(&input, &input_size, stdin) == -1) //-1 when EOF or ctrl+D
        {
            if (!feof(stdin))
                perror("getline");
            break;
        }

        args = input_parser(input);
        run_command(args, env, &initial_dir);

        free_args(args);
    }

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