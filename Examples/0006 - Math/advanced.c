#include<stdio.h>
#include<math.h> /* -lm to link math library */

int main(void) {
    float x = 0.8;
    float x2 = 0.1;
    double y = 0.2;
    double y2 = 0.3;
    long double z = 0.5;
    long double z2 = 0.4;

    puts("Trigonometric functions");
    printf("asinf(%f)=%f\n", x, asinf(x));
    printf("acosf(%f)=%f\n", x, acosf(x));
    printf("asin(%lf)=%lf\n", y, asin(y));
    printf("acos(%lf)=%lf\n", y, asin(y));
    printf("asinl(%Lf)=%Lf\n", z, asinl(z));
    printf("acosl(%Lf)=%Lf\n", z, asinl(z));
    printf("atanf(%f)=%f\n", x, atanf(x));
    printf("atan2f(%f, %f)=%f\n", x, x2, atan2f(x, x2));
    printf("atan(%lf)=%lf\n", y, atan(y));
    printf("atan2(%lf, %lf)=%lf\n", y, y2, atan2(y, y2));
    printf("atanl(%Lf)=%Lf\n", z, atanl(z));
    printf("atan2l(%Lf, %Lf)=%Lf\n", z, z2, atan2l(z, z2));
    puts("Hyperbolic functions");
    return 0;
}