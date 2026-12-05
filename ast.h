#ifndef AST_H
#define AST_H

#include "scanner.h"

/*
 * The syntax tree. One generic node struct serves every kind; a field is
 * added only when a step needs it (see ROADMAP.md). Nodes are never freed.
 *
 * A list hangs off a child pointer and is chained through next.
 * The child pointers are reused per kind:
 *
 *     unit    lhs: external declarations
 *     var     type, tok: the name
 *     func    type, tok: the name; lhs: parameters; rhs: block, or NULL for a prototype
 *     param   type, tok: the name, or len 0 if unnamed
 *     block   (its statements come in a later step)
 */

enum node_kind {
    NODE_BLOCK,
    NODE_FUNC,
    NODE_PARAM,
    NODE_UNIT,
    NODE_VAR
};

struct node {
    enum node_kind kind;
    struct token type;  /* type specifier */
    struct token tok;   /* name */
    struct node *lhs;
    struct node *rhs;
    struct node *next;  /* next node in the same list */
};

struct node *new_node(enum node_kind kind);
void dump_ast(const struct node *n);

#endif
