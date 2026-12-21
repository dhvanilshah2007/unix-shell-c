#include "mini_shell.h"

char **input_parser(char *input, struct io_redirect *iof, int *safe_run)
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

    int get_i = 0;
    int get_o = 0;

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
        token_length = 0;

        // io redirection

        if (strcmp(tokens[idx], ">") == 0)
        {
            if (get_i || get_o)
            {
                *safe_run = 0;
                free(tokens[idx]);
                break;
            }
            else
            {
                get_o = 1;
                iof->to_append = 0;
            }
            free(tokens[idx]);
            continue;
        }
        else if (strcmp(tokens[idx], ">>") == 0)
        {
            if (get_i || get_o)
            {
                *safe_run = 0;
                free(tokens[idx]);
                break;
            }
            else
            {
                get_o = 1;
                iof->to_append = 1;
            }
            free(tokens[idx]);
            continue;
        }
        else if (strcmp(tokens[idx], "<") == 0)
        {
            if (get_i || get_o)
            {
                *safe_run = 0;
                free(tokens[idx]);
                break;
            }
            else
            {
                get_i = 1;
            }
            free(tokens[idx]);
            continue;
        }
        else if (get_o)
        {
            free(iof->output_file);
            iof->output_file = strdup(tokens[idx]);
            get_o = 0;
            free(tokens[idx]);
            continue;
        }
        else if (get_i)
        {
            free(iof->input_file);
            iof->input_file = strdup(tokens[idx]);
            get_i = 0;
            free(tokens[idx]);
            continue;
        }

        idx++;

        // realloc if needed
        if (idx >= max_size)
        {
            max_size += MAX_INPUT;
            tokens = realloc(tokens, max_size * sizeof(char *));
            if (tokens == NULL)
            {
                perror("malloc");
                exit(EXIT_FAILURE);
            }
        }
    }

    if (get_i || get_o)
    {
        *safe_run = 0;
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