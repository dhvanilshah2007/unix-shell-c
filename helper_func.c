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
    return (stat(full_path, &buffer) == 0 && S_ISREG(buffer.st_mode));
}