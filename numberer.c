#include <stdio.h>
#include <stdlib.h>

int main(void) {
    char buf[1024];
    while (fgets(buf, sizeof(buf), stdin) != NULL) {
        char new_buf[1024];

        int idx = 0;
        while (buf[idx] != '\0' && buf[idx] != '\n') {
            new_buf[idx] = ('0' + ((int)buf[idx] % 10));
            idx++;
        }

        new_buf[idx] = '\0';

        fprintf(stderr, " * numberer: %s \n", new_buf);
        fprintf(stdout, "%s\n", new_buf);
        fflush(stdout);
    }
    return 0;
}
