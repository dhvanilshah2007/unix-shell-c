#include "mini_shell.h"

int executor(char **args, char **env, struct io_redirect *iof)
{
    pid_t pid;
    int status;

    pid = fork();
    if (pid == -1)
    {
        perror("fork");
        return 1;
    }
    else if (pid == 0)
    {
        child_process(args, env, iof);
        exit(EXIT_FAILURE);
    }
    else
    {
        if (waitpid(pid, &status, 0) == -1)
        {
            perror("waitpid");
            return 1;
        }
        if (WIFSIGNALED(status))
        {
            printf("Process terminated by signal: %d\n", WTERMSIG(status));
            if (WTERMSIG(status) == SIGSEGV)
            {
                fprintf(stderr, "segmentation fault\n");
            }
        }
    }
    return 0;
}

int child_process(char **args, char **env, struct io_redirect *iof)
{
    if (open_io(iof) == -1)
    {
        exit(EXIT_FAILURE);
    }

    if (strchr(args[0], '/') != NULL)
    {
        execve(args[0], args, env);
        perror("command not found");
        exit(EXIT_FAILURE);
    }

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

    for (size_t i = 0; i < num_paths; i++)
    {
        char full_path[MAX_PATH];
        snprintf(full_path, sizeof(full_path), "%s/%s", paths[i], args[0]);

        if (access(full_path, X_OK) == 0)
        {
            execve(full_path, args, env);
        }
    }

    for (size_t i = 0; i < num_paths; i++)
    {
        free(paths[i]);
    }
    free(paths);
    free(path_val);

    char *cwd = NULL;
    cwd = getcwd(NULL, 0);

    if (cwd == NULL)
    {
        perror("getcwd");
        return 1;
    }

    char full_cwd_path[MAX_PATH];
    snprintf(full_cwd_path, sizeof(full_cwd_path), "%s/%s", cwd, args[0]);

    free(cwd);
    execve(full_cwd_path, args, env);

    perror("command not found");
    exit(EXIT_FAILURE);

    return 0;
}

int open_io(struct io_redirect *iof)
{
    if (iof == NULL)
    {
        return 0;
    }

    if (iof->input_file != NULL)
    {
        int in = open(iof->input_file, O_RDONLY, 0644);
        if (in == -1)
        {
            perror("open");
            return -1;
        }

        if (dup2(in, STDIN_FILENO) == -1)
        {
            perror("dup2");
            return -1;
        }
        close(in);
    }

    if (iof->output_file != NULL)
    {
        int out;
        if (!iof->to_append)
            out = open(iof->output_file, O_WRONLY | O_CREAT | O_TRUNC, 0644); // standard linux permissions
        else
            out = open(iof->output_file, O_WRONLY | O_CREAT | O_APPEND, 0644);

        if (out == -1)
        {
            perror("open");
            return -1;
        }

        if (dup2(out, STDOUT_FILENO) == -1)
        {
            perror("dup2");
            return -1;
        }
        close(out);
    }
    return 0;
}