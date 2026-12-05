#include <stdio.h>
#include <stdlib.h>
#include "scanner.h"

void scanner_init(struct scanner *s, const char *filename, const char *src)
{
    s->filename = filename;
    s->cur = src;
    s->line = 1;
    s->col = 1;
}

/* Consume one character, keeping line and column up to date. */
static void next_char(struct scanner *s)
{
    if (*s->cur == '\n') {
        s->line++;
        s->col = 1;
    } else {
        s->col++;
    }
    s->cur++;
}

/* Skip a comment. s->cur points at the opening slash. */
static void skip_comment(struct scanner *s)
{
    int line = s->line;
    int col = s->col;

    next_char(s);   /* '/' */
    next_char(s);   /* '*' */
    while (!(s->cur[0] == '*' && s->cur[1] == '/')) {
        if (*s->cur == '\0') {
            fprintf(stderr, "%s:%d:%d: error: unterminated comment\n",
                    s->filename, line, col);
            exit(1);
        }
        next_char(s);
    }
    next_char(s);   /* '*' */
    next_char(s);   /* '/' */
}

/* Comments are whitespace too: the standard replaces each with a space. */
static void skip_whitespace(struct scanner *s)
{
    for (;;) {
        switch (*s->cur) {
        case ' ':
        case '\t':
        case '\n':
        case '\r':
        case '\v':
        case '\f':
            next_char(s);
            break;
        case '/':
            if (s->cur[1] != '*')
                return;
            skip_comment(s);
            break;
        default:
            return;
        }
    }
}

static struct token make_token(struct scanner *s, enum token_kind kind,
                               const char *start, int len)
{
    struct token t;

    t.kind = kind;
    t.start = start;
    t.len = len;
    t.line = s->line;
    t.col = s->col;
    return t;
}

struct token next_token(struct scanner *s)
{
    skip_whitespace(s);

    if (*s->cur == '\0')
        return make_token(s, TOK_EOF, s->cur, 0);

    fprintf(stderr, "%s:%d:%d: error: unexpected character '%c'\n",
            s->filename, s->line, s->col, *s->cur);
    exit(1);
}

const char *token_name(enum token_kind kind)
{
    switch (kind) {
    case TOK_EOF:
        return "end of file";
    }
    return "?";
}
