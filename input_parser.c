#include "mini_shell.h"

struct command *input_parser(char *input, size_t *num_cmds, int *safe_run, int *is_bg)
{
    *is_bg = 0;
    size_t cap = MAX_CMDS;
    struct command *cmd = calloc(cap, sizeof(struct command));
    if (cmd == NULL)
    {
        perror("calloc");
        exit(EXIT_FAILURE);
    }

    size_t cmd_idx = 0;
    size_t max_size = MAX_INPUT;

    cmd[cmd_idx].args = malloc(max_size * sizeof(char *));
    if (cmd[cmd_idx].args == NULL)
    {
        perror("malloc");
        exit(EXIT_FAILURE);
    }

    size_t idx = 0;
    enum redir_state pending = REDIR_NONE;

    size_t i = 0;
    while (input[i] != '\0')
    {
        char *token = next_token(input, &i);

        if (token == NULL)
        {
            break;
        }

        if (*is_bg)
        {
            *safe_run = 0;
            free(token);
            break;
        }

        if (strcmp(token, "|") == 0)
        {
            if (pending != REDIR_NONE || (idx == 0 && cmd[cmd_idx].in_file == NULL && cmd[cmd_idx].out_file == NULL))
            {
                *safe_run = 0;
                free(token);
                break;
            }

            cmd[cmd_idx].args[idx] = NULL;
            cmd_idx++;
            pending = REDIR_NONE;

            if (cmd_idx >= cap)
            {
                size_t old_cap = cap;
                cap += MAX_CMDS;

                struct command *tmp = realloc(cmd, cap * sizeof(struct command));
                if (tmp == NULL)
                {
                    perror("realloc");
                    exit(EXIT_FAILURE);
                }

                cmd = tmp;

                // realloc does not NULL/0 the new memory, so using memset
                memset(&cmd[old_cap], 0, (cap - old_cap) * sizeof(struct command));
            }

            idx = 0;
            max_size = MAX_INPUT;

            cmd[cmd_idx].args = malloc(max_size * sizeof(char *));
            if (cmd[cmd_idx].args == NULL)
            {
                perror("malloc");
                exit(EXIT_FAILURE);
            }
        }
        else if (strcmp(token, "&") == 0)
        {
            if (pending != REDIR_NONE || (idx == 0 && cmd[cmd_idx].in_file == NULL && cmd[cmd_idx].out_file == NULL))
            {
                *safe_run = 0;
                free(token);
                break;
            }
            *is_bg = 1;
        }
        // io redirection
        else if (strcmp(token, "<") == 0 || strcmp(token, ">") == 0 || strcmp(token, ">>") == 0)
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
                cmd[cmd_idx].to_append = 0;
            }
            else
            {
                pending = REDIR_OUT_APPEND;
                cmd[cmd_idx].to_append = 1;
            }
        }
        else if (pending != REDIR_NONE)
        {
            if (pending == REDIR_IN)
            {
                free(cmd[cmd_idx].in_file);
                cmd[cmd_idx].in_file = token;
                token = NULL;
            }
            else
            {
                free(cmd[cmd_idx].out_file);
                cmd[cmd_idx].out_file = token;
                token = NULL;
            }
            pending = REDIR_NONE;
        }
        else
        {
            cmd[cmd_idx].args[idx] = token;
            token = NULL;
            idx++;

            // realloc if needed
            if (idx >= max_size)
            {
                max_size += MAX_INPUT;
                cmd[cmd_idx].args = realloc(cmd[cmd_idx].args, max_size * sizeof(char *));
                if (cmd[cmd_idx].args == NULL)
                {
                    perror("malloc");
                    exit(EXIT_FAILURE);
                }
            }
        }

        free(token);
    }

    if (pending != REDIR_NONE || (cmd_idx > 0 && idx == 0 && cmd[cmd_idx].in_file == NULL && cmd[cmd_idx].out_file == NULL))
    {
        *safe_run = 0;
    }

    cmd[cmd_idx].args[idx] = NULL;
    *num_cmds = cmd_idx + 1;

    return cmd;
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

    if (input[*i] == '|')
    {
        token_length = 1;
        (*i)++;
    }
    else if (input[*i] == '&')
    {
        token_length = 1;
        (*i)++;
    }
    else if (input[*i] == '<')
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
        while (input[*i] != '\0' && !is_delim(" |\t\r\n\a><&", input[*i]))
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

void free_cmds(struct command *cmd, size_t num_cmds)
{
    if (cmd == NULL)
    {
        return;
    }
    for (size_t i = 0; i < num_cmds; i++)
    {
        for (size_t j = 0; cmd[i].args[j] != NULL; j++)
        {
            free(cmd[i].args[j]);
        }
        free(cmd[i].args);
        free(cmd[i].in_file);
        free(cmd[i].out_file);
    }
    free(cmd);
}