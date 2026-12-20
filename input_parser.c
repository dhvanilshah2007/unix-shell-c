#include "mini_shell.h"

char **input_parser(char *input)
{
    size_t max_size = MAX_INPUT;
    char **tokens = malloc(max_size * sizeof(char *));
    char *token = NULL;
    size_t token_length = 0;
    size_t idx = 0;

    if (tokens == NULL)
    {
        perror("malloc");
        exit(EXIT_FAILURE);
    }

    size_t i = 0;
    while (input[i] != '\0')
    {
        while (input[i] == ' ' || input[i] == '\t' || input[i] == '\r' || input[i] == '\n' || input[i] == '\a')
        {
            i++;
        }
        token = input + i;
        if (input[i] == '\0')
        {
            break;
        }

        while (input[i] != '\0' && input[i] != ' ' && input[i] != '\t' && input[i] != '\n' && input[i] != '\r' && input[i] != '\a')
        {
            i++;
            token_length++;
        }

        tokens[idx] = malloc((token_length + 1) * sizeof(char));
        if (tokens[idx] == NULL)
        {
            perror("malloc");
            exit(EXIT_FAILURE);
        }

        for (size_t j = 0; j < token_length; j++)
        {
            tokens[idx][j] = token[j];
        }
        tokens[idx][token_length] = '\0';
        idx++;
        if (idx >= max_size)
        {
            max_size += MAX_INPUT;
            tokens = realloc(tokens, max_size * sizeof(char *)); // allocating more memory through realloc
            if (tokens == NULL)
            {
                perror("malloc");
                exit(EXIT_FAILURE);
            }
        }
        token_length = 0;
    }

    tokens[idx] = NULL;
    return tokens;
}

void free_args(char **args)
{
    if (args == NULL)
    {
        return;
    }
    for (size_t i = 0; args[i] != NULL; i++)
    {
        free(args[i]);
    }
    free(args);
}