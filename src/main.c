#include "parser.h"
#include <stdio.h>
#include "executor.h"
#include <sys/types.h>

int main()
{
    char *line_buffer = NULL;
    size_t line_size = 0;
    ssize_t nread;

    while (1)
    {
        printf("shell> ");
        fflush(stdout);
        nread = getline(&line_buffer, &line_size, stdin);
        if (nread == -1)
        {
            printf("\n");
            free(line_buffer);
            break;
        }
        char ***pipeline = parse_input(line_buffer);
        if (pipeline != NULL && pipeline[0] != NULL)
        {
            execute_pipeline(pipeline);
        }
        free_pipeline(pipeline);
    }
    return 0;
}