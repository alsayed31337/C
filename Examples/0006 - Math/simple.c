#include<stdio.h>

int main(void) {
    int x = 10;
    unsigned int y = 20;

    puts("Unary Operators");
    printf("x=%x=%d\n", x, x);
    printf("y=%x=%d\n", y, y);
    printf("&x=%x\n", &x);
/*     printf("*x=%d\n", *x); */
    printf("+x=%x\n", +x);
    printf("~x=%x\n", ~x);
    printf("-x=%x\n", -x);

    puts("Simple Math Operations");
    printf("x+2=%d\n", x + 2);
    printf("x-2=%d\n", x - 2);
    printf("x*2=%d\n", x * 2);
    printf("x/3=%f\n", (float)x / 3);
    printf("x%c2=%d\n", '%', x % 2);

    puts("Bit Shift");
    printf("x>>1=%d\n", x >> 1);
    printf("y>>1=%d\n", y >> 1);
    printf("x>>2=%d\n", x >> 2);
    printf("y>>2=%d\n", y >> 2);
    printf("x>>3=%d\n", x >> 3);
    printf("y>>3=%d\n", y >> 3);
    printf("x>>4=%d\n", x >> 4);
    printf("y>>4=%d\n", y >> 4);
    printf("x<<1=%d\n", x << 1);
    
    puts("Bits Rotations");
    printf("(x << shift) | (x >> (32 - shift))=%d\n", (x << 8) | (x >> (32 - 8)));
    printf("(x >> shift) | (x << (32 - shift))=%d\n", (x >> 8) | (x << (32 - 8)));
    printf("(y << shift) | (y >> (32 - shift))=%d\n", (y << 8) | (y >> (32 - 8)));
    printf("(y >> shift) | (y << (32 - shift))=%d\n", (y >> 8) | (y << (32 - 8)));

    puts("Bitwise Operators");
    printf("(And) x&2=%d\n", x & 2);
    printf("(OR) x|2=%d\n", x | 2);
    printf("(XOR) x^2=%d\n", x ^ 2);
    return 0;
}