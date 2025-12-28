#ifndef LEXER_H_
#define LEXER_H_
extern void output(const char* content);
extern void outputChar(char content);
extern void outputLen(const char* content, int len);

typedef enum {
    TOKEN_END = 0,          // line >= content_len
    TOKEN_NUMBER,           // 123213 / 123.123
    TOKEN_PLUS,             // +
    TOKEN_MINUS,            // -
    TOKEN_MULTIPLY,         // *
    TOKEN_DIVIDE,           // /
    TOKEN_POWER,            // ^
    TOKEN_LEFT_PAREN,       // (
    TOKEN_RIGHT_PAREN,      // )
    TOKEN_COMMA,            // ,
    TOKEN_FUNCTION,         // sin()
    TOKEN_EQUATION,         // x=123+1123 / f(x)=123+x
    TOKEN_CONSTANTS,        // e = 2.71... / pi = 3.14... 
    TOKEN_WHITESPACE,       // %20 / \r / \n / \t
    TOKEN_INVALID,          // Etc
} Token_Kind;

// Include Postion? or calculate it from Lexer struct

typedef struct {
    Token_Kind kind;
    const char *text;
    int text_len;
} Token;

typedef struct {
    const char *content;
    int content_len;
    int cursor;
    int line;
    int bol;
} Lexer;

Lexer *lexer_new(const char *content, int content_len);
void lexer_trim_left(Lexer *l);
Token lexer_next(Lexer *l);
const char *token_kind_name(Token_Kind kind);
#endif // LEXER_H_