#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

int main(void) {
    srand((unsigned int)(time(NULL) ^ getpid()));
    char buf[11];

    for (;;) {
        int letter = 'A' + (rand() % 26);
        for (int i = 0; i < 10; i++) {
            buf[i] = (char)letter;
        }
        buf[10] = '\0';
        fprintf(stderr, " * letter: %s\n", buf);
        fprintf(stdout,"%s\n", buf);
        fflush(stdout);
        sleep(1);
    }
    return 0;
}
