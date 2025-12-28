#include <ctype.h>
#include "common.h"

bool is_symbol_start(char x) {
    return isalpha(x) || x == '_';
}

bool is_symbol(char x) {
    return isalnum(x) || x == '_';
}