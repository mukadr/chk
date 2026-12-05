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
 *     var     type, tok: the name; lhs: the initializer, or NULL
 *     func    type, tok: the name; lhs: parameters; rhs: block, or NULL for a prototype
 *     param   type, tok: the name, or len 0 if unnamed
 *     block   lhs: declarations, then statements
 *     empty   (the statement ';')
 *     expr    lhs: the expression (an expression statement)
 *     return  lhs: the value, or NULL
 *     break, continue
 *
 *     ident   tok: the name
 *     number  tok: the number
 *     unary   tok: the operator; lhs: the operand
 *     binary  tok: the operator; lhs, rhs: the operands
 *     assign  tok: '='; lhs: the target; rhs: the value
 *     call    lhs: the function; rhs: arguments
 */

enum node_kind {
    NODE_ASSIGN,
    NODE_BINARY,
    NODE_BLOCK,
    NODE_BREAK,
    NODE_CALL,
    NODE_CONTINUE,
    NODE_EMPTY,
    NODE_EXPR,
    NODE_FUNC,
    NODE_IDENT,
    NODE_NUMBER,
    NODE_PARAM,
    NODE_RETURN,
    NODE_UNARY,
    NODE_UNIT,
    NODE_VAR
};

struct node {
    enum node_kind kind;
    struct token type;  /* type specifier */
    struct token tok;   /* name, number or operator */
    struct node *lhs;
    struct node *rhs;
    struct node *next;  /* next node in the same list */
};

struct node *new_node(enum node_kind kind);
void dump_ast(const struct node *n);

#endif
