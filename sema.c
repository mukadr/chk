#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "alloc.h"
#include "ast.h"
#include "sema.h"

/*
 * The semantic phase walks the tree after parsing. The parser checks the
 * grammar only; this pass checks what C asks of a program beyond it, such as a
 * break outside a loop, or a name that nothing declares. See ROADMAP.md,
 * "Semantic phase".
 *
 * The walk reaches every expression: those in statements, and those in
 * declarations, which are initializers, enumerator values, bit-field widths
 * and the sizes of arrays in types.
 */
struct sema {
    int file_scope;     /* 1 outside any function body */
    int loops;          /* the loops around the statement being checked */
    int switches;       /* the switches around it */
    struct node *default_label;     /* the default of the innermost switch so far, or NULL */
    struct node **labels;           /* the labels of the function so far, in a list that grow keeps */
    size_t nlabels;
    struct node **gotos;            /* its gotos so far, linked to their labels once it has been read */
    size_t ngotos;
};

/* Report an error at token t and stop. */
static void error_at(struct token t, const char *fmt, ...)
{
    va_list ap;

    fprintf(stderr, "%s:%d:%d: error: ", t.file, t.line, t.col);
    va_start(ap, fmt);
    vfprintf(stderr, fmt, ap);
    va_end(ap);
    fprintf(stderr, "\n");
    exit(1);
}

static void check_statement(struct sema *s, struct node *n);
static void check_expression(struct sema *s, struct node *n);
static void check_declaration(struct sema *s, struct node *n);
static void check_param(struct sema *s, struct node *param);

/*
 * Has the name n declares linkage, so that declarations of it in different
 * scopes, or the same one, can mean one object or function (C99 6.2.2)? A
 * function has, and a variable at file scope, or declared extern in a block.
 * A typedef name, a parameter and an enumerator have none.
 */
static int has_linkage(const struct sema *s, const struct node *n)
{
    if (n->kind == NODE_FUNC)
        return 1;
    return n->kind == NODE_VAR && (s->file_scope || n->storage.kind == TOK_EXTERN);
}

/*
 * C99 6.7: a name with no linkage is declared once in a scope. A name with
 * linkage may be declared again, int x; int x;, as both mean one object; that
 * the types agree is for a later step.
 */
static void check_redeclaration(struct sema *s, struct node *n)
{
    if (n->redeclares != NULL && !(has_linkage(s, n) && has_linkage(s, n->redeclares))) {
        error_at(n->tok, "'%.*s' is declared twice in one scope: the first is on line %d", n->tok.len, n->tok.start,
            n->redeclares->tok.line);
    }
}

/* Each node of a list of expressions, such as a call's arguments. */
static void check_expressions(struct sema *s, struct node *list)
{
    for (; list != NULL; list = list->next)
        check_expression(s, list);
}

/*
 * The expressions inside a type: the size of an array, such as int a[n], and
 * the types of a function's parameters, with any body written in one,
 * void f(struct S { int a[N]; } *p). A struct's members are in its own node,
 * not in its type, and so is an enum's.
 */
static void check_type(struct sema *s, struct type *t)
{
    struct node *param;

    for (; t != NULL; t = t->base) {
        if (t->kind == TY_ARRAY && t->size != NULL)
            check_expression(s, t->size);
        if (t->kind == TY_FUNC) {
            for (param = t->params; param != NULL; param = param->next)
                check_param(s, param);
        }
    }
}

/* A param node: its name, once in its list, and its type, with any body written in it. An ellipsis has none. */
static void check_param(struct sema *s, struct node *param)
{
    if (param->kind != NODE_PARAM)
        return;
    check_redeclaration(s, param);
    if (param->def != NULL)
        check_declaration(s, param->def);
    check_type(s, param->type);
}

/*
 * An expression, and the expressions and types inside it. An initializer's
 * brace list is one too, with its designations, so that a designator's index,
 * [i] = 1, is reached.
 */
static void check_expression(struct sema *s, struct node *n)
{
    switch (n->kind) {
    case NODE_IDENT:
        /* C99 6.5.1: a name is an expression only if it is declared; C89 took an undeclared f() as a function */
        if (n->decl == NULL)
            error_at(n->tok, "'%.*s' undeclared", n->tok.len, n->tok.start);
        break;
    case NODE_NUMBER:
    case NODE_CHAR:
    case NODE_STRING:
        break;
    case NODE_TYPE:
    case NODE_CAST:
    case NODE_COMPOUND:
    case NODE_VA_ARG:
    case NODE_OFFSETOF:
        if (n->def != NULL)     /* sizeof (struct S { int a[N]; }) */
            check_declaration(s, n->def);
        check_type(s, n->type);
        if (n->lhs != NULL)
            check_expressions(s, n->lhs);
        break;
    case NODE_DESIGNATOR:
        if (n->lhs != NULL)     /* [i]; .x names a member, not an ordinary name */
            check_expression(s, n->lhs);
        break;
    case NODE_DESIGNATION:
        check_expressions(s, n->lhs);
        check_expression(s, n->rhs);
        break;
    case NODE_INIT:
    case NODE_CALL:
        check_expressions(s, n->lhs);
        check_expressions(s, n->rhs);
        break;
    default:
        /* an operator: unary, postfix, binary, assign, index, dot, arrow or cond */
        check_expression(s, n->lhs);
        if (n->rhs != NULL)
            check_expression(s, n->rhs);
        if (n->els != NULL)
            check_expression(s, n->els);
        break;
    }
}

/*
 * A declaration's node: var, func, typedef, or the body of a struct, union or
 * enum. A function's body is a statement, and is checked by check().
 */
static void check_declaration(struct sema *s, struct node *n)
{
    struct node *item;

    switch (n->kind) {
    case NODE_VAR:
        check_redeclaration(s, n);
        check_type(s, n->type);
        if (n->lhs != NULL)
            check_expression(s, n->lhs);
        break;
    case NODE_FUNC:
        check_redeclaration(s, n);
        check_type(s, n->type);
        for (item = n->lhs; item != NULL; item = item->next)
            check_param(s, item);
        break;
    case NODE_TYPEDEF:
        check_redeclaration(s, n);
        check_type(s, n->type);
        break;
    case NODE_STRUCT:
    case NODE_UNION:
        for (item = n->lhs; item != NULL; item = item->next)
            check_declaration(s, item);
        break;
    case NODE_FIELD:
        check_type(s, n->type);
        if (n->lhs != NULL)
            check_expression(s, n->lhs);
        break;
    case NODE_ENUM:
        for (item = n->lhs; item != NULL; item = item->next) {
            check_redeclaration(s, item);
            if (item->lhs != NULL)
                check_expression(s, item->lhs);
        }
        break;
    default:
        break;
    }
}

/*
 * The body of a loop: inside it, break and continue are for that loop.
 * The body of a switch counts in s->switches instead.
 */
static void check_loop_body(struct sema *s, struct node *body)
{
    s->loops++;
    check_statement(s, body);
    s->loops--;
}

/* Add node n to a list that grow keeps, of n so far. */
static struct node **add_node(struct node **list, size_t *len, struct node *n)
{
    if (may_be_full(*len))
        list = grow(list, (*len > 0 ? 2 * *len : 1) * sizeof(*list));
    list[(*len)++] = n;
    return list;
}

/* The function's label named by token t, or NULL if it has none so far. */
static struct node *find_label(struct sema *s, struct token t)
{
    size_t i;

    for (i = 0; i < s->nlabels; i++) {
        if (s->labels[i]->tok.len == t.len && memcmp(s->labels[i]->tok.start, t.start, t.len) == 0)
            return s->labels[i];
    }
    return NULL;
}

/*
 * A label, added to its function's labels. C99 6.8.1: labels have function
 * scope, so a name may label only one statement in a function, however deep
 * the two are, and whatever blocks they are in.
 */
static void check_label(struct sema *s, struct node *label)
{
    struct node *first;

    first = find_label(s, label->tok);
    if (first != NULL)
        error_at(label->tok, "label '%.*s' is defined twice in one function: the first is on line %d",
            label->tok.len, label->tok.start, first->tok.line);
    s->labels = add_node(s->labels, &s->nlabels, label);
}

/*
 * Link each goto of the function just read to its label. A goto may jump
 * forward, to a label further down, so this waits until every label is known.
 * C99 6.8.6.1: the label must be in the same function.
 */
static void link_gotos(struct sema *s)
{
    size_t i;
    struct node *g;

    for (i = 0; i < s->ngotos; i++) {
        g = s->gotos[i];
        g->decl = find_label(s, g->tok);
        if (g->decl == NULL)
            error_at(g->tok, "label '%.*s' is not defined in this function", g->tok.len, g->tok.start);
    }
}

/*
 * A statement, and the statements, declarations and expressions inside it.
 * A declaration has no statement inside it, and nor has an expression.
 */
static void check_statement(struct sema *s, struct node *n)
{
    struct node *item;
    struct node *outer_default;

    switch (n->kind) {
    case NODE_BLOCK:
        for (item = n->lhs; item != NULL; item = item->next)
            check_statement(s, item);
        break;
    case NODE_VAR:
    case NODE_FUNC:
    case NODE_TYPEDEF:
    case NODE_STRUCT:
    case NODE_UNION:
    case NODE_ENUM:
        check_declaration(s, n);
        break;
    case NODE_DECL:
        for (item = n->lhs; item != NULL; item = item->next)
            check_declaration(s, item);
        break;
    case NODE_EXPR:
        check_expression(s, n->lhs);
        break;
    case NODE_RETURN:
        if (n->lhs != NULL)
            check_expression(s, n->lhs);
        break;
    case NODE_IF:
        check_expression(s, n->lhs);
        check_statement(s, n->rhs);
        if (n->els != NULL)
            check_statement(s, n->els);
        break;
    case NODE_WHILE:
        check_expression(s, n->lhs);
        check_loop_body(s, n->rhs);
        break;
    case NODE_FOR:
        /* the header's three parts, each a declaration, an expression or empty */
        for (item = n->lhs; item != NULL; item = item->next)
            check_statement(s, item);
        check_loop_body(s, n->rhs);
        break;
    case NODE_DO:
        check_loop_body(s, n->lhs);
        check_expression(s, n->rhs);
        break;
    case NODE_SWITCH:
        check_expression(s, n->lhs);
        /* a switch inside it has defaults of its own */
        outer_default = s->default_label;
        s->default_label = NULL;
        s->switches++;
        check_statement(s, n->rhs);
        s->switches--;
        s->default_label = outer_default;
        break;
    case NODE_CASE:
        /* C99 6.8.4.2: a case label is in a switch's body, however deep */
        if (s->switches == 0)
            error_at(n->tok, "'case' outside a switch");
        check_expression(s, n->lhs);
        check_statement(s, n->rhs);
        break;
    case NODE_DEFAULT:
        if (s->switches == 0)
            error_at(n->tok, "'default' outside a switch");
        /* C99 6.8.4.2: at most one default in a switch */
        if (s->default_label != NULL)
            error_at(n->tok, "a second 'default' in one switch: the first is on line %d", s->default_label->tok.line);
        s->default_label = n;
        check_statement(s, n->lhs);
        break;
    case NODE_LABEL:
        check_label(s, n);
        check_statement(s, n->lhs);
        break;
    case NODE_GOTO:
        s->gotos = add_node(s->gotos, &s->ngotos, n);
        break;
    case NODE_BREAK:
        /* C99 6.8.6.3: break ends the innermost loop or switch */
        if (s->loops == 0 && s->switches == 0)
            error_at(n->tok, "'break' outside a loop or a switch");
        break;
    case NODE_CONTINUE:
        /* C99 6.8.6.2: continue goes to the end of the innermost loop's body; a switch has none */
        if (s->loops == 0)
            error_at(n->tok, "'continue' outside a loop");
        break;
    default:
        break;  /* empty: nothing inside */
    }
}

void check(struct node *unit)
{
    struct sema s;
    struct node *n;

    s.loops = 0;
    s.switches = 0;
    s.default_label = NULL;
    s.labels = NULL;
    s.gotos = NULL;
    for (n = unit->lhs; n != NULL; n = n->next) {
        s.file_scope = 1;
        check_declaration(&s, n);
        s.file_scope = 0;
        s.nlabels = 0;  /* each function has labels of its own */
        s.ngotos = 0;
        if (n->kind == NODE_FUNC && n->rhs != NULL) {
            check_statement(&s, n->rhs);
            link_gotos(&s);
        }
    }
    free(s.labels);
    free(s.gotos);
}
