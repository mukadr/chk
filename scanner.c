#include <stdio.h>
#include <stdlib.h>
#include "scanner.h"

void scanner_init(struct scanner *s, const char *filename, const char *src)
{
    s->filename = filename;
    s->cur = src;
}

static struct token make_token(enum token_kind kind, const char *start,
                               int len)
{
    struct token t;

    t.kind = kind;
    t.start = start;
    t.len = len;
    return t;
}

struct token next_token(struct scanner *s)
{
    if (*s->cur == '\0')
        return make_token(TOK_EOF, s->cur, 0);

    fprintf(stderr, "%s: error: unexpected character '%c'\n",
            s->filename, *s->cur);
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
