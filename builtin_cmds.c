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
            printf("%s", args[idx]);
        }
        else
        {
            char *env_var = args[idx] + 1;
            char *value = my_getenv(env_var, env); // gets the value of the enviroment variable

            if (value != NULL)
            {
                printf("%s", value);
            }
        }
        if (args[idx + 1] != NULL)
            printf(" ");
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

int command_cd(char **args, char **env, char **initial_dir)
{
    char *tmp = getcwd(NULL, 0);
    if (tmp == NULL)
    {
        perror("getcwd");
        return 1;
    }

    if (args[1] == NULL || (strcmp(args[1], "~") == 0 && args[2] == NULL))
    {
        char *home_path = my_getenv("HOME", env);
        if (home_path == NULL)
        {
            perror("getenv");
            free(tmp);
            return 1;
        }

        if (chdir(home_path) == 0)
        {
            strcpy(*initial_dir, tmp);
            printf("changed directory successfully\n");
        }
        else
        {
            perror("cd");
            free(tmp);
            return 1;
        }
    }
    else if (strcmp(args[1], "-") == 0 && args[2] == NULL)
    {
        if (chdir((*initial_dir)) == 0)
        {
            strcpy(*initial_dir, tmp);
            // printf("%s\n", *initial_dir);
            printf("changed directory successfully\n");
        }
        else
        {
            // printf("%s\n", *initial_dir);
            perror("cd");
            free(tmp);
            return 1;
        }
    }
    else if (args[2] != NULL)
    {
        printf("cd: too many arguments\n");
    }
    else if (chdir(args[1]) == 0)
    {
        strcpy(*initial_dir, tmp);
        printf("changed directory successfully\n");
    }
    else
    {
        perror("cd");
        free(tmp);
        return 1;
    }

    free(tmp);
    return 0;
}

int command_which(char **args, char **env)
{
    (void)args;
    (void)env;

    if (args[1] == NULL)
        return 0;

    char *path_val = get_path(env);
    if (path_val == NULL)
    {
        perror("get_path");
        return 1;
    }

    size_t num_paths = 0;

    char **paths = split_paths(path_val, &num_paths);

    if (paths == NULL)
    {
        free(path_val);
        perror("split_paths");
        return 1;
    }

    size_t i = 1;
    while (args[i] != NULL)
    {
        for (size_t j = 0; j < num_paths; j++)
        {
            if (file_exist(paths[j], args[i]))
            {
                printf("%s/%s\n", paths[j], args[i]);
                // break;
            }
        }
        i++;
    }

    free(path_val);
    for (size_t j = 0; j < num_paths; j++)
    {
        free(paths[j]);
    }
    free(paths);

    return 0;
}

int command_help(char **args)
{
    (void)args;

    printf("Welcome to dhvanil's shell!\n");
    printf("Type program names and arguments, and hit enter.\n");
    printf("The following commands are built in:\n");
    printf(" cd\n which\n pwd\n echo\n help\n env\n");
    printf("Use the man command for information on all programs: man [program]\n");
    return 0;
}