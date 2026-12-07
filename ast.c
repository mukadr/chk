#include <stdio.h>
#include <stdlib.h>
#include "ast.h"

/* Allocate a zeroed node. chk parses one file and exits, so nodes are never freed. */
struct node *new_node(enum node_kind kind)
{
    struct node *n;

    n = calloc(1, sizeof(*n));
    if (n == NULL) {
        fprintf(stderr, "chk: out of memory\n");
        exit(1);
    }
    n->kind = kind;
    return n;
}

/* Make a node that is just a token: a name or a constant. */
struct node *new_leaf(enum node_kind kind, struct token tok)
{
    struct node *n;

    n = new_node(kind);
    n->tok = tok;
    return n;
}

/* Make a node for an operator: op is the operator token, lhs and rhs its operands. */
struct node *new_op(enum node_kind kind, struct token op, struct node *lhs, struct node *rhs)
{
    struct node *n;

    n = new_node(kind);
    n->tok = op;
    n->lhs = lhs;
    n->rhs = rhs;
    return n;
}

static const char *node_name(enum node_kind kind)
{
    switch (kind) {
    case NODE_ASSIGN:
        return "assign";
    case NODE_BINARY:
        return "binary";
    case NODE_BLOCK:
        return "block";
    case NODE_BREAK:
        return "break";
    case NODE_CALL:
        return "call";
    case NODE_CAST:
        return "cast";
    case NODE_CHAR:
        return "char";
    case NODE_COND:
        return "cond";
    case NODE_CONTINUE:
        return "continue";
    case NODE_DO:
        return "do";
    case NODE_EMPTY:
        return "empty";
    case NODE_EXPR:
        return "expr";
    case NODE_FOR:
        return "for";
    case NODE_FUNC:
        return "func";
    case NODE_IDENT:
        return "ident";
    case NODE_IF:
        return "if";
    case NODE_NUMBER:
        return "number";
    case NODE_PARAM:
        return "param";
    case NODE_POSTFIX:
        return "postfix";
    case NODE_RETURN:
        return "return";
    case NODE_STRING:
        return "string";
    case NODE_TYPE:
        return "type";
    case NODE_TYPEDEF:
        return "typedef";
    case NODE_UNARY:
        return "unary";
    case NODE_UNIT:
        return "unit";
    case NODE_VAR:
        return "var";
    case NODE_WHILE:
        return "while";
    }
    return "?";
}

/*
 * Print a type and a name the way C declares them, the stars next to the name:
 * int x, int **pp, and int * for an unnamed parameter.
 */
static void dump_declarator(const struct type *t, struct token name)
{
    int stars = 0;

    for (; t->kind == TY_PTR; t = t->base)
        stars++;
    printf(" %s", type_name(t));
    if (stars > 0 || name.len > 0)
        printf(" ");
    for (; stars > 0; stars--)
        printf("*");
    printf("%.*s", name.len, name.start);
}

static void dump_node(const struct node *n, int depth);

/* Dump every node of a list chained through next, all at the same depth. */
static void dump_list(const struct node *n, int depth)
{
    for (; n != NULL; n = n->next)
        dump_node(n, depth);
}

/*
 * Print one node per line: its kind, then its type and name if it has them.
 * Its children follow, indented by 2 more spaces than itself.
 */
static void dump_node(const struct node *n, int depth)
{
    printf("%*s%s", depth * 2, "", node_name(n->kind));
    if (n->type != NULL)
        dump_declarator(n->type, n->tok);
    else if (n->tok.len > 0)
        printf(" %.*s", n->tok.len, n->tok.start);
    printf("\n");
    dump_list(n->lhs, depth + 1);
    dump_list(n->rhs, depth + 1);
    dump_list(n->els, depth + 1);
}

void dump_ast(const struct node *n)
{
    dump_node(n, 0);
}
