#include <stdio.h>
#include <stdlib.h>
#include "scanner.h"
#include "parser.h"

struct parser {
    struct scanner sc;
    struct token tok;   /* current (lookahead) token */
};

static void advance(struct parser *p)
{
    p->tok = next_token(&p->sc);
}

static void expect(struct parser *p, enum token_kind kind)
{
    if (p->tok.kind != kind) {
        fprintf(stderr, "%s:%d:%d: error: expected %s\n",
                p->sc.filename, p->tok.line, p->tok.col, token_name(kind));
        exit(1);
    }
    advance(p);
}

/* translation-unit: (nothing yet) EOF */
static void parse_translation_unit(struct parser *p)
{
    expect(p, TOK_EOF);
}

void parse(const char *filename, const char *src)
{
    struct parser p;

    scanner_init(&p.sc, filename, src);
    advance(&p);
    parse_translation_unit(&p);
}
