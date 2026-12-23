#include "mini_shell.h"

char **input_parser(char *input, struct io_redirect *iof, int *safe_run)
{
    size_t max_size = MAX_INPUT;
    char **tokens = malloc(max_size * sizeof(char *));

    size_t idx = 0;

    if (tokens == NULL)
    {
        perror("malloc");
        exit(EXIT_FAILURE);
    }

    enum redir_state pending = REDIR_NONE;

    size_t i = 0;
    while (input[i] != '\0')
    {
        char *token = next_token(input, &i);

        if (token == NULL)
        {
            break;
        }

        // io redirection
        if (strcmp(token, "<") == 0 || strcmp(token, ">") == 0 || strcmp(token, ">>") == 0)
        {
            if (pending != REDIR_NONE)
            {
                *safe_run = 0;
                free(token);
                break;
            }
            if (strcmp(token, "<") == 0)
            {
                pending = REDIR_IN;
            }
            else if (strcmp(token, ">") == 0)
            {
                pending = REDIR_OUT_TRUNC;
                iof->to_append = 0;
            }
            else
            {
                pending = REDIR_OUT_APPEND;
                iof->to_append = 1;
            }
        }
        else if (pending != REDIR_NONE)
        {
            if (pending == REDIR_IN)
            {
                free(iof->input_file);
                iof->input_file = token;
                token = NULL;
            }
            else
            {
                free(iof->output_file);
                iof->output_file = token;
                token = NULL;
            }
            pending = REDIR_NONE;
        }
        else
        {
            tokens[idx] = token;
            token = NULL;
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

        free(token);
    }

    if (pending != REDIR_NONE)
    {
        *safe_run = 0;
    }

    tokens[idx] = NULL;
    return tokens;
}

int is_delim(const char *s, char c)
{
    return strchr(s, c) != NULL;
}

char *next_token(char *input, size_t *i)
{
    while (input[*i] != '\0' && is_delim(" \t\r\n\a", input[*i]))
    {
        (*i)++;
    }

    if (input[*i] == '\0')
    {
        return NULL;
    }
    size_t token_length = 0;
    char *tmp = input + (*i);

    if (input[*i] == '<')
    {
        token_length = 1;
        (*i)++;
    }
    else if (input[*i] == '>')
    {
        (*i)++;
        if (input[(*i)] == '>')
        {
            token_length = 2;
            (*i)++;
        }
        else
            token_length = 1;
    }
    else
    {
        while (input[*i] != '\0' && !is_delim(" \t\r\n\a<>", input[*i]))
        {
            (*i)++;
            token_length++;
        }
    }

    char *token = malloc((token_length + 1) * sizeof(char));
    if (token == NULL)
    {
        perror("malloc");
        exit(EXIT_FAILURE);
    }

    for (size_t j = 0; j < token_length; j++)
    {
        token[j] = *(tmp + j);
    }

    token[token_length] = '\0';
    return token;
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