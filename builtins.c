#include "mini_shell.h"

int command_pwd()
{
    char *c_dir = getcwd(NULL, 0);
    if (c_dir == NULL)
    {
        perror("pwd");
        return 1;
    }
    printf("%s\n", c_dir);
    free(c_dir);
    return 0;
}

int command_echo(char **args, char **env)
{
    for (size_t i = 1; args[i] != NULL; i++)
    {
        printf("%s ", args[i]);
    }
    printf("\n");
    return 0;
}

int command_env(char **env)
{
    for (size_t i = 0; env[i]; i++)
    {
        printf("%s ", env[i]);
        printf("\n");
    }
    return 0;
}