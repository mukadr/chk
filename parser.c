#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include "ast.h"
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
static struct token parse_type_specifier(struct parser *p)
{
    struct token t;

    t = p->tok;
    if (!accept(p, TOK_VOID) && !accept(p, TOK_INT))
        expected(p, "type");
    return t;
}

/*
 * Every parse_*_expression function returns 1 if the expression it parsed
 * can be assigned to (an lvalue: a name, possibly in parentheses), else 0.
 */
static int parse_expression(struct parser *p);
static int parse_assignment_expression(struct parser *p);

/*
 * primary-expression:
 *     identifier
 *     number
 *     '(' expression ')'
 */
static int parse_primary_expression(struct parser *p)
{
    int lvalue;

    if (accept(p, TOK_IDENT))
        return 1;
    if (accept(p, TOK_LPAREN)) {
        lvalue = parse_expression(p);
        expect(p, TOK_RPAREN);
        return lvalue;
    }
    if (!accept(p, TOK_NUMBER))
        expected(p, "expression");
    return 0;
}

/*
 * argument-list:
 *     assignment-expression (',' assignment-expression)*
 */
static void parse_argument_list(struct parser *p)
{
    parse_assignment_expression(p);
    while (accept(p, TOK_COMMA))
        parse_assignment_expression(p);
}

/*
 * postfix-expression:
 *     primary-expression ('(' argument-list? ')')*
 */
static int parse_postfix_expression(struct parser *p)
{
    int lvalue = parse_primary_expression(p);

    while (accept(p, TOK_LPAREN)) {
        if (p->tok.kind != TOK_RPAREN)
            parse_argument_list(p);
        expect(p, TOK_RPAREN);
        lvalue = 0;
    }
    return lvalue;
}

/*
 * unary-expression:
 *     postfix-expression
 *     ('-' | '+' | '!' | '~') unary-expression
 */
static int parse_unary_expression(struct parser *p)
{
    if (accept(p, TOK_MINUS) || accept(p, TOK_PLUS) || accept(p, TOK_BANG) || accept(p, TOK_TILDE)) {
        parse_unary_expression(p);
        return 0;
    }
    return parse_postfix_expression(p);
}

/*
 * multiplicative-expression:
 *     unary-expression (('*' | '/' | '%') unary-expression)*
 */
static int parse_multiplicative_expression(struct parser *p)
{
    int lvalue = parse_unary_expression(p);

    while (accept(p, TOK_STAR) || accept(p, TOK_SLASH) || accept(p, TOK_PERCENT)) {
        parse_unary_expression(p);
        lvalue = 0;
    }
    return lvalue;
}

/*
 * additive-expression:
 *     multiplicative-expression (('+' | '-') multiplicative-expression)*
 */
static int parse_additive_expression(struct parser *p)
{
    int lvalue = parse_multiplicative_expression(p);

    while (accept(p, TOK_PLUS) || accept(p, TOK_MINUS)) {
        parse_multiplicative_expression(p);
        lvalue = 0;
    }
    return lvalue;
}

/*
 * relational-expression:
 *     additive-expression (('<' | '>' | '<=' | '>=') additive-expression)*
 */
static int parse_relational_expression(struct parser *p)
{
    int lvalue = parse_additive_expression(p);

    while (accept(p, TOK_LT) || accept(p, TOK_GT) || accept(p, TOK_LE) || accept(p, TOK_GE)) {
        parse_additive_expression(p);
        lvalue = 0;
    }
    return lvalue;
}

/*
 * equality-expression:
 *     relational-expression (('==' | '!=') relational-expression)*
 */
static int parse_equality_expression(struct parser *p)
{
    int lvalue = parse_relational_expression(p);

    while (accept(p, TOK_EQ) || accept(p, TOK_NE)) {
        parse_relational_expression(p);
        lvalue = 0;
    }
    return lvalue;
}

/*
 * logical-and-expression:
 *     equality-expression ('&&' equality-expression)*
 */
static int parse_logical_and_expression(struct parser *p)
{
    int lvalue = parse_equality_expression(p);

    while (accept(p, TOK_ANDAND)) {
        parse_equality_expression(p);
        lvalue = 0;
    }
    return lvalue;
}

/*
 * logical-or-expression:
 *     logical-and-expression ('||' logical-and-expression)*
 */
static int parse_logical_or_expression(struct parser *p)
{
    int lvalue = parse_logical_and_expression(p);

    while (accept(p, TOK_OROR)) {
        parse_logical_and_expression(p);
        lvalue = 0;
    }
    return lvalue;
}

/*
 * assignment-expression:
 *     logical-or-expression
 *     lvalue '=' assignment-expression
 */
static int parse_assignment_expression(struct parser *p)
{
    int lvalue = parse_logical_or_expression(p);

    if (p->tok.kind != TOK_ASSIGN)
        return lvalue;
    if (!lvalue)
        error(p, "lvalue required as left operand of assignment");
    advance(p);
    parse_assignment_expression(p);
    return 0;
}

/*
 * expression:
 *     assignment-expression
 */
static int parse_expression(struct parser *p)
{
    return parse_assignment_expression(p);
}

static struct node *parse_compound_statement(struct parser *p);

/*
 * statement:
 *     compound-statement
 *     ';'
 *     'if' '(' expression ')' statement ('else' statement)?
 *     'while' '(' expression ')' statement
 *     'do' statement 'while' '(' expression ')' ';'
 *     'for' '(' expression? ';' expression? ';' expression? ')' statement
 *     'break' ';'
 *     'continue' ';'
 *     'return' expression? ';'
 *     expression ';'
 */
static void parse_statement(struct parser *p)
{
    switch (p->tok.kind) {
    case TOK_LBRACE:
        parse_compound_statement(p);
        break;
    case TOK_SEMI:
        advance(p);
        break;
    case TOK_IF:
        advance(p);
        expect(p, TOK_LPAREN);
        parse_expression(p);
        expect(p, TOK_RPAREN);
        parse_statement(p);
        if (accept(p, TOK_ELSE))
            parse_statement(p);
        break;
    case TOK_WHILE:
        advance(p);
        expect(p, TOK_LPAREN);
        parse_expression(p);
        expect(p, TOK_RPAREN);
        parse_statement(p);
        break;
    case TOK_DO:
        advance(p);
        parse_statement(p);
        expect(p, TOK_WHILE);
        expect(p, TOK_LPAREN);
        parse_expression(p);
        expect(p, TOK_RPAREN);
        expect(p, TOK_SEMI);
        break;
    case TOK_FOR:
        advance(p);
        expect(p, TOK_LPAREN);
        if (p->tok.kind != TOK_SEMI)
            parse_expression(p);
        expect(p, TOK_SEMI);
        if (p->tok.kind != TOK_SEMI)
            parse_expression(p);
        expect(p, TOK_SEMI);
        if (p->tok.kind != TOK_RPAREN)
            parse_expression(p);
        expect(p, TOK_RPAREN);
        parse_statement(p);
        break;
    case TOK_BREAK:
    case TOK_CONTINUE:
        advance(p);
        expect(p, TOK_SEMI);
        break;
    case TOK_RETURN:
        advance(p);
        if (p->tok.kind != TOK_SEMI)
            parse_expression(p);
        expect(p, TOK_SEMI);
        break;
    default:
        parse_expression(p);
        expect(p, TOK_SEMI);
        break;
    }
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
static struct node *parse_compound_statement(struct parser *p)
{
    struct node *block;

    block = new_node(NODE_BLOCK);
    expect(p, TOK_LBRACE);
    while (is_type_specifier(p))
        parse_declaration(p);
    while (p->tok.kind != TOK_RBRACE && p->tok.kind != TOK_EOF) {
        if (is_type_specifier(p))
            error(p, "declarations must come before statements in C89");
        parse_statement(p);
    }
    expect(p, TOK_RBRACE);
    return block;
}

/*
 * parameter-declaration:
 *     type-specifier identifier?
 */
static struct node *parse_parameter_declaration(struct parser *p)
{
    struct node *param;

    param = new_node(NODE_PARAM);
    param->type = parse_type_specifier(p);
    if (p->tok.kind == TOK_IDENT) {
        param->tok = p->tok;
        advance(p);
    }
    return param;
}

/*
 * parameter-list:
 *     parameter-declaration (',' parameter-declaration)*
 *
 * "(void)" is a list with one unnamed parameter of type void.
 */
static struct node *parse_parameter_list(struct parser *p)
{
    struct node *first, *last;

    first = last = parse_parameter_declaration(p);
    while (accept(p, TOK_COMMA))
        last = last->next = parse_parameter_declaration(p);
    return first;
}

/*
 * external-declaration:
 *     type-specifier identifier ';'
 *     type-specifier identifier '(' parameter-list? ')' ';'
 *     type-specifier identifier '(' parameter-list? ')' compound-statement
 */
static struct node *parse_external_declaration(struct parser *p)
{
    struct node *decl;
    struct token type, name;

    type = parse_type_specifier(p);
    name = p->tok;
    expect(p, TOK_IDENT);
    if (accept(p, TOK_LPAREN)) {
        decl = new_node(NODE_FUNC);
        if (p->tok.kind != TOK_RPAREN)
            decl->lhs = parse_parameter_list(p);
        expect(p, TOK_RPAREN);
        if (!accept(p, TOK_SEMI))
            decl->rhs = parse_compound_statement(p);
    } else {
        decl = new_node(NODE_VAR);
        expect(p, TOK_SEMI);
    }
    decl->type = type;
    decl->tok = name;
    return decl;
}

/*
 * translation-unit:
 *     external-declaration* EOF
 */
static struct node *parse_translation_unit(struct parser *p)
{
    struct node *unit, *last;

    unit = new_node(NODE_UNIT);
    last = NULL;
    while (p->tok.kind != TOK_EOF) {
        if (last == NULL)
            last = unit->lhs = parse_external_declaration(p);
        else
            last = last->next = parse_external_declaration(p);
    }
    return unit;
}

struct node *parse(const char *filename, const char *src)
{
    struct parser p;

    scanner_init(&p.sc, filename, src);
    advance(&p);
    return parse_translation_unit(&p);
}
