#ifndef MATH_H_
#define MATH_H_

#define add(a, b) _Generic((a), \
    int: _Generic((b), \
        int: add_int, \
        double: add_int_double \
    ), \
    double: _Generic((b), \
        int: add_double_int, \
        double: add_double \
    ) \
)(a, b)

int add_int(int a, int b);
double add_int_double(int a, double b);
double add_double_int(double a, int b);
double add_double(double a, double b);

#endif // MATH_H_