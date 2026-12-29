#include "mini_shell.h"

int run_pipeline_builtin(struct command *cmd, char **env, size_t idx)
{
    char **args = cmd[idx].args;

    if (strcmp(args[0], "exit") == 0 || strcmp(args[0], "quit") == 0)
    {
        return 0;
    }
    if (strcmp(args[0], "cd") == 0)
    {
        char tmp[MAX_PATH];
        char *dir_ptr = tmp;
        return command_cd(args, env, &dir_ptr);
    }
    if (strcmp(args[0], "pwd") == 0)
    {
        return command_pwd();
    }
    if (strcmp(args[0], "env") == 0)
    {
        return command_env(env);
    }
    if (strcmp(args[0], "echo") == 0)
    {
        return command_echo(args, env);
    }
    if (strcmp(args[0], "which") == 0)
    {
        return command_which(args, env);
    }
    if (strcmp(args[0], "help") == 0)
    {
        return command_help(args);
    }
    return 0;
}

int pipeline_executor(struct command *cmd, char **env, size_t num_cmds, int is_bg)
{
    if (cmd == NULL || num_cmds == 0)
    {
        return 0;
    }

    int prev_read_fd = -1;
    int cur[2];
    pid_t pids[num_cmds];

    fflush(stdout);

    for (size_t i = 0; i < num_cmds; i++)
    {
        if (i < num_cmds - 1)
        {
            if (pipe(cur) == -1)
            {
                perror("pipe");
                if (prev_read_fd != -1)
                {
                    close(prev_read_fd);
                }
                for (size_t j = 0; j < i; j++)
                {
                    waitpid(pids[j], NULL, 0);
                }
                return -1;
            }
        }

        pids[i] = fork();
        if (pids[i] == -1)
        {
            perror("fork");
            if (prev_read_fd != -1)
            {
                close(prev_read_fd);
            }
            if (i < num_cmds - 1)
            {
                close(cur[0]);
                close(cur[1]);
            }
            for (size_t j = 0; j < i; j++)
            {
                waitpid(pids[j], NULL, 0);
            }
            return -1;
        }
        else if (pids[i] == 0)
        {
            reset_child_signals();
            if(is_bg == 1)
                setpgid(0,0);

            if (i==0 && is_bg == 1 && cmd[0].in_file == NULL)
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
            
            if (prev_read_fd != -1)
            {
                if (dup2(prev_read_fd, STDIN_FILENO) == -1)
                {
                    perror("dup2");
                    _exit(EXIT_FAILURE);
                }
                close(prev_read_fd);
            }

            if (i < num_cmds - 1)
            {
                close(cur[0]);
                if (dup2(cur[1], STDOUT_FILENO) == -1)
                {
                    perror("dup2");
                    _exit(EXIT_FAILURE);
                }
                close(cur[1]);
            }

            if (cmd[i].args[0] == NULL)
            {
                if (open_io(cmd[i].in_file, cmd[i].out_file, cmd[i].to_append) == -1)
                {
                    _exit(EXIT_FAILURE);
                }

                _exit(EXIT_SUCCESS);
            }

            if (is_builtin_cmd(cmd[i].args[0]))
            {
                if (open_io(cmd[i].in_file, cmd[i].out_file, cmd[i].to_append) == -1)
                {
                    _exit(EXIT_FAILURE);
                }
                int status = run_pipeline_builtin(cmd, env, i);

                fflush(stdout);
                _exit(status);
            }

            child_process(cmd, env, i);
            _exit(EXIT_FAILURE);
        }
        else
        {
            if (is_bg == 1)
            {
                setpgid(pids[i], pids[i]);
            }
            if (prev_read_fd != -1)
            {
                close(prev_read_fd);
            }
            if (i < num_cmds - 1)
            {
                close(cur[1]);
                prev_read_fd = cur[0];
            }
        }
    }

    if (is_bg == 1)
    {
        add_bg_job(pids, num_cmds, cmd[0].args[0]);
        return 0;
    }

    int ret = 0;
    for (size_t i = 0; i < num_cmds; i++)
    {
        int status;
        while (waitpid(pids[i], &status, 0) == -1)
        {
            if (errno == EINTR)
            {
                continue;
            }
            perror("waitpid");
            ret = 1;
            continue;
        }

        if (WIFSIGNALED(status) && WTERMSIG(status) != SIGPIPE)
        {
            printf("Process terminated by signal: %d\n", WTERMSIG(status));
            if (WTERMSIG(status) == SIGSEGV)
            {
                fprintf(stderr, "segmentation fault\n");
            }
        }
    }

    return ret;
}
