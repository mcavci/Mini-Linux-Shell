#ifndef EXECUTOR_H
#define EXECUTOR_H

void execute_command(char **args, int background, int in_redirect, int out_redirect);
void execute_piped_commands(char **args, int pipe_index, int background);

#endif