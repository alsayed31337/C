#include<stdio.h>
#include<unistd.h>
#include <sys/stat.h>

int main(int argc, char **argv) {
    if (argc != 2) {
        printf("Must have one argument (filename / directory)\n");
        return -1;
    }
    char *filename = argv[1];
    stat sb;
    if (stat(argv[1], &sb)) {
        
    }
    printf("%i - %s\n", argc, filename);
    return 0;
}