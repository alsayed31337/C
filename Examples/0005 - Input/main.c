#include<stdio.h>

int main(void) {
    int i;
    char c;
    float f;
    double lf;
    char s[20] = {0};

    /*scanf("%d %c %f %lf %s", &i, &c, &f, &lf, s); s cause bufferoverflow*/
    scanf("%d %c %f %lf", &i, &c, &f, &lf);
    fgets(s, 20, stdin);
    printf("%d %c %f %lf %s!\n", i, c, f, lf, s);
    return 0;
}