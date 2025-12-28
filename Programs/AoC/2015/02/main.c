#include<stdio.h>
#include<stdlib.h>
#include<string.h>
int main() {
    char * buffer = 0;
    long length;
    long read;
    FILE *f = fopen("input.txt", "r");
    long total = 0;
    long stotal = 0;
    int sides[3] = {0};
    long sum =0;
    long ssum =0;
    int i = 0;
    while ((read = getline(&buffer, &length, f)) != -1)
    {
        if (buffer[read-1] == '\n') {
            buffer[read-1] = '\0';
        }
        char line[read-1];
        strcpy(line, buffer);
        char *token, *str, *tofree;
        tofree = str = strdup(line);
        while ((token = strsep(&str, "x")))
        {
            sides[i++] = atoi(token);
        }
        free(tofree);
        // printf("%zu\n", read);
        // printf("%s\n", buffer);
        // printf("%s\n", line);
        // printf("%i - %i - %i\n", sides[0], sides[1], sides[2]);
        int smallestSides[2];
        if (sides[0] >= sides[1] && sides[2] >= sides[1]) {
            smallestSides[0] = sides[1];
            if (sides[0] >= sides[2]) {
                smallestSides[1] = sides[2];
            } else {
                smallestSides[1] = sides[0];
            }
        } else if (sides[1] >= sides[0] && sides[2] >= sides[0]) {
            smallestSides[0] = sides[0];
            if (sides[1] >= sides[2]) {
                smallestSides[1] = sides[2];
            } else {
                smallestSides[1] = sides[1];
            }
        } else if (sides[1] >= sides[2] && sides[0] >= sides[2]) {
            smallestSides[0] = sides[2];
            if (sides[0] >= sides[1]) {
                smallestSides[1] = sides[1];
            } else {
                smallestSides[1] = sides[0];
            }
        }
        // printf("%i - %i\n", smallestSides[0], smallestSides[1]);
        sum = (2 * sides[0] * sides[1]) + (2 * sides[1] * sides[2]) + (2 * sides[0] * sides[2]) + (smallestSides[0] * smallestSides[1]);
        ssum = (sides[0] * sides[1] * sides[2]) + (2 * smallestSides[0] + 2 * smallestSides[1]);
        total += sum;
        stotal += ssum;
        // printf("%i\n", sum);
        // printf("%i\n", ssum);
        // printf("%i\n", (2 * sides[0] * sides[1]) + (2 * sides[1] * sides[2]) + (2 * sides[0] * sides[2]) + (sides[0] * sides[1]));
        i = 0;
    }
    printf("Total: %i\n", total);
    printf("sTotal: %i\n", stotal);
    return 0;
}