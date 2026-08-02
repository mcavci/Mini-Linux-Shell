#include <string.h>
#include <stdio.h>
#include "parser.h"

int parse_input(char *input, char **args, int *background) {
    int i = 0;
    *background = 0;
    char *token = strtok(input, " ");
    while (token != NULL) {
        args[i++] = token;
        token = strtok(NULL, " ");
    }
    args[i] = NULL;

    if (i > 0 && strcmp(args[i-1], "&") == 0) {
        *background = 1;
        args[i-1] = NULL;
        i--;
    }
    return i; 
}

void find_redirects(char **args, int count, int *in_redirect, int *out_redirect) {
    *in_redirect = -1;
    *out_redirect = -1;
    for (int j = 0; j < count; j++) {
        if (args[j] != NULL) {
            if (strcmp(args[j], "<") == 0) {
                *in_redirect = j;
            } else if (strcmp(args[j], ">") == 0) {
                *out_redirect = j;
            }
        }
    }
}

int find_pipe(char **args, int count) {
    for (int j = 0; j < count; j++) {
        if (args[j] != NULL && strcmp(args[j], "|") == 0) {
            return j;
        }
    }
    return -1;
}
