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
    int x = 0, y = 0, uniqPos = 1;
    int rows = 1;

    int **pos = (int **)malloc(sizeof(int *) * rows);
    for (size_t i = 0; i < rows; i++)
    {
        pos[i] = (int *)malloc(2 * sizeof(int));
    }
    
    pos = (int **)malloc(sizeof(int *) * 2);
    for (size_t i = 0; i < 2; i++)
    {
        pos[i] = (int *)malloc(2 * sizeof(int));
    }
    
    pos[0][0] = 2;
    pos[0][1] = 0;
    pos[1][1] = 0;
    printf("%i", pos[0][0]);

    return 0;
}