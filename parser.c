#include <stdarg.h>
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

/* Report an error at the current token and stop. */
static void error(struct parser *p, const char *fmt, ...)
{
    va_list ap;

    fprintf(stderr, "%s:%d:%d: error: ", p->sc.filename, p->tok.line, p->tok.col);
    va_start(ap, fmt);
    vfprintf(stderr, fmt, ap);
    va_end(ap);
    fprintf(stderr, "\n");
    exit(1);
}

/* If the current token is of the given kind, consume it and return 1. */
static int accept(struct parser *p, enum token_kind kind)
{
    if (p->tok.kind != kind)
        return 0;
    advance(p);
    return 1;
}

/* Report that something else was expected at the current token. */
static void expected(struct parser *p, const char *what)
{
    if (p->tok.kind == TOK_EOF)
        error(p, "expected %s, found end of file", what);
    error(p, "expected %s, found '%.*s'", what, p->tok.len, p->tok.start);
}

/* The current token must be of the given kind: consume it or fail. */
static void expect(struct parser *p, enum token_kind kind)
{
    if (!accept(p, kind))
        expected(p, token_name(kind));
}

static int is_type_specifier(struct parser *p)
{
    return p->tok.kind == TOK_VOID || p->tok.kind == TOK_INT;
}

/*
 * type-specifier:
 *     'void'
 *     'int'
 */
static void parse_type_specifier(struct parser *p)
{
    if (accept(p, TOK_VOID))
        return;
    expect(p, TOK_INT);
}

static void parse_expression(struct parser *p);

/*
 * primary-expression:
 *     identifier
 *     number
 *     '(' expression ')'
 */
static void parse_primary_expression(struct parser *p)
{
    if (accept(p, TOK_IDENT))
        return;
    if (accept(p, TOK_LPAREN)) {
        parse_expression(p);
        expect(p, TOK_RPAREN);
        return;
    }
    if (!accept(p, TOK_NUMBER))
        expected(p, "expression");
}

/*
 * unary-expression:
 *     primary-expression
 *     ('-' | '+' | '!' | '~') unary-expression
 */
static void parse_unary_expression(struct parser *p)
{
    if (accept(p, TOK_MINUS) || accept(p, TOK_PLUS) || accept(p, TOK_BANG) || accept(p, TOK_TILDE)) {
        parse_unary_expression(p);
        return;
    }
    parse_primary_expression(p);
}

/*
 * multiplicative-expression:
 *     unary-expression (('*' | '/' | '%') unary-expression)*
 */
static void parse_multiplicative_expression(struct parser *p)
{
    parse_unary_expression(p);
    while (accept(p, TOK_STAR) || accept(p, TOK_SLASH) || accept(p, TOK_PERCENT))
        parse_unary_expression(p);
}

/*
 * additive-expression:
 *     multiplicative-expression (('+' | '-') multiplicative-expression)*
 */
static void parse_additive_expression(struct parser *p)
{
    parse_multiplicative_expression(p);
    while (accept(p, TOK_PLUS) || accept(p, TOK_MINUS))
        parse_multiplicative_expression(p);
}

/*
 * relational-expression:
 *     additive-expression (('<' | '>' | '<=' | '>=') additive-expression)*
 */
static void parse_relational_expression(struct parser *p)
{
    parse_additive_expression(p);
    while (accept(p, TOK_LT) || accept(p, TOK_GT) || accept(p, TOK_LE) || accept(p, TOK_GE))
        parse_additive_expression(p);
}

/*
 * equality-expression:
 *     relational-expression (('==' | '!=') relational-expression)*
 */
static void parse_equality_expression(struct parser *p)
{
    parse_relational_expression(p);
    while (accept(p, TOK_EQ) || accept(p, TOK_NE))
        parse_relational_expression(p);
}

/*
 * logical-and-expression:
 *     equality-expression ('&&' equality-expression)*
 */
static void parse_logical_and_expression(struct parser *p)
{
    parse_equality_expression(p);
    while (accept(p, TOK_ANDAND))
        parse_equality_expression(p);
}

/*
 * logical-or-expression:
 *     logical-and-expression ('||' logical-and-expression)*
 */
static void parse_logical_or_expression(struct parser *p)
{
    parse_logical_and_expression(p);
    while (accept(p, TOK_OROR))
        parse_logical_and_expression(p);
}

/*
 * expression:
 *     logical-or-expression
 */
static void parse_expression(struct parser *p)
{
    parse_logical_or_expression(p);
}

/*
 * statement:
 *     ';'
 *     'return' expression? ';'
 */
static void parse_statement(struct parser *p)
{
    if (accept(p, TOK_SEMI))
        return;

    expect(p, TOK_RETURN);
    if (p->tok.kind != TOK_SEMI)
        parse_expression(p);
    expect(p, TOK_SEMI);
}

/*
 * declaration:
 *     type-specifier identifier ('=' expression)? ';'
 */
static void parse_declaration(struct parser *p)
{
    parse_type_specifier(p);
    expect(p, TOK_IDENT);
    if (accept(p, TOK_ASSIGN))
        parse_expression(p);
    expect(p, TOK_SEMI);
}

/*
 * compound-statement:
 *     '{' declaration* statement* '}'
 */
static void parse_compound_statement(struct parser *p)
{
    expect(p, TOK_LBRACE);
    while (is_type_specifier(p))
        parse_declaration(p);
    while (p->tok.kind != TOK_RBRACE && p->tok.kind != TOK_EOF) {
        if (is_type_specifier(p))
            error(p, "declarations must come before statements in C89");
        parse_statement(p);
    }
    expect(p, TOK_RBRACE);
}

/*
 * external-declaration:
 *     type-specifier identifier ';'
 *     type-specifier identifier '(' 'void'? ')' compound-statement
 */
static void parse_external_declaration(struct parser *p)
{
    parse_type_specifier(p);
    expect(p, TOK_IDENT);
    if (accept(p, TOK_LPAREN)) {
        accept(p, TOK_VOID);
        expect(p, TOK_RPAREN);
        parse_compound_statement(p);
    } else {
        expect(p, TOK_SEMI);
    }
}

/*
 * translation-unit:
 *     external-declaration* EOF
 */
static void parse_translation_unit(struct parser *p)
{
    while (p->tok.kind != TOK_EOF)
        parse_external_declaration(p);
}

void parse(const char *filename, const char *src)
{
    struct parser p;

    scanner_init(&p.sc, filename, src);
    advance(&p);
    parse_translation_unit(&p);
}
