#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<errno.h>
#include<signal.h>

extern int errno;

static void catch_function(int signal) {
    puts("Interactive attention signal caught.");
}

int main(void) {
    /*
        char *ptr = malloc(200000000000UL);
        if (ptr == NULL) {
            puts("Error: malloc failed");
            puts(strerror(errno));
        } else {
            free(ptr);
        }
    */
    if (signal(SIGINT, catch_function) == SIG_ERR) {
        fputs("An error occurred while setting a signal handler.\n", stderr);
        return EXIT_FAILURE;
    }
    puts("Raising the interactive attention signal.");
    if (raise(SIGINT) != 0) {
        fputs("Error raising the signal.\n", stderr);
        return EXIT_FAILURE;
    }
    puts("Exiting.");
    exit(EXIT_SUCCESS);
}