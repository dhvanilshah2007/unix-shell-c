#include "mini_shell.h"

int executor(struct command *cmd, char **env, size_t cmd_idx, int is_bg)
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
        reset_child_signals();
        if (is_bg == 1)
            setpgid(0, 0);

        if (is_bg == 1 && cmd[cmd_idx].in_file == NULL)
        {
            int in = open("/dev/null", O_RDONLY);
            if (in == -1)
            {
                perror("open");
                exit(EXIT_FAILURE);
            }

            if (dup2(in, STDIN_FILENO) == -1)
            {
                perror("dup2");
                close(in);
                exit(EXIT_FAILURE);
            }
            close(in);
        }
        child_process(cmd, env, cmd_idx);
        exit(EXIT_FAILURE);
    }
    else
    {
        if (is_bg == 1)
        {
            setpgid(pid, pid);
            add_bg_job(&pid, 1, cmd[cmd_idx].args[0]);
            return 0;
        }
        while (waitpid(pid, &status, 0) == -1)
        {
            if (errno == EINTR)
            {
                continue;
            }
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

int child_process(struct command *cmd, char **env, size_t cmd_idx)
{
    if (open_io(cmd[cmd_idx].in_file, cmd[cmd_idx].out_file, cmd[cmd_idx].to_append) == -1)
    {
        exit(EXIT_FAILURE);
    }

    if (strchr(cmd[cmd_idx].args[0], '/') != NULL)
    {
        execve(cmd[cmd_idx].args[0], cmd[cmd_idx].args, env);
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
        snprintf(full_path, sizeof(full_path), "%s/%s", paths[i], cmd[cmd_idx].args[0]);

        if (access(full_path, X_OK) == 0)
        {
            execve(full_path, cmd[cmd_idx].args, env);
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
    snprintf(full_cwd_path, sizeof(full_cwd_path), "%s/%s", cwd, cmd[cmd_idx].args[0]);

    free(cwd);
    execve(full_cwd_path, cmd[cmd_idx].args, env);

    perror("command not found");
    exit(EXIT_FAILURE);

    return 0;
}

int open_io(char *in_file, char *out_file, int to_append)
{
    if (in_file != NULL)
    {
        int in = open(in_file, O_RDONLY, 0644);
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

    if (out_file != NULL)
    {
        int out;
        if (!to_append)
            out = open(out_file, O_WRONLY | O_CREAT | O_TRUNC, 0644); // standard linux permissions
        else
            out = open(out_file, O_WRONLY | O_CREAT | O_APPEND, 0644);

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