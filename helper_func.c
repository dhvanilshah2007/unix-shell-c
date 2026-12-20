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