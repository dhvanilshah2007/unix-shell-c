#include "mini_shell.h"

int run_command(char **args, char **env, char *initial_dir)
{
    if (strcmp(args[0], "cd") == 0)
    {
        // return command_cd(args, initial_dir);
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
        // return command_which(args, env);
    }
    else if (strcmp(args[0], "exit") == 0)
    {
        exit(EXIT_SUCCESS);
    }
    else
    {
        // not a builtin command;
        return 0;
    }
    return 0;
}

void run_shell(char **env)
{
    char *input = NULL;
    size_t input_size = 0;
    char **args;
    char *initial_dir = getcwd(NULL, 0);

    while (true)
    {
        printf("[mini_shell]> ");
        if (getline(&input, &input_size, stdin) == -1) //-1 when EOF or ctrl+D
        {
            perror("getline");
            break;
        }

        args = input_parser(input);
        // for (size_t i = 0; args[i] != NULL; i++)
        // {
        //     printf("%s\n", args[i]);
        // }

        if (!args[0])
            return;
        else
        {
            run_command(args, env, initial_dir);
        }
    }
    free_args(args);
}

int main(int argc, char **argv, char **env)
{
    (void)argc;
    (void)argv;

    printf("Welcome to a mini shell!\n");
    run_shell(env);

    free(env);
    return 0;
}