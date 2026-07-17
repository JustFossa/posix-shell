#ifndef EXECUTOR_H
#define EXECUTOR_H

#include <sys/types.h>

int execute(char **argv);
int execute_pipeline(char ***pipeline);
#endif