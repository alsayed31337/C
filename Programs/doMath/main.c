#include <string.h>
#include "lib/lexer.h"
#include "lib/math.h"

Lexer* lexer() {
    const char *content = "+sin-";
    Lexer *l = lexer_new(content, strlen(content));
    Token t;
    t = lexer_next(l);
    while (t.kind != TOKEN_END)
    {
        outputLen(t.text, t.text_len);
        output(token_kind_name(t.kind));
        t = lexer_next(l);
    }
    return l;
}

int parser() {
    return 0;
}
