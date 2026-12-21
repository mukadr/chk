#include <stddef.h>
#include <stdio.h>
#include "alloc.h"
#include "ast.h"

/*
 * Does a node of this kind have the fields of struct node that only
 * declarations and the like use? Most nodes are expressions and statements,
 * which never do, so they are allocated without them.
 */
static int has_declaration_part(enum node_kind kind)
{
    switch (kind) {
    case NODE_VAR:
    case NODE_FUNC:
    case NODE_PARAM:
    case NODE_TYPEDEF:
    case NODE_FIELD:
    case NODE_ENUMERATOR:
    case NODE_STRUCT:
    case NODE_UNION:
    case NODE_ENUM:
    case NODE_TYPE:
    case NODE_ASM:
    case NODE_EMPTY:    /* ;, with GNU C's attributes, as __attribute__((fallthrough)); */
    case NODE_LABEL:    /* with GNU C's attributes, as the kernel's out: __maybe_unused */
        return 1;
    default:
        return 0;
    }
}

/* Allocate a zeroed node. chk parses one file and exits, so nodes are never freed. */
struct node *new_node(enum node_kind kind)
{
    struct node *n;

    n = alloc(has_declaration_part(kind) ? sizeof(*n) : offsetof(struct node, storage));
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

/*
 * v in decimal, into buf, which holds 22 characters: a minus sign and 20
 * digits, and the '\0'. A signed v with its top bit set is negative: a value
 * is kept in 64 bits, of which a signed one is the two's complement.
 */
void format_value(unsigned long long v, int is_signed, char *buf)
{
    if (is_signed && v >> 63 != 0)
        sprintf(buf, "-%llu", -v);
    else
        sprintf(buf, "%llu", v);
}

static const char *node_name(enum node_kind kind)
{
    switch (kind) {
    case NODE_ARROW:
        return "arrow";
    case NODE_ASM:
        return "asm";
    case NODE_ASM_CLOBBER:
        return "asm_clobber";
    case NODE_ASM_GOTO:
        return "asm_goto";
    case NODE_ASM_INPUT:
        return "asm_input";
    case NODE_ASM_OUTPUT:
        return "asm_output";
    case NODE_ASSIGN:
        return "assign";
    case NODE_ATTRIBUTE:
        return "attribute";
    case NODE_BINARY:
        return "binary";
    case NODE_BLOCK:
        return "block";
    case NODE_BREAK:
        return "break";
    case NODE_CALL:
        return "call";
    case NODE_CASE:
        return "case";
    case NODE_CAST:
        return "cast";
    case NODE_CHAR:
        return "char";
    case NODE_COMPOUND:
        return "compound";
    case NODE_CHOOSE_EXPR:
        return "choose_expr";
    case NODE_COMPUTED_GOTO:
        return "computed_goto";
    case NODE_COND:
        return "cond";
    case NODE_CONTINUE:
        return "continue";
    case NODE_DECL:
        return "decl";
    case NODE_DEFAULT:
        return "default";
    case NODE_DESIGNATION:
        return "designation";
    case NODE_DESIGNATOR:
        return "designator";
    case NODE_DOT:
        return "dot";
    case NODE_DO:
        return "do";
    case NODE_ELLIPSIS:
        return "ellipsis";
    case NODE_EMPTY:
        return "empty";
    case NODE_ENUM:
        return "enum";
    case NODE_ENUMERATOR:
        return "enumerator";
    case NODE_EXPR:
        return "expr";
    case NODE_FIELD:
        return "field";
    case NODE_FOR:
        return "for";
    case NODE_FUNC:
        return "func";
    case NODE_HAS_ATTRIBUTE:
        return "has_attribute";
    case NODE_GOTO:
        return "goto";
    case NODE_IDENT:
        return "ident";
    case NODE_IF:
        return "if";
    case NODE_INDEX:
        return "index";
    case NODE_INIT:
        return "init";
    case NODE_LABEL:
        return "label";
    case NODE_NUMBER:
        return "number";
    case NODE_OFFSETOF:
        return "offsetof";
    case NODE_TYPES_COMPATIBLE:
        return "types_compatible";
    case NODE_LABEL_ADDR:
        return "label_addr";
    case NODE_LABEL_DECL:
        return "label_decl";
    case NODE_GENERIC:
        return "generic";
    case NODE_GENERIC_ASSOC:
        return "generic_assoc";
    case NODE_PARAM:
        return "param";
    case NODE_POSTFIX:
        return "postfix";
    case NODE_RANGE:
        return "range";
    case NODE_RETURN:
        return "return";
    case NODE_STATIC_ASSERT:
        return "static_assert";
    case NODE_STMT_EXPR:
        return "stmt_expr";
    case NODE_STRING:
        return "string";
    case NODE_STRUCT:
        return "struct";
    case NODE_SWITCH:
        return "switch";
    case NODE_TYPE:
        return "type";
    case NODE_TYPEDEF:
        return "typedef";
    case NODE_UNARY:
        return "unary";
    case NODE_UNION:
        return "union";
    case NODE_UNIT:
        return "unit";
    case NODE_VA_ARG:
        return "va_arg";
    case NODE_VAR:
        return "var";
    case NODE_WHILE:
        return "while";
    }
    return "?";
}

static void print_expr(const struct node *n);
static void print_declarator(const struct type *t, struct token name);

/* Is n a single token, or adjacent strings? Those never need parentheses. */
static int is_primary(const struct node *n)
{
    return n->kind == NODE_IDENT || n->kind == NODE_NUMBER || n->kind == NODE_CHAR || n->kind == NODE_STRING;
}

/*
 * An operand of an operator, in parentheses unless it is a single token. So
 * the printed expression shows how the tree groups: 2 * 3 + 1 prints as
 * (2 * 3) + 1.
 */
static void print_operand(const struct node *n)
{
    if (is_primary(n)) {
        print_expr(n);
    } else {
        printf("(");
        print_expr(n);
        printf(")");
    }
}

/* Where a comma separates things, a comma operator needs parentheses. */
static void print_no_comma(const struct node *n)
{
    if (n->kind == NODE_BINARY && n->tok.kind == TOK_COMMA)
        print_operand(n);
    else
        print_expr(n);
}

/* A type with no name, as in a cast or sizeof (int *). */
static void print_type_name(const struct type *t)
{
    struct token none;

    none.len = 0;
    none.start = "";
    print_declarator(t, none);
}

/* Print an expression back as C, on one line. The dump uses it for array sizes. */
static void print_expr(const struct node *n)
{
    const struct node *arg;

    switch (n->kind) {
    case NODE_STRING:
        if (n->lhs == NULL) {
            printf("%.*s", n->tok.len, n->tok.start);
            break;
        }
        for (arg = n->lhs; arg != NULL; arg = arg->next)
            printf(arg == n->lhs ? "%.*s" : " %.*s", arg->tok.len, arg->tok.start);
        break;
    case NODE_UNARY:
        printf("%.*s", n->tok.len, n->tok.start);
        if (n->tok.kind != TOK_SIZEOF && n->tok.kind != TOK_ALIGNOF) {
            print_operand(n->lhs);
        } else if (n->lhs->kind == NODE_TYPE) {
            printf(" (");
            print_type_name(n->lhs->type);
            printf(")");
        } else {
            printf(" ");
            print_operand(n->lhs);
        }
        break;
    case NODE_POSTFIX:
        print_operand(n->lhs);
        printf("%.*s", n->tok.len, n->tok.start);
        break;
    case NODE_BINARY:
    case NODE_ASSIGN:
        print_operand(n->lhs);
        printf(n->tok.kind == TOK_COMMA ? "%.*s " : " %.*s ", n->tok.len, n->tok.start);
        print_operand(n->rhs);
        break;
    case NODE_COND:
        print_operand(n->lhs);
        if (n->rhs != NULL) {
            printf(" ? ");
            print_operand(n->rhs);
            printf(" : ");
        } else {
            printf(" ?: ");
        }
        print_operand(n->els);
        break;
    case NODE_CAST:
        printf("(");
        print_type_name(n->type);
        printf(") ");
        print_operand(n->lhs);
        break;
    case NODE_OFFSETOF:
        printf("__builtin_offsetof(");
        print_type_name(n->type);
        printf(", %.*s", n->lhs->tok.len, n->lhs->tok.start);
        for (arg = n->lhs->next; arg != NULL; arg = arg->next)
            print_expr(arg);
        printf(")");
        break;
    case NODE_GENERIC:
        printf("_Generic(");
        print_no_comma(n->lhs);
        for (arg = n->rhs; arg != NULL; arg = arg->next) {
            printf(", ");
            if (arg->lhs != NULL)
                print_type_name(arg->lhs->type);
            else
                printf("default");
            printf(": ");
            print_no_comma(arg->rhs);
        }
        printf(")");
        break;
    case NODE_TYPES_COMPATIBLE:
        printf("__builtin_types_compatible_p(");
        print_type_name(n->lhs->type);
        printf(", ");
        print_type_name(n->rhs->type);
        printf(")");
        break;
    case NODE_VA_ARG:
        printf("__builtin_va_arg(");
        print_no_comma(n->lhs);
        printf(", ");
        print_type_name(n->type);
        printf(")");
        break;
    case NODE_COMPOUND:
        printf("(");
        print_type_name(n->type);
        printf(") ");
        print_expr(n->lhs);
        break;
    case NODE_INIT:
        printf("{ ");
        for (arg = n->lhs; arg != NULL; arg = arg->next) {
            if (arg != n->lhs)
                printf(", ");
            print_no_comma(arg);
        }
        printf(" }");
        break;
    case NODE_DESIGNATION:
        for (arg = n->lhs; arg != NULL; arg = arg->next)
            print_expr(arg);
        printf(" = ");
        print_no_comma(n->rhs);
        break;
    case NODE_DESIGNATOR:
        if (n->lhs == NULL) {
            printf(".%.*s", n->tok.len, n->tok.start);
        } else {
            printf("[");
            print_expr(n->lhs);
            printf("]");
        }
        break;
    case NODE_DOT:
    case NODE_ARROW:
        print_operand(n->lhs);
        printf(n->kind == NODE_DOT ? ".%.*s" : "->%.*s", n->tok.len, n->tok.start);
        break;
    case NODE_INDEX:
        print_operand(n->lhs);
        printf("[");
        print_expr(n->rhs);
        printf("]");
        break;
    case NODE_CALL:
        print_operand(n->lhs);
        printf("(");
        for (arg = n->rhs; arg != NULL; arg = arg->next) {
            if (arg != n->rhs)
                printf(", ");
            print_no_comma(arg);
        }
        printf(")");
        break;
    default:
        printf("%.*s", n->tok.len, n->tok.start);
        break;
    }
}

/*
 * The qualifiers of a type, separated by a space, in a fixed order whatever the
 * source's: "const volatile restrict". Returns whether it printed any.
 */
static int print_quals(int quals)
{
    const char *sep = "";

    if (quals & Q_CONST) {
        printf("%sconst", sep);
        sep = " ";
    }
    if (quals & Q_VOLATILE) {
        printf("%svolatile", sep);
        sep = " ";
    }
    if (quals & Q_RESTRICT) {
        printf("%srestrict", sep);
        sep = " ";
    }
    if (quals & Q_SEG_GS) {
        printf("%s__seg_gs", sep);
        sep = " ";
    }
    if (quals & Q_SEG_FS)
        printf("%s__seg_fs", sep);
    return quals != 0;
}

/*
 * Print the attribute nodes attrs as GNU C writes them, __attribute__((a,
 * b(1))), if there are any; return 1 if it printed something.
 */
static int print_attributes(const struct node *attrs)
{
    const struct node *a, *arg;

    if (attrs == NULL)
        return 0;
    printf("__attribute__((");
    for (a = attrs; a != NULL; a = a->next) {
        if (a != attrs)
            printf(", ");
        printf("%.*s", a->tok.len, a->tok.start);
        if (a->lhs == NULL)
            continue;
        printf("(");
        for (arg = a->lhs; arg != NULL; arg = arg->next) {
            if (arg != a->lhs)
                printf(", ");
            print_no_comma(arg);
        }
        printf(")");
    }
    printf("))");
    return 1;
}

/* Print the string node n as written: its pieces, if it has several. */
static void print_string(const struct node *n)
{
    const struct node *piece;

    if (n->lhs == NULL) {
        printf("%.*s", n->tok.len, n->tok.start);
        return;
    }
    for (piece = n->lhs; piece != NULL; piece = piece->next)
        printf("%s%.*s", piece != n->lhs ? " " : "", piece->tok.len, piece->tok.start);
}

/* Is t built from another type: a pointer, an array or a function? */
static int is_derived(const struct type *t)
{
    return t->kind == TY_PTR || t->kind == TY_ARRAY || t->kind == TY_FUNC;
}

/* The basic type at the bottom of a chain of derived types. */
static const struct type *basic_of(const struct type *t)
{
    while (is_derived(t))
        t = t->base;
    return t;
}

/* A pointer to an array or function needs parentheses: int (*p)[3]. */
static int needs_parens(const struct type *t)
{
    return t->kind == TY_PTR && (t->base->kind == TY_ARRAY || t->base->kind == TY_FUNC);
}

/*
 * C spells a declarator inside out: the derivation nearest the basic type is
 * written farthest from the name. The part before the name (stars with their
 * qualifiers, and a '(' where a pointer points to an array or function) comes
 * from the bottom of the chain up; the part after it (sizes, parameters, and
 * the ')') from the top down.
 *
 * print_prefix returns whether it ended with a qualifier, a word that needs a
 * space before what comes next: char *const *p, not char *const*p.
 */
static int print_prefix(const struct type *t)
{
    int word;

    if (!is_derived(t))
        return 0;
    word = print_prefix(t->base);
    if (t->kind != TY_PTR)
        return word;
    if (word)
        printf(" ");
    if (needs_parens(t))
        printf("(");
    printf("*");
    word = print_quals(t->quals);
    if (t->attrs != NULL && word)
        printf(" ");
    return print_attributes(t->attrs) || word;
}

static void print_suffix(const struct type *t)
{
    const struct node *param;

    if (!is_derived(t))
        return;
    if (needs_parens(t))
        printf(")");
    if (t->kind == TY_ARRAY) {
        printf("[");
        if (t->array_static)
            printf("static ");
        if (print_quals(t->array_quals) && (t->size != NULL || t->array_star))
            printf(" ");
        if (t->array_star)
            printf("*");
        if (t->size != NULL)
            print_no_comma(t->size);
        printf("]");
    } else if (t->kind == TY_FUNC) {
        printf("(");
        for (param = t->params; param != NULL; param = param->next) {
            if (param != t->params)
                printf(", ");
            if (param->kind == NODE_ELLIPSIS) {     /* which has no storage class */
                printf("...");
                continue;
            }
            if (param->storage.len > 0)
                printf("%.*s ", param->storage.len, param->storage.start);
            if (param->is_inline)
                printf("inline ");
            print_declarator(param->type, param->tok);
        }
        printf(")");
    }
    print_suffix(t->base);
}

/*
 * Print a type and a name the way C declares them: int x, int **pp, int *a[3],
 * int (*p)[3], const int c, char *const p, and int * for an unnamed parameter.
 */
static void print_declarator(const struct type *t, struct token name)
{
    if (print_quals(basic_of(t)->quals))
        printf(" ");
    if (basic_of(t)->kind == TY_TYPEOF && basic_of(t)->auto_type) {     /* only with --parse-only */
        printf("__auto_type");
    } else if (basic_of(t)->kind == TY_TYPEOF) {    /* only with --parse-only: the semantic phase fills it in */
        printf("%s(", basic_of(t)->unqual ? "__typeof_unqual__" : "typeof");
        print_expr(basic_of(t)->expr);
        printf(")");
    } else {
        printf("%s", type_name(basic_of(t)));
    }
    if (is_tagged(basic_of(t)) && basic_of(t)->tag.len > 0)
        printf(" %.*s", basic_of(t)->tag.len, basic_of(t)->tag.start);
    else if (is_tagged(basic_of(t)))
        printf(" (anonymous)");
    if (is_tagged(basic_of(t)) && basic_of(t)->decl != NULL)    /* where its tag is: see "Tag design" */
        printf("@%d:%d", basic_of(t)->decl->tok.line, basic_of(t)->decl->tok.col);
    if (t != basic_of(t) || name.len > 0)
        printf(" ");
    if (print_prefix(t) && name.len > 0)
        printf(" ");
    printf("%.*s", name.len, name.start);
    print_suffix(t);
}

static void dump_node(const struct node *n, int depth);

/* Dump every node of a list chained through next, all at the same depth. */
static void dump_list(const struct node *n, int depth)
{
    for (; n != NULL; n = n->next)
        dump_node(n, depth);
}

/*
 * Does n keep a token in tok only for errors, its keyword or the ( of a call
 * and the [ of an index? The dump doesn't print it: its kind says it already.
 */
static int keeps_keyword(const struct node *n)
{
    return n->kind == NODE_BREAK || n->kind == NODE_CONTINUE || n->kind == NODE_CASE || n->kind == NODE_DEFAULT ||
        n->kind == NODE_CALL || n->kind == NODE_INDEX || n->kind == NODE_CAST || n->kind == NODE_COMPOUND ||
        n->kind == NODE_VA_ARG || n->kind == NODE_OFFSETOF || n->kind == NODE_COND || n->kind == NODE_RETURN ||
        n->kind == NODE_INIT || n->kind == NODE_STATIC_ASSERT || n->kind == NODE_ASM ||
        n->kind == NODE_RANGE || n->kind == NODE_STMT_EXPR || n->kind == NODE_TYPES_COMPATIBLE ||
        n->kind == NODE_GENERIC || n->kind == NODE_GENERIC_ASSOC;
}

/*
 * Print one node per line: its kind, then its type and name if it has them,
 * and for a name, the kind of node that declares it and where. Its children
 * follow, indented by 2 more spaces than itself.
 */
static void dump_node(const struct node *n, int depth)
{
    struct token name = n->tok;
    char value[22];
    int has_else = n->kind == NODE_IF || n->kind == NODE_COND || n->kind == NODE_CHOOSE_EXPR;
    int full = has_declaration_part(n->kind);   /* only then has it storage, attrs and the like */

    if (keeps_keyword(n))       /* a cast's '(' is no name for its type, nor va_arg's keyword */
        name.len = 0;
    printf("%*s%s", depth * 2, "", node_name(n->kind));
    if (full && n->storage.len > 0)
        printf(" %.*s", n->storage.len, n->storage.start);
    if (full && n->is_inline)
        printf(" inline");
    if (full && n->asm_quals & ASM_VOLATILE)
        printf(" volatile");
    if (full && n->asm_quals & ASM_INLINE)
        printf(" inline");
    if (full && n->asm_quals & ASM_GOTO)
        printf(" goto");
    if (n->kind == NODE_GENERIC_ASSOC && n->lhs == NULL)
        printf(" default");
    if ((n->kind == NODE_ASM_OUTPUT || n->kind == NODE_ASM_INPUT) && n->tok.len > 0) {
        printf(" [%.*s]", n->tok.len, n->tok.start);
        name.len = 0;
    }
    if (n->type != NULL) {
        printf(" ");
        print_declarator(n->type, name);
    } else if (name.len > 0) {
        printf(" %.*s", name.len, name.start);
    }
    if (full && n->has_body && n->lhs == NULL)  /* struct S {}, which GNU C allows */
        printf(" {}");
    if (full && n->pack != 0)
        printf(" pack(%d)", n->pack);
    if (full && n->asm_label != NULL) {
        printf(" asm(");
        print_string(n->asm_label);
        printf(")");
    }
    if (n->kind == NODE_ENUMERATOR && n->value_known) {     /* an int, or in GNU C of its type */
        format_value(n->value, n->type == NULL || n->type->kind == TY_INT || n->type->kind == TY_LONG ||
            n->type->kind == TY_LLONG, value);
        printf(" = %s", value);
    }
    if (n->decl != NULL && n->decl->tok.line == 0)    /* declared before any file */
        printf(" -> %s built-in", node_name(n->decl->kind));
    else if (n->decl != NULL)
        printf(" -> %s %d:%d", node_name(n->decl->kind), n->decl->tok.line, n->decl->tok.col);
    if (n->etype != NULL) {     /* an expression's type */
        printf(" : ");
        print_type_name(n->etype);
    }
    printf("\n");
    if (!has_else && n->def != NULL)     /* a body written in its type, before what uses it */
        dump_node(n->def, depth + 1);
    if (full)
        dump_list(n->attrs, depth + 1);
    dump_list(n->lhs, depth + 1);
    dump_list(n->rhs, depth + 1);
    if (has_else)
        dump_list(n->els, depth + 1);
}

void dump_ast(const struct node *n)
{
    dump_node(n, 0);
}
