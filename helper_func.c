#include "mini_shell.h"

char *my_getenv(const char *name, char **env)
{

    if (name == NULL || name[0] == '\0' || env == NULL)
    {
        return NULL;
    }

    size_t env_var_length = strlen(name);
    char *value = NULL;

    for (size_t j = 0; env[j] != NULL; j++)
    {
        if (strncmp(name, env[j], env_var_length) == 0 && env[j][env_var_length] == '=')
        {
            value = env[j] + env_var_length + 1;
            break;
        }
    }

    return value;
}

int file_exist(const char *path, const char *filename)
{
    if (path == NULL || filename == NULL)
    {
        return 0;
    }

    char full_path[MAX_PATH];
    snprintf(full_path, sizeof(full_path), "%s/%s", path, filename);

    struct stat buffer;
    return (stat(full_path, &buffer) == 0 && S_ISREG(buffer.st_mode) && access(full_path, X_OK) == 0);
}

char *get_path(char **env)
{
    for (size_t i = 0; env[i] != NULL; i++)
    {
        if (strncmp(env[i], "PATH=", 5) == 0)
        {
            return strdup(env[i] + 5);
        }
    }
    return NULL;
}

char **split_paths(char *path_val, size_t *num_paths)
{
    if (path_val == NULL)
    {
        return NULL;
    }

    char **result = NULL;
    char *token;
    size_t path_val_len = strlen(path_val);
    char path_val_copy[path_val_len + 1];

    strncpy(path_val_copy, path_val, path_val_len + 1);
    path_val_copy[sizeof(path_val_copy) - 1] = '\0';

    token = strtok(path_val_copy, ":");
    *num_paths = 0;

    while (token)
    {
        result = realloc(result, (*num_paths + 1) * (sizeof(char *)));
        if (result == NULL)
        {
            perror("realloc");
            return NULL;
        }

        result[*num_paths] = strdup(token);
        if (result[*num_paths] == NULL)
        {
            perror("strdup");
            return NULL;
        }

        (*num_paths)++;
        token = strtok(NULL, ":");
    }

    return result;
}

int is_builtin_cmd(const char *name)
{
    return (strcmp(name, "cd") == 0 ||
            strcmp(name, "pwd") == 0 ||
            strcmp(name, "env") == 0 ||
            strcmp(name, "echo") == 0 ||
            strcmp(name, "which") == 0 ||
            strcmp(name, "help") == 0 ||
            strcmp(name, "exit") == 0 ||
            strcmp(name, "quit") == 0);
}
