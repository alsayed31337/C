#include<stdio.h>
#include<stdlib.h>
int main() {
    char * buffer = 0;
    long length;
    FILE *f = fopen("input.txt", "r");
    fseek(f, 0, SEEK_END);
    length = ftell(f);
    fseek(f, 0, SEEK_SET);
    buffer = malloc(length);
    fread(buffer, 1, length, f);
    fclose(f);

    int floor = 0;
    int flooredBasement = -1;
    for (int i = 0; i < length; i++)
    {
        if ( buffer[i] == '(') {
            floor++;
        } else {
            floor--;
        }
        if (floor == -1 && flooredBasement == -1) {
            flooredBasement = i + 1;
        }
    }
    printf("Floor: %i\nFloored Basement: %i\n", floor, flooredBasement);
    return 0;
}