#include <stdlib.h>
#include <ctype.h>
#include "lexer.h"
#include "common.h"

Lexer *lexer_new(const char *content, int content_len) {
    Lexer *l = (Lexer*)malloc(sizeof(Lexer));
    l->content = content;
    l->content_len = content_len;
    return l;
}

void lexer_trim_left(Lexer *l) {
    while (l->cursor < l->content_len && isspace(l->content[l->cursor])) {
        char x = l->content[l->cursor];
        l->cursor += 1;
        if (x == '\n') {
            l->line += 1;
            l->bol = l->cursor;
        }
    }
}

Token lexer_next(Lexer *l) {
    lexer_trim_left(l);

    Token token = {
        .text = &l->content[l->cursor],
    };

    if (l->cursor >= l->content_len) return token;

    if (l->content[l->cursor] == '+') {
        l->cursor += 1;
        token.kind = TOKEN_PLUS;
        token.text_len = 1;
        return token;
    }

    if (is_symbol_start(l->content[l->cursor])) {
        token.kind = TOKEN_FUNCTION; // TOKEN_FUNCTION, TOKEN_EQUATION, TOKEN_CONSTANTS
        while (l->cursor < l->content_len && is_symbol(l->content[l->cursor]))
        {
            l->cursor += 1;
            token.text_len += 1;
        }
        return token;
    }

    token.kind = TOKEN_INVALID;
    l->cursor += 1;
    token.text_len = 1;
    return token;
}

const char *token_kind_name(Token_Kind kind) {
    switch (kind) {
        case TOKEN_END: return "end of content";
        case TOKEN_NUMBER: return "number value";
        case TOKEN_PLUS: return "plus sign";
        case TOKEN_MINUS: return "minus sign";
        case TOKEN_MULTIPLY: return "multiply sign";
        case TOKEN_DIVIDE: return "divide sign";
        case TOKEN_POWER: return "power sign";
        case TOKEN_LEFT_PAREN: return "left paren";
        case TOKEN_RIGHT_PAREN: return "right paren";
        case TOKEN_FUNCTION: return "start of function";
        case TOKEN_EQUATION: return "start of equation";
        case TOKEN_CONSTANTS: return "constant value";
        case TOKEN_WHITESPACE: return "white space";
        case TOKEN_INVALID: return "invalid value";
        default: return "wtf";
    }
}