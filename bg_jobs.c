#include "mini_shell.h"

static struct bg bg_jobs[MAX_JOBS];
static int next_job_id = 1;

int add_bg_job(pid_t *pids, size_t num_pids, const char *cmd_name)
{
    if (pids == NULL || num_pids == 0)
    {
        return -1;
    }

    int slot = -1;
    for (int i = 0; i < MAX_JOBS; i++)
    {
        if (!bg_jobs[i].active)
        {
            slot = i;
            break;
        }
    }

    if (slot == -1)
    {
        fprintf(stderr, "too many background jobs\n");
        return -1;
    }

    pid_t *pid_copy = malloc(num_pids * sizeof(pid_t));
    if (pid_copy == NULL)
    {
        perror("malloc");
        return -1;
    }
    memcpy(pid_copy, pids, num_pids * sizeof(pid_t));

    char *name_copy = strdup(cmd_name != NULL ? cmd_name : "");
    if (name_copy == NULL)
    {
        perror("strdup");
        free(pid_copy);
        return -1;
    }

    bg_jobs[slot].id = next_job_id++;
    bg_jobs[slot].pid = pid_copy;
    bg_jobs[slot].num_pids = num_pids;
    bg_jobs[slot].cmd_name = name_copy;
    bg_jobs[slot].active = 1;

    printf("[%d] %d\n", bg_jobs[slot].id, pids[num_pids - 1]);
    return bg_jobs[slot].id;
}

void reap_bg_jobs(void)
{
    int status;
    pid_t pid;

    while ((pid = waitpid(-1, &status, WNOHANG)) > 0)
    {
        for (int i = 0; i < MAX_JOBS; i++)
        {
            if (!bg_jobs[i].active)
            {
                continue;
            }

            int found = 0;
            size_t remaining = 0;

            for (size_t j = 0; j < bg_jobs[i].num_pids; j++)
            {
                if (bg_jobs[i].pid[j] == pid)
                {
                    bg_jobs[i].pid[j] = 0;
                    found = 1;
                }
                if (bg_jobs[i].pid[j] > 0)
                {
                    remaining++;
                }
            }

            if (found)
            {
                if (remaining == 0)
                {
                    if (WIFSIGNALED(status) && WTERMSIG(status) != SIGPIPE)
                    {
                        printf("[%d]+ Terminated by signal %d\t%s\n", bg_jobs[i].id, WTERMSIG(status), bg_jobs[i].cmd_name);
                    }
                    else
                    {
                        printf("[%d]+ Done\t%s\n", bg_jobs[i].id, bg_jobs[i].cmd_name);
                    }
                    free(bg_jobs[i].pid);
                    free(bg_jobs[i].cmd_name);
                    bg_jobs[i].pid = NULL;
                    bg_jobs[i].cmd_name = NULL;
                    bg_jobs[i].num_pids = 0;
                    bg_jobs[i].active = 0;
                }
                break;
            }
        }
    }

    int any_active = 0;
    for (int i = 0; i < MAX_JOBS; i++)
    {
        if (bg_jobs[i].active)
        {
            any_active = 1;
            break;
        }
    }
    if (!any_active)
    {
        next_job_id = 1;
    }
}