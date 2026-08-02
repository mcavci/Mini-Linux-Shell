#ifndef PARSER_H
#define PARSER_H

#define MAX_LINE 80

int parse_input(char *input, char **args, int *background);
void find_redirects(char **args, int count, int *in_redirect, int *out_redirect);
int find_pipe(char **args, int count);

#endif