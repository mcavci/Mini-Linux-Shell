#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include "parser.h"
#include "executor.h"

int main(void) {
    char *args[MAX_LINE/2 + 1];
    int should_run = 1;

    while (should_run) {
        printf("aga-shell> ");
        fflush(stdout);

        char input[MAX_LINE];
        if (fgets(input, MAX_LINE, stdin) == NULL) {
            continue;
        }

        input[strcspn(input, "\n")] = 0;

        if (strcmp(input, "exit") == 0) {
            should_run = 0;
            continue;
        }

        if (strncmp(input, "cd ", 3) == 0) {
            char *dir = input + 3;
            if (chdir(dir) != 0) {
                perror("cd hatasi");
            }
            continue;
        } else if (strcmp(input, "cd") == 0) {
            printf("Lutfen bir dizin belirtin. (Orn: cd klasor_adi)\n");
            continue;
        }

        int background = 0;
        int count = parse_input(input, args, &background);

        if (count == 0 || args[0] == NULL) {
            continue;
        }

        int pipe_index = find_pipe(args, count);

        if (pipe_index != -1) {
            execute_piped_commands(args, pipe_index, background);
        } else {
            int in_redirect, out_redirect;
            find_redirects(args, count, &in_redirect, &out_redirect);
            execute_command(args, background, in_redirect, out_redirect);
        }
    }
    return 0;
}
