#include "mini_shell.h"

int run_command(struct command *cmd, char **env, char **initial_dir, size_t num_cmds, int is_bg)
{
    if (num_cmds > 1)
    {
        return pipeline_executor(cmd, env, num_cmds, is_bg);
    }

    size_t cmd_idx = 0;
    char **args = cmd[cmd_idx].args;
    char *in_file = cmd[cmd_idx].in_file;
    char *out_file = cmd[cmd_idx].out_file;
    int to_append = cmd[cmd_idx].to_append;

    if (args[0] == NULL)
    {
        int saved_in = -1;
        int saved_out = -1;
        int has_redirect = (in_file != NULL || out_file != NULL);

        if (has_redirect)
        {
            fflush(stdout);
            saved_in = dup(STDIN_FILENO);
            saved_out = dup(STDOUT_FILENO);

            if (saved_in == -1 || saved_out == -1 || open_io(in_file, out_file, to_append) == -1)
            {
                if (saved_in != -1)
                {
                    dup2(saved_in, STDIN_FILENO);
                    close(saved_in);
                }
                if (saved_out != -1)
                {
                    dup2(saved_out, STDOUT_FILENO);
                    close(saved_out);
                }
                return 1;
            }
            fflush(stdout);
            dup2(saved_in, STDIN_FILENO);
            dup2(saved_out, STDOUT_FILENO);
            close(saved_in);
            close(saved_out);
        }
        return 0;
    }

    if (!is_bg && (strcmp(args[0], "exit") == 0 || strcmp(args[0], "quit") == 0))
    {
        return -1;
    }

    int builtin = is_builtin_cmd(args[0]);

    if (!builtin)
    {
        return executor(cmd, env, cmd_idx, is_bg);
    }

    if (is_bg == 1)
    {
        fflush(stdout);
        pid_t pid = fork();
        if (pid == -1)
        {
            perror("fork");
            return 1;
        }
        else if (pid == 0)
        {
            reset_child_signals();
            setpgid(0, 0);

            if (in_file == NULL)
            {
                int in = open("/dev/null", O_RDONLY);
                if (in == -1)
                {
                    perror("open");
                    _exit(EXIT_FAILURE);
                }
                if (dup2(in, STDIN_FILENO) == -1)
                {
                    perror("dup2");
                    close(in);
                    _exit(EXIT_FAILURE);
                }
                close(in);
            }

            if (open_io(in_file, out_file, to_append) == -1)
            {
                _exit(EXIT_FAILURE);
            }

            int status = run_pipeline_builtin(cmd, env, cmd_idx);
            fflush(stdout);
            _exit(status);
        }
        setpgid(pid, pid);
        add_bg_job(&pid, 1, args[0]);
        return 0;
    }

    int saved_in = -1;
    int saved_out = -1;
    int to_redirect = (in_file != NULL || out_file != NULL);

    if (to_redirect)
    {
        fflush(stdout);
        saved_in = dup(STDIN_FILENO);
        saved_out = dup(STDOUT_FILENO);

        if (saved_in == -1 || saved_out == -1 || open_io(in_file, out_file, to_append) == -1)
        {
            if (saved_in != -1)
            {
                dup2(saved_in, STDIN_FILENO);
                close(saved_in);
            }
            if (saved_out != -1)
            {
                dup2(saved_out, STDOUT_FILENO);
                close(saved_out);
            }
            return 1;
        }
    }

    int status = 0;

    if (strcmp(args[0], "cd") == 0)
        status = command_cd(args, env, initial_dir);
    else if (strcmp(args[0], "pwd") == 0)
        status = command_pwd();
    else if (strcmp(args[0], "env") == 0)
        status = command_env(env);
    else if (strcmp(args[0], "echo") == 0)
        status = command_echo(args, env);
    else if (strcmp(args[0], "which") == 0)
        status = command_which(args, env);
    else if (strcmp(args[0], "help") == 0)
        status = command_help(args);

    if (to_redirect)
    {
        fflush(stdout);
        dup2(saved_in, STDIN_FILENO);
        dup2(saved_out, STDOUT_FILENO);
        close(saved_in);
        close(saved_out);
    }

    return status;
}

void run_shell(char **env)
{
    char *input = NULL;
    size_t input_size = 0;
    struct command *cmd = NULL;

    char *tmp = getcwd(NULL, 0);
    if (tmp == NULL)
    {
        perror("getcwd");
        exit(EXIT_FAILURE);
    }

    char *initial_dir = malloc(MAX_PATH * sizeof(char));
    if (initial_dir == NULL)
    {
        perror("malloc");
        free(tmp);
        exit(EXIT_FAILURE);
    }

    strcpy(initial_dir, tmp);

    int safe_run = 1;
    int is_bg = 0;
    size_t num_cmds = 0;

    while (true)
    {
        reap_bg_jobs();
        safe_run = 1;
        is_bg = 0;
        num_cmds = 0;

        printf(C_MAGENTA "[mini_shell]" C_RESET "" C_MUTED "$ " C_RESET);

        errno = 0;
        if (getline(&input, &input_size, stdin) == -1) //-1 when EOF or ctrl+D
        {
            if (!feof(stdin) && errno == EINTR)
            {
                clearerr(stdin);
                printf("\n");
                continue;
            }
            if (!feof(stdin))
                perror("getline");
            break;
        }

        cmd = input_parser(input, &num_cmds, &safe_run, &is_bg);
        if (safe_run)
        {
            if (run_command(cmd, env, &initial_dir, num_cmds, is_bg) == -1)
            {
                free_cmds(cmd, num_cmds);
                break;
            }
        }
        else
        {
            printf("Syntax Error!\n");
        }

        free_cmds(cmd, num_cmds);
    }

    printf("\n");

    free(initial_dir);
    free(tmp);
}

int main(int argc, char **argv, char **env)
{
    (void)argc;
    (void)argv;

    printf("Welcome to a mini shell!\n");

    setup_shell_signals();
    run_shell(env);

    return 0;
}