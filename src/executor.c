#include "executor.h"
#include <stddef.h>
#include <unistd.h>
#include <stdio.h>
#include <errno.h>
#include <stdlib.h>
#include <sys/wait.h>
#include <string.h>

int execute(char **argv)
{
    if (argv == NULL || argv[0] == NULL)
    {
        return 0;
    }

    // Built-ins
    if (strcmp(argv[0], "exit") == 0)
    {
        exit(0);
    }
    if (strcmp(argv[0], "cd") == 0)
    {
        char *dir = getenv("HOME");
        if (argv[1] != NULL)
        {
            dir = argv[1];
        }
        int suc = chdir(dir);
        if (suc < 0)
        {
            perror("cd");
            return 1;
        }
        return 0;
    }

    pid_t pid = fork();

    if (pid < 0)
    {
        perror("pid");
        return 0;
    }

    if (pid == 0)
    {

        int ex = execvp(argv[0], argv);
        if (ex < 0)
        {
            perror(argv[0]);
            exit(EXIT_FAILURE);
        }
    }

    if (pid > 0)
    {
        int status = 0;
        waitpid(pid, &status, 0);
    }
    return 0;
}

int execute_pipeline(char ***pipeline)
{
    if (pipeline == NULL)
    {
        return 0;
    }
    short int n = 0;
    while (pipeline[n] != NULL)
    {
        n++;
    }
    if (n == 0)
    {
        return 0;
    }
    else if (n == 1)
    {
        return execute(pipeline[0]);
    }

    int prev_pipe_read = -1;
    int curr_pipe[2];
    pid_t *pids = malloc(n * sizeof(pid_t));
    for (int i = 0; i < n; i++)
    {
        if (i < n - 1)
        {
            int s = pipe(curr_pipe);
            if (s < 0)
            {
                perror("pipe");
                free(pids);
                exit(EXIT_FAILURE);
            }
        }
        pids[i] = fork();
        if (pids[i] < 0)
        {
            perror("pid");
            free(pids);
            exit(EXIT_FAILURE);
        }
        else if (pids[i] == 0)
        {
            if (i > 0)
            {
                dup2(prev_pipe_read, STDIN_FILENO);
                close(prev_pipe_read);
            }
            if (i < n - 1)
            {
                dup2(curr_pipe[1], STDOUT_FILENO);
                close(curr_pipe[1]);
                close(curr_pipe[0]);
            }
            int e = execvp(pipeline[i][0], pipeline[i]);
            if (e < 0)
            {
                perror(pipeline[i][0]);
                free(pids);
                exit(EXIT_FAILURE);
            }
        }
        else
        {
            if (i > 0)
            {
                close(prev_pipe_read);
            }
            if (i < n - 1)
            {
                close(curr_pipe[1]);
                prev_pipe_read = curr_pipe[0];
            }
        }
    }

    int status = 0;

    for (int j = 0; j < n; j++)
    {
        waitpid(pids[j], &status, 0);
    }
    free(pids);
    return 0;
}