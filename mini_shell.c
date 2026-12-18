#include "mini_shell.h"

void run_shell(char **env)
{
    char *input = NULL;
    size_t input_size = 0;
    char **args;

    while (true)
    {
        printf("[mini_shell]> ");
        if (getline(&input, &input_size, stdin) == -1) //-1 when EOF or ctrl+D
        {
            perror("getline");
            break;
        }

        args = input_parser(input);
        for (size_t i = 0; args[i] != NULL; i++)
        {
            printf("%s\n", args[i]);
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

    return 0;
}