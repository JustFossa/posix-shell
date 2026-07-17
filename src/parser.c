#include "parser.h"
#include <string.h>

#define DELIMITERS " \t\r\n\a"
#define INITIAL_CAPACITY 16

char **parse_line(char *line_buffer)
{
    size_t capacity = INITIAL_CAPACITY;

    char **tokens = malloc(capacity * sizeof(char *));

    char *saveptr = NULL;

    char *token = strtok_r(line_buffer, DELIMITERS, &saveptr);

    if (tokens == NULL)
    {
        return NULL;
    }

    size_t index = 0;
    while (token != NULL)
    {
        if (index >= capacity - 1)
        {
            capacity *= 2;
            char **temp = realloc(tokens, capacity * sizeof(char *));
            if (temp == NULL)
            {
                free(tokens);
                return NULL;
            }
            tokens = temp;
        }

        tokens[index] = token;
        token = strtok_r(NULL, DELIMITERS, &saveptr);
        index++;
    }

    tokens[index] = NULL;
    return tokens;
}

void free_tokens(char **argv)
{
    if (argv == NULL)
    {
        return;
    }
    free(argv);
    return;
}

char ***parse_input(char *line_buffer)
{
    unsigned int capacity = INITIAL_CAPACITY;

    char ***pipeline = malloc(capacity * sizeof(*pipeline));

    char *saveptr = NULL;

    char *token = strtok_r(line_buffer, "|", &saveptr);

    unsigned int index = 0;

    if (pipeline == NULL)
    {
        return NULL;
    }

    while (token != NULL)
    {
        if (index >= capacity - 1)
        {
            capacity *= 2;
            char ***temp = realloc(pipeline, capacity * sizeof(*temp));
            if (temp == NULL)
            {
                free(pipeline);
                return NULL;
            }
            pipeline = temp;
        }
        char **argv = parse_line(token);
        if (argv == NULL)
        {
            free(pipeline);
            return NULL;
        }
        pipeline[index] = argv;

        token = strtok_r(NULL, "|", &saveptr);
        index++;
    }
    pipeline[index] = NULL;

    return pipeline;
}

void free_pipeline(char ***pipeline)
{
    if (pipeline == NULL)
    {
        return;
    }

    size_t i = 0;
    while (pipeline[i] != NULL)
    {
        free_tokens(pipeline[i]);
        i++;
    }
    free(pipeline);
}