#ifndef PARSER_H
#define PARSER_H

#include <stdlib.h>
#include <stddef.h>

char **parse_line(char *argv);
void free_tokens(char **argv);
char ***parse_input(char *line_buffer);
void free_pipeline(char ***pipeline);

#endif
