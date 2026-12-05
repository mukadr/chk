#ifndef AST_H
#define AST_H

/*
 * The syntax tree. One generic node struct serves every kind; a field is
 * added only when a step needs it (see ROADMAP.md). Nodes are never freed.
 */

enum node_kind {
    NODE_UNIT
};

struct node {
    enum node_kind kind;
};

struct node *new_node(enum node_kind kind);
void dump_ast(const struct node *n);

#endif
