#include <stdbool.h>
#include "math.h"

const char *functions[] = {
    "sin", "cos", "tan", "csc", "sec", "cot",   // Trigonometric functions
    "log", "log10", "loge", "ln", "log2"        // log = log10 / loge = ln
    "sqrt",
};

const char *const_values[] = {
    "e",        // 2.7182818284590452353602874713
    "pi",       // 3.1415926535897932384626433832
    "c",        // 299792458 (metres per second)
};

const char *mods[] = {
    "degree", "radian"
};

bool is_valid_function() {

}

int add_int(int a, int b) {
    return a + b;

}
double add_int_double(int a, double b) {
    return a + b;
}

double add_double_int(double a, int b) {
    return a + b;
}

double add_double(double a, double b) {
    return a + b;
}
