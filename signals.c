#include "mini_shell.h"

volatile sig_atomic_t g_sigint_received = 0;

static void sigint_handler(int sig)
{
    (void)sig;
    g_sigint_received = 1;
}

void setup_shell_signals(void)
{
    struct sigaction sa_int;
    sa_int.sa_handler = sigint_handler;

    sigemptyset(&sa_int.sa_mask);
    sa_int.sa_flags = 0;
    if (sigaction(SIGINT, &sa_int, NULL) == -1)
    {
        perror("sigaction");
    }

    struct sigaction sa_ign;
    sa_ign.sa_handler = SIG_IGN;

    sigemptyset(&sa_ign.sa_mask);
    sa_ign.sa_flags = 0;

    if (sigaction(SIGQUIT, &sa_ign, NULL) == -1)
    {
        perror("sigaction");
    }
    if (sigaction(SIGTSTP, &sa_ign, NULL) == -1)
    {
        perror("sigaction");
    }
}

void reset_child_signals(void)
{
    struct sigaction sa_dfl;
    sa_dfl.sa_handler = SIG_DFL;

    sigemptyset(&sa_dfl.sa_mask);
    sa_dfl.sa_flags = 0;

    if (sigaction(SIGINT, &sa_dfl, NULL) == -1)
    {
        perror("sigaction");
    }
    if (sigaction(SIGQUIT, &sa_dfl, NULL) == -1)
    {
        perror("sigaction");
    }
    if (sigaction(SIGTSTP, &sa_dfl, NULL) == -1)
    {
        perror("sigaction");
    }
}
