#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/wait.h>
#include <unistd.h>

typedef struct {
    char **argv;
} stage_t;

typedef struct {
    stage_t *stages;
    size_t nstages;
    size_t cap;
} pipeline_t;

// you may not like it, but this is what absolute coding looks like
static pipeline_t pipeline = {0};
static int (*pipes)[2];

static void die(const char *msg) {
    perror(msg);
    exit(EXIT_FAILURE);
}

int parse_argv(int argc, char **argv) {
    for (int i = 1; i < argc;) {
        if (strcmp(argv[i], "--") != 0) {
            fprintf(stderr, "error: expected '--' before a stage (got '%s')\n",
                    argv[i]);
            return 2;
        }
        i++;
        if (i >= argc) {
            fprintf(stderr, "error: empty stage\n");
            return 2;
        }

        int start = i;
        while (i < argc && strcmp(argv[i], "--") != 0) i++;
        int end = i;

        if (pipeline.nstages == pipeline.cap) {
            // maybe could be better, but so do I and yet here we are
            pipeline.cap = pipeline.cap ? pipeline.cap * 2 : 4;
            pipeline.stages = realloc(pipeline.stages, pipeline.cap * sizeof(stage_t));
            if (!pipeline.stages) die("realloc");
        }

        pipeline.stages[pipeline.nstages].argv
            = malloc((end - start + 1) * sizeof(char *));

        if (!pipeline.stages[pipeline.nstages].argv) die("calloc");

        for (int j = start; j < end; j++) {
            pipeline.stages[pipeline.nstages].argv[j - start] = argv[j];
        }

        pipeline.stages[pipeline.nstages].argv[end - start] = NULL;
        pipeline.nstages++;
    }

    return 0;
}

int main(int argc, char **argv) {
    if (argc < 2) {
        fprintf(
            stderr,
            "usage: %s -- cmd1 [args...] -- cmd2 [args...] -- cmd3 [args...]\n",
            argv[0]);
        return 1;
    }

    int rc = parse_argv(argc, argv);
    if (rc != 0) return rc;

    if (pipeline.nstages < 1) {
        fprintf(stderr, "error: no stages\n");
        return 2;
    }
    if (pipeline.nstages == 1) {
        execvp(pipeline.stages[0].argv[0], pipeline.stages[0].argv);
        die("execvp (single stage)");
    }

    pipes = malloc((pipeline.nstages - 1) * sizeof(int[2]));
    if (!pipes) die("calloc pipes");

    for (size_t p = 0; p < pipeline.nstages - 1; p++) {
        if (pipe(pipes[p]) == -1) die("pipe");
    }

    pid_t *pids = malloc(pipeline.nstages * sizeof(pid_t));
    if (!pids) die("calloc pids");

    for (size_t i = 0; i < pipeline.nstages; i++) {
        pid_t pid = fork();
        if (pid < 0) die("fork");
        if (pid == 0) {
            if (i > 0) {
                if (dup2(pipes[i - 1][0], STDIN_FILENO) == -1) {
                    die("dup2 stdin");
                }
            }

            if (i + 1 < pipeline.nstages) {
                // not last: stdout to next pipe write end
                if (dup2(pipes[i][1], STDOUT_FILENO) == -1) die("dup2 stdout");
            }

            for (size_t k = 0; k < pipeline.nstages - 1; k++) {
                close(pipes[k][0]);
                close(pipes[k][1]);
            }

            execvp(pipeline.stages[i].argv[0], pipeline.stages[i].argv);
            fprintf(stderr, "execvp failed for '%s': %s\n",
                    pipeline.stages[i].argv[0], strerror(errno));
            _exit(127);
        }
        pids[i] = pid;
    }

    // parent: close all pipe fds
    for (size_t k = 0; k < pipeline.nstages - 1; k++) {
        close(pipes[k][0]);
        close(pipes[k][1]);
    }

    // wait for all children
    int status = 0;
    rc = 0;

    for (size_t i = 0; i < pipeline.nstages; i++) {
        if (waitpid(pids[i], &status, 0) == -1) {
            rc = 1;
        } else if (WIFEXITED(status) && WEXITSTATUS(status) != 0) {
            rc = WEXITSTATUS(status);
        } else if (WIFSIGNALED(status)) {
            rc = 128 + WTERMSIG(status);
        }
    }

    return rc;
}
