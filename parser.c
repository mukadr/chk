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
        fprintf(stderr, "%s:%d:%d: error: expected %s, found ",
                p->sc.filename, p->tok.line, p->tok.col, token_name(kind));
        if (p->tok.kind == TOK_EOF)
            fprintf(stderr, "end of file\n");
        else
            fprintf(stderr, "'%.*s'\n", p->tok.len, p->tok.start);
        exit(1);
    }
    advance(p);
}

/*
 * declaration:
 *     'int' identifier ';'
 */
static void parse_declaration(struct parser *p)
{
    expect(p, TOK_INT);
    expect(p, TOK_IDENT);
    expect(p, TOK_SEMI);
}

/*
 * translation-unit:
 *     declaration* EOF
 */
static void parse_translation_unit(struct parser *p)
{
    while (p->tok.kind != TOK_EOF)
        parse_declaration(p);
}

void parse(const char *filename, const char *src)
{
    struct parser p;

    scanner_init(&p.sc, filename, src);
    advance(&p);
    parse_translation_unit(&p);
}
