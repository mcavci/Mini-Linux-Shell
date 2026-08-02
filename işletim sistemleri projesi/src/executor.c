#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
#include <fcntl.h>
#include "executor.h"

void execute_command(char **args, int background, int in_redirect, int out_redirect) {
    pid_t pid = fork();

    if (pid < 0) {
        fprintf(stderr, "Fork basarisiz oldu.\n");
        return;
    }
    else if (pid == 0) {
        if (out_redirect != -1) {
            char *out_file = args[out_redirect + 1];
            int fd_out = open(out_file, O_WRONLY | O_CREAT | O_TRUNC, 0644);
            if (fd_out < 0) {
                perror("Cikti dosyasi acilamadi");
                exit(1);
            }
            dup2(fd_out, STDOUT_FILENO);
            close(fd_out);
            args[out_redirect] = NULL;
        }

        if (in_redirect != -1) {
            char *in_file = args[in_redirect + 1];
            int fd_in = open(in_file, O_RDONLY);
            if (fd_in < 0) {
                perror("Girdi dosyasi acilamadi");
                exit(1);
            }
            dup2(fd_in, STDIN_FILENO);
            close(fd_in);
            args[in_redirect] = NULL;
        }

        if (execvp(args[0], args) < 0) {
            printf("Komut bulunamadi.\n");
            exit(1);
        }
    }
    else {
        if (!background) {
            waitpid(pid, NULL, 0);
        } else {
            printf("[Process arka planda calisiyor, PID: %d]\n", pid);
        }
    }
}

void execute_piped_commands(char **args, int pipe_index, int background) {
    args[pipe_index] = NULL;
    char **left_args = args;
    char **right_args = &args[pipe_index + 1];

    int fd[2];
    if (pipe(fd) == -1) {
        perror("Pipe olusturulamadi");
        return;
    }

    pid_t pid1 = fork();
    if (pid1 == 0) {
        dup2(fd[1], STDOUT_FILENO);
        close(fd[0]);
        close(fd[1]);
        if (execvp(left_args[0], left_args) < 0) {
            perror("Sol komut hatasi");
            exit(1);
        }
    }

    pid_t pid2 = fork();
    if (pid2 == 0) {
        dup2(fd[0], STDIN_FILENO);
        close(fd[1]);
        close(fd[0]);
        if (execvp(right_args[0], right_args) < 0) {
            perror("Sag komut hatasi");
            exit(1);
        }
    }

    close(fd[0]);
    close(fd[1]);

    if (!background) {
        waitpid(pid1, NULL, 0);
        waitpid(pid2, NULL, 0);
    } else {
        printf("[Pipe islemi arka planda calisiyor]\n");
    }
}