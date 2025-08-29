#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>

#define CLOSE_PIPE(pipe) \
    close(pipe[0]);      \
    close(pipe[1]);

int main(void) {
    int pipe1[2];
    int pipe2[2];
    pid_t pid1, pid2, pid3;

    if (pipe(pipe1) == -1) {
        perror("pipe1");
        exit(EXIT_FAILURE);
    }
    if (pipe(pipe2) == -1) {
        perror("pipe2");
        exit(EXIT_FAILURE);
    }

    pid1 = fork();
    if (pid1 < 0) {
        perror("fork pid1");
        exit(EXIT_FAILURE);
    }
    if (pid1 == 0) {
        /* child1: letter */
        if (dup2(pipe1[1], STDOUT_FILENO) == -1) {
            perror("dup2 letter");
            _exit(EXIT_FAILURE);
        }

        CLOSE_PIPE(pipe1);
        CLOSE_PIPE(pipe2);

        execlp("./letter", "letter", (char *)NULL);
        perror("execlp letter");
        _exit(EXIT_FAILURE);
    }

    pid2 = fork();
    if (pid2 < 0) {
        perror("fork pid2");
        exit(EXIT_FAILURE);
    }
    if (pid2 == 0) {
        /* child2: numberer */

        if (dup2(pipe1[0], STDIN_FILENO) == -1) {
            perror("dup2 numberer stdin");
            _exit(EXIT_FAILURE);
        }
        if (dup2(pipe2[1], STDOUT_FILENO) == -1) {
            perror("dup2 numberer stdout");
            _exit(EXIT_FAILURE);
        }
        CLOSE_PIPE(pipe1);
        CLOSE_PIPE(pipe2);
        execlp("./numberer", "numberer", (char *)NULL);
        perror("execlp numberer");
        _exit(EXIT_FAILURE);
    }

    pid3 = fork();
    if (pid3 < 0) {
        perror("fork pid3");
        exit(EXIT_FAILURE);
    }
    if (pid3 == 0) {
        /* child3: splitter */

        if (dup2(pipe2[0], STDIN_FILENO) == -1) {
            perror("dup2 splitter stdin");
            _exit(EXIT_FAILURE);
        }

        CLOSE_PIPE(pipe1);
        CLOSE_PIPE(pipe2);
        execlp("./splitter", "splitter", (char *)NULL);
        perror("execlp splitter");
        _exit(EXIT_FAILURE);
    }

    CLOSE_PIPE(pipe1);
    CLOSE_PIPE(pipe2);

    int status;
    waitpid(pid3, &status, 0);

    if (WIFEXITED(status)) {
        return WEXITSTATUS(status);
    }

    return EXIT_FAILURE;
}
