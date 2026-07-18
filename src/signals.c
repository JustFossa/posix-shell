#define _POSIX_C_SOURCE 200809L

#include "signals.h"
#include <signal.h>
#include <unistd.h>
#include <stdio.h>

void sigint_handler(int signal_number)
{
    if (signal_number == SIGINT)
    {
        write(STDOUT_FILENO, "\n[SIGINT caught]\nshell> ", 24);
    }
    else if (signal_number == SIGTSTP)
    {
        write(STDOUT_FILENO, "\n[SIGSTP ignored]\nshell> ", 25);
    }
}

void setup_signals()
{
    struct sigaction sa;
    sa.sa_handler = sigint_handler;

    sigemptyset(&sa.sa_mask);

    sa.sa_flags = SA_RESTART;

    int s = sigaction(SIGINT, &sa, NULL);
    if (s < 0)
    {
        perror("sigaction");
        return;
    }
}