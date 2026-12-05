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

static const char *node_name(enum node_kind kind)
{
    switch (kind) {
    case NODE_UNIT:
        return "unit";
    }
    return "?";
}

/* Print one node per line, its children indented by 2 more spaces than itself. */
static void dump_node(const struct node *n, int depth)
{
    printf("%*s%s\n", depth * 2, "", node_name(n->kind));
}

void dump_ast(const struct node *n)
{
    dump_node(n, 0);
}
