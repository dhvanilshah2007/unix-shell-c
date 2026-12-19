#include "mini_shell.h"

int command_pwd()
{
    char *c_dir = NULL;
    c_dir = getcwd(NULL, 0);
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
    if (args[1] == NULL)
    {
        printf("\n");
        return 0;
    }

    int check_newline = strcmp(args[1], "-n");
    size_t idx = 1;
    if (check_newline == 0)
        idx++;

    while (args[idx] != NULL)
    {
        if (args[idx][0] != '$')
        {
            printf("%s ", args[idx]);
        }
        else
        {
            char *env_var = args[idx] + 1;
            size_t env_var_length = strlen(env_var);

            for (size_t j = 0; env[j] != NULL; j++)
            {
                if (strncmp(env_var, env[j], env_var_length) == 0)
                {
                    char *value = env[j] + env_var_length + 1;
                    printf("%s ", value);
                    break;
                }
            }
        }
        idx++;
    }
    if (check_newline)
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

int command_cd(char **args, char *initial_dir)
{
    if (args[1] == NULL)
    {
        printf("cd: expected argument: cd [dir]\n");
    }
    else if (args[2] != NULL)
    {
        printf("cd: too many arguments\n");
    }
    else if (chdir(args[1]) == 0)
    {
        printf("changed directory successfully\n");
    }
    else
    {
        perror("cd");
    }
    return 0;
}

int command_which(char **args, char **env)
{
    return 0;
}