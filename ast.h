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
 *     if      lhs: the condition; rhs: the then branch; els: the else branch, or NULL
 *     while   lhs: the condition; rhs: the body
 *     do      lhs: the body; rhs: the condition (source order)
 *     for     lhs: init, condition, step, each an expr or empty node; rhs: the body
 *
 *     ident   tok: the name
 *     number  tok: the number, as written
 *     char    tok: the character constant, as written, quotes included
 *     string  tok: the string literal, as written, quotes included;
 *             or, for adjacent literals, no tok and lhs: the pieces, each a string
 *     unary   tok: the operator; lhs: the operand
 *     postfix tok: '++' or '--'; lhs: the operand
 *     binary  tok: the operator; lhs, rhs: the operands
 *     assign  tok: '=' or a compound operator such as '+='; lhs: the target; rhs: the value
 *     call    lhs: the function; rhs: arguments
 *     cond    lhs: the condition; rhs: the "then" value; els: the "else" value
 */

/*
 * The type of a var, func or param. TY_NONE is 0, so a node that has no type
 * (calloc zeroes it) is dumped without one. char, signed char and unsigned char
 * are three different types in C.
 */
enum type_kind {
    TY_NONE,
    TY_VOID,
    TY_CHAR,
    TY_SCHAR,
    TY_UCHAR,
    TY_SHORT,
    TY_USHORT,
    TY_INT,
    TY_UINT,
    TY_LONG,
    TY_ULONG
};

enum node_kind {
    NODE_ASSIGN,
    NODE_BINARY,
    NODE_BLOCK,
    NODE_BREAK,
    NODE_CALL,
    NODE_CHAR,
    NODE_COND,
    NODE_CONTINUE,
    NODE_DO,
    NODE_EMPTY,
    NODE_EXPR,
    NODE_FOR,
    NODE_FUNC,
    NODE_IDENT,
    NODE_IF,
    NODE_NUMBER,
    NODE_PARAM,
    NODE_POSTFIX,
    NODE_RETURN,
    NODE_STRING,
    NODE_UNARY,
    NODE_UNIT,
    NODE_VAR,
    NODE_WHILE
};

struct node {
    enum node_kind kind;
    enum type_kind type;
    struct token tok;   /* name, number or operator */
    struct node *lhs;
    struct node *rhs;
    struct node *els;
    struct node *next;  /* next node in the same list */
};

struct node *new_node(enum node_kind kind);
struct node *new_leaf(enum node_kind kind, struct token tok);
struct node *new_op(enum node_kind kind, struct token op, struct node *lhs, struct node *rhs);
void dump_ast(const struct node *n);

#endif
