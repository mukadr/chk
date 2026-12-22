#include <ctype.h>
#include <limits.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <stddef.h>
#include <string.h>
#include "alloc.h"
#include "ast.h"
#include "chk.h"
#include "error.h"
#include "options.h"
#include "sema.h"
#include "target.h"
#include "type.h"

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

/*
 * What an inline definition of external linkage can't have (C99 6.7.4p3), in
 * the body of the function: whether it is one is known at the file's end, as a
 * later declaration with no inline makes it an external definition.
 */
struct inline_use {
    struct node *function;  /* the definition whose body has it */
    struct node *at;        /* a modifiable static object it defines, or a name of internal linkage */
};

/* A case label of a switch, and its value in the type of the controlling expression. */
struct case_value {
    unsigned long long value;
    unsigned long long high;        /* the range's high end, or value for one value */
    const struct node *label;
};

struct sema {
    const struct target *target;    /* whose sizes decide some types */
    int gnu;            /* GNU C, which relaxes some rules: see ROADMAP.md, "Linux kernel design" */
    int file_scope;     /* 1 outside any function body */
    struct node *function;  /* the function whose body is being checked, or NULL */
    int loops;          /* the loops around the statement being checked */
    int switches;       /* the switches around it */
    struct node *default_label;     /* the default of the innermost switch so far, or NULL */
    const struct type *switch_type; /* the type its cases are converted to, or NULL if not an integer one */
    struct case_value *cases;       /* the values of its cases so far, in a list that grow keeps */
    size_t ncases;
    int unevaluated;    /* above 0 in an operand of a constant that is not evaluated, as in 0 && x */
    int quiet;          /* above 0 while a value is evaluated only to learn whether it is a constant */
    int array_size;     /* above 0 while an array size is evaluated, for GNU C: see unevaluated_allowed */
    struct node **failed_nodes;     /* the expressions of types, a typeof's or an array's size, with an error */
    size_t nfailed_nodes;
    int failed;         /* 1 once a value C doesn't allow has been met quietly: see evaluate_quietly */
    int constant_init;  /* 1 while the initializer of an object of static storage duration is checked */
    struct node **labels;           /* the labels of the function so far, in a list that grow keeps */
    size_t nlabels;
    struct node **undeclared;       /* the names used so far in the function that nothing declares, each once */
    size_t nundeclared;
    struct node **gotos;            /* its gotos so far, linked to their labels once it has been read */
    size_t ngotos;
    struct node **local_labels;     /* GNU C: the label_decl nodes in scope, innermost last */
    size_t nlocal_labels;
    size_t block_labels;            /* where those of the innermost block start in local_labels */
    struct node **tentative;        /* objects at file scope whose type is incomplete so far */
    size_t ntentative;
    struct node **members;          /* the named members of the struct being checked: see check_members */
    size_t nmembers;
    struct node **linked;           /* the first declaration with linkage of each name so far, by the name's number */
    int nlinked;                    /* the numbers linked has room for */
    struct inline_use *inline_uses; /* in the bodies of inline functions, to tell at the file's end */
    size_t ninline_uses;
};

/* Report an error at token t, and go on. Returns 0, for a check to return: what it checked isn't valid. */
static int error_at(struct token t, const char *fmt, ...)
{
    va_list ap;

    va_start(ap, fmt);
    report_error(t.file, t.line, t.col, fmt, ap);
    va_end(ap);
    return 0;
}

/* Report an error at token t, in an expression, which so has no type. Returns NULL, for its type. */
static struct type *no_type(struct token t, const char *fmt, ...)
{
    va_list ap;

    va_start(ap, fmt);
    report_error(t.file, t.line, t.col, fmt, ap);
    va_end(ap);
    return NULL;
}

/*
 * The type of the declaration or type name n has an error, which has been
 * reported: make it the error type, so that no use of n is an error for what
 * its type is. A typedef's own type changes in place, as the parser has given
 * it to every use of the name; not a basic or a tagged one, which is others' too.
 */
static void fail_type(struct node *n)
{
    if (n->kind == NODE_TYPEDEF && n->type->base != NULL)
        *n->type = *type_error();
    else
        n->type = type_error();
}

static int is_error(const struct type *t)
{
    return t->kind == TY_ERROR;
}

/* Is t the error type, or one built on it, such as a pointer to it? An expression of such a type gets no type. */
static int has_error(const struct type *t)
{
    for (; t != NULL; t = t->base) {
        if (is_error(t))
            return 1;
    }
    return 0;
}

/* Add node n to a list that grow keeps, of n so far. */
static struct node **add_node(struct node **list, size_t *len, struct node *n)
{
    if (may_be_full(*len))
        list = grow(list, (*len > 0 ? 2 * *len : 1) * sizeof(*list));
    list[(*len)++] = n;
    return list;
}

/*
 * Has the expression n of a type been checked, and had an error? A type may be
 * copied, for its qualifiers, and its expression then met again.
 */
static int has_failed(const struct sema *s, const struct node *n)
{
    size_t i;

    for (i = 0; i < s->nfailed_nodes; i++) {
        if (s->failed_nodes[i] == n)
            return 1;
    }
    return 0;
}

static void check_statement(struct sema *s, struct node *n);
static void check_expression(struct sema *s, struct node *n);
static void check_declaration(struct sema *s, struct node *n);
static void check_param(struct sema *s, struct node *param);
static struct type *statement_expression_type(struct sema *s, struct node *n);
static struct type *converted(struct type *t);
static int is_variably_modified(struct sema *s, const struct type *t);
static void note_goto(struct sema *s, struct node *g);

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

static int compatible(struct type *a, struct type *b);

/*
 * The type of a parameter as the function sees it (C99 6.7.5.3): an array is
 * a pointer to its element, and a function a pointer to the function.
 */
static struct type *adjusted(struct type *t)
{
    if (t->kind == TY_ARRAY)    /* int a[const 3] is int *const a */
        return qualified(pointer_to(t->base), t->array_quals);
    if (t->kind == TY_FUNC)
        return pointer_to(t);
    return t;
}

/* t without its own qualifiers: a copy, as a type may be shared. What t points to keeps its own. */
static struct type *unqualified(struct type *t)
{
    struct type *u;

    if (t->quals == 0)
        return t;
    u = alloc(sizeof(*u));
    *u = *t;
    u->quals = 0;
    return u;
}

/*
 * Does a call with no prototype change an argument of type t, as the default
 * argument promotions do (C99 6.5.2.2)? _Bool, char and short become int or
 * unsigned int, and float double. On every target chk has, int is wider than
 * short, so which of the two doesn't matter here: either is another type.
 */
static int is_promoted(const struct type *t)
{
    switch (t->kind) {
    case TY_BOOL:
    case TY_CHAR:
    case TY_SCHAR:
    case TY_UCHAR:
    case TY_SHORT:
    case TY_USHORT:
    case TY_FLOAT:
        return 1;
    default:
        return 0;
    }
}

/*
 * Can a function with prototype params also be declared with (), no
 * prototype (C99 6.7.5.3)? A call through () promotes its arguments, so each
 * parameter must have a type the promotions keep, and the prototype may have no
 * ...: int f(); int f(int); agree, int f(); int f(char); don't.
 */
static int agrees_with_no_prototype(struct node *params)
{
    for (; params != NULL; params = params->next) {
        if (params->kind != NODE_PARAM || is_promoted(params->type))
            return 0;
    }
    return 1;
}

/*
 * Are a function's parameters, a and b, compatible (C99 6.7.5.3)? NULL is (),
 * no prototype: two of those agree, and one agrees with a prototype as
 * agrees_with_no_prototype says. Two prototypes need as many parameters and
 * the same ..., and each pair, once adjusted, compatible whatever qualifiers
 * the parameter itself has: int f(int a[]) and int f(int *const b) agree.
 * (void) is one void parameter, which only another (void) matches, and which
 * agrees with ().
 */
static int compatible_params(struct node *a, struct node *b)
{
    if (a == NULL && b == NULL)
        return 1;
    if (a == NULL || b == NULL)
        return agrees_with_no_prototype(a != NULL ? a : b);
    for (; a != NULL && b != NULL; a = a->next, b = b->next) {
        if (a->kind != b->kind)     /* a parameter against the ellipsis */
            return 0;
        if (a->kind == NODE_PARAM && !compatible(unqualified(adjusted(a->type)), unqualified(adjusted(b->type))))
            return 0;
    }
    return a == NULL && b == NULL;
}

/*
 * The integer type of the enum t (C99 6.7.2.2), as GCC has it: unsigned int,
 * or int if one of its values is negative; in GNU C, a wider one if its
 * values need it. See check_enumerators.
 */
static enum type_kind enum_integer(const struct type *t)
{
    return t->decl->enum_integer != TY_VOID ? (enum type_kind)t->decl->enum_integer : TY_UINT;
}

/*
 * Are types a and b compatible, so that two declarations of one thing may
 * have them (C99 6.2.7)? Typedef names are resolved already. See ROADMAP.md,
 * "Type compatibility design".
 */
static int compatible(struct type *a, struct type *b)
{
    if (a == b || is_error(a) || is_error(b))
        return 1;
    if (a->quals != b->quals)
        return 0;
    /* an enum is compatible with its integer type (C99 6.7.2.2) */
    if (a->kind == TY_ENUM && b->kind == enum_integer(a))
        return 1;
    if (b->kind == TY_ENUM && a->kind == enum_integer(b))
        return 1;
    if (a->kind != b->kind)
        return 0;
    switch (a->kind) {
    case TY_PTR:
        return compatible(a->base, b->base);
    case TY_ARRAY:      /* two sizes whose values are known must be the same */
        if (a->size != NULL && b->size != NULL && a->size->value_known && b->size->value_known &&
            a->size->value != b->size->value)
            return 0;
        return compatible(a->base, b->base);
    case TY_FUNC:
        return compatible(a->base, b->base) && compatible_params(a->params, b->params);
    case TY_STRUCT:
    case TY_UNION:
    case TY_ENUM:
        return a->decl == b->decl;
    default:
        return 1;       /* a basic type: the same kind is the same type */
    }
}

static int identical(const struct type *a, const struct type *b);

/* Are a function's parameters, a and b, the same: both (), or prototypes whose parameters are identical? */
static int identical_params(const struct node *a, const struct node *b)
{
    for (; a != NULL && b != NULL; a = a->next, b = b->next) {
        if (a->kind != b->kind)     /* a parameter against the ellipsis */
            return 0;
        if (a->kind == NODE_PARAM && !identical(unqualified(adjusted(a->type)), unqualified(adjusted(b->type))))
            return 0;
    }
    return a == NULL && b == NULL;
}

/*
 * Are types a and b the same type, not only compatible (C11 6.7p3)? Each
 * part's kind and qualifiers are the same, an array's size is known in both
 * and the same, or unknown in both, and a function has a prototype in both,
 * with identical parameters, or in neither. An enum is not its integer type.
 */
static int identical(const struct type *a, const struct type *b)
{
    if (a == b || is_error(a) || is_error(b))
        return 1;
    if (a->kind != b->kind || a->quals != b->quals)
        return 0;
    switch (a->kind) {
    case TY_PTR:
        return identical(a->base, b->base);
    case TY_ARRAY:
        if ((a->size == NULL) != (b->size == NULL))
            return 0;
        if (a->size != NULL && !(a->size->value_known && b->size->value_known &&
            a->size->value == b->size->value))
            return 0;       /* a size not known, as a variable length array's, is no same size */
        return identical(a->base, b->base);
    case TY_FUNC:
        return identical(a->base, b->base) && identical_params(a->params, b->params);
    case TY_STRUCT:
    case TY_UNION:
    case TY_ENUM:
        return a->decl == b->decl;
    default:
        return 1;
    }
}

/*
 * Do declarations a and b, of one name, declare compatible types? A function's
 * node holds its return type, and its parameters as lhs.
 */
static int same_type(struct node *a, struct node *b)
{
    if (a->type != NULL && b->type != NULL && (is_error(a->type) || is_error(b->type)))
        return 1;               /* the error is reported already */
    if (a->kind != b->kind)     /* a variable and a function */
        return 0;
    if (a->kind == NODE_FUNC)
        return compatible(a->type, b->type) && compatible_params(a->lhs, b->lhs);
    return compatible(a->type, b->type);
}

/*
 * Has n, a declaration of a name with linkage, internal linkage (C99 6.2.2)?
 * static gives it. extern, and a function with no storage class, take the
 * linkage of the declaration before them in scope, if there is one, so
 * static int f(void); int f(void); is static twice. An object with none at
 * file scope has external linkage.
 */
static int is_internal(struct node *n)
{
    if (n->storage.kind == TOK_STATIC)
        return 1;
    if ((n->storage.kind == TOK_EXTERN || n->kind == NODE_FUNC) && n->redeclares != NULL)
        return is_internal(n->redeclares);
    if ((n->storage.kind == TOK_EXTERN || n->kind == NODE_FUNC) && n->outer != NULL)
        return is_internal(n->outer);     /* a block's extern int x;, after static int x; */
    return 0;
}

/*
 * Note at, in the body of the function being checked, if that is inline: only
 * its body can be an inline definition. See struct inline_use.
 */
static void note_inline_use(struct sema *s, struct node *at)
{
    if (s->function == NULL || !s->function->is_inline)
        return;
    if (may_be_full(s->ninline_uses))
        s->inline_uses = grow(s->inline_uses,
            (s->ninline_uses > 0 ? 2 * s->ninline_uses : 1) * sizeof(*s->inline_uses));
    s->inline_uses[s->ninline_uses].function = s->function;
    s->inline_uses[s->ninline_uses].at = at;
    s->ninline_uses++;
}

/* The attribute name t without the __ it may be written between, as __packed__ is packed. */
static struct token bare_attribute(struct token t)
{
    if (t.len > 4 && strncmp(t.start, "__", 2) == 0 && strncmp(t.start + t.len - 2, "__", 2) == 0) {
        t.start += 2;
        t.len -= 4;
    }
    return t;
}

/* Is one of the attribute nodes attrs called name, written plain or between __, as __packed__ is? */
static int has_attribute_called(const struct node *attrs, const char *name)
{
    struct token t;

    for (; attrs != NULL; attrs = attrs->next) {
        t = bare_attribute(attrs->tok);
        if (strncmp(name, t.start, (size_t)t.len) == 0 && name[t.len] == '\0')
            return 1;
    }
    return 0;
}

/*
 * Is one of the attributes attrs one that changes a layout in a way chk
 * doesn't compute (GNU C)? mode and vector_size change a type's size;
 * ms_struct and gcc_struct lay out a struct as another compiler would; with
 * aligned_too, aligned, yet to come on a struct or a member (see ROADMAP.md,
 * "Layout design"). A layout they would change isn't known, so that a size
 * is never wrong.
 */
static int changes_layout(const struct node *attrs, int aligned_too)
{
    return has_attribute_called(attrs, "mode") || has_attribute_called(attrs, "vector_size") ||
        has_attribute_called(attrs, "ms_struct") || has_attribute_called(attrs, "gcc_struct") ||
        (aligned_too && has_attribute_called(attrs, "aligned"));
}

/*
 * Link every function declared at file scope, in unit, to the last
 * declaration of its name there, as latest. The rest are reached from it
 * through redeclares, so a question about all of them needn't read the
 * whole file again, which, with the kernel's headers, has tens of thousands.
 */
static void link_latest(struct node *unit)
{
    struct node *n, *d;

    for (n = unit->lhs; n != NULL; n = n->next) {
        for (d = n; d != NULL && d->kind == NODE_FUNC; d = d->redeclares)
            d->latest = n;      /* a name is declared a few times at most */
    }
}

/*
 * GNU C: has an inline declaration of the function f at file scope the
 * attribute gnu_inline? Then inline has GNU C's older meaning, as GCC has it,
 * which the kernel's inline asks for: an inline definition is an external
 * one, unless it is extern too, when it is an inline definition alone. GCC
 * ignores gnu_inline on a declaration that isn't inline, and so does chk.
 */
static int is_gnu_inline(const struct node *f)
{
    const struct node *n;

    for (n = f->latest; n != NULL && n->kind == NODE_FUNC; n = n->redeclares) {
        if (n->is_inline && has_attribute_called(n->attrs, "gnu_inline"))
            return 1;
    }
    return 0;
}

/*
 * Is the definition f an inline definition of external linkage (C99 6.7.4p7)?
 * Every declaration of its name at file scope is inline, and none is extern;
 * and it isn't static. Else it is an external definition, or of internal
 * linkage, and its body may have what an inline one can't. With gnu_inline,
 * it is one if a declaration is extern inline, and none static.
 */
static int is_inline_definition(struct node *f)
{
    struct node *n;
    int gnu = is_gnu_inline(f), extern_inline = 0;

    for (n = f->latest; n != NULL && n->kind == NODE_FUNC; n = n->redeclares) {
        if (gnu && n->is_inline && n->storage.kind == TOK_EXTERN)
            extern_inline = 1;
        if (is_internal(n) || (!gnu && (!n->is_inline || n->storage.kind == TOK_EXTERN)))
            return 0;
    }
    return gnu ? extern_inline : 1;
}

/*
 * Is the function f, declared at file scope, defined in the file: does a
 * declaration of its name there have a body?
 */
static int is_defined(const struct node *f)
{
    const struct node *n;

    for (n = f->latest; n != NULL && n->kind == NODE_FUNC; n = n->redeclares) {
        if (n->rhs != NULL)
            return 1;
    }
    return 0;
}

/* Is a static object of type t modifiable, not const, its elements' type for an array (C99 6.7.4p3)? */
static int is_modifiable_object(const struct type *t)
{
    while (t->kind == TY_ARRAY)
        t = t->base;
    return !(t->quals & Q_CONST);
}

/*
 * n, a declaration with linkage, against the first one of its name in the
 * file. Declarations of a name with linkage mean one object or function, even
 * where neither can see the other, as two blocks' extern int y; (C99 6.2.2,
 * 6.2.7): they must agree in linkage and type, as GCC checks. The parser's
 * links reach only what is in scope; this table reaches the whole file.
 */
static void check_linked(struct sema *s, struct node *n)
{
    struct node *first;
    int i, room;

    if (n->tok.name >= s->nlinked) {
        room = 2 * n->tok.name + 1;
        s->linked = grow(s->linked, room * sizeof(*s->linked));
        for (i = s->nlinked; i < room; i++)
            s->linked[i] = NULL;
        s->nlinked = room;
    }
    first = s->linked[n->tok.name];
    if (first == NULL) {
        s->linked[n->tok.name] = n;
        return;
    }
    if (is_internal(n) != is_internal(first)) {
        error_at(n->tok, "'%.*s' has %s linkage here, but %s linkage on line %d", n->tok.len, n->tok.start,
            is_internal(n) ? "internal" : "external", is_internal(first) ? "internal" : "external",
            first->tok.line);
        return;
    }
    if (!same_type(n, first)) {
        error_at(n->tok, "'%.*s' is declared again with another type: the first is on line %d", n->tok.len,
            n->tok.start, first->tok.line);
        fail_type(n);
    }
}

/*
 * C99 6.7: a name with no linkage is declared once in a scope. A name with
 * linkage may be declared again, int x; int x;, as both mean one object, but
 * then the linkage must be the same (C99 6.2.2), and the types compatible.
 * A typedef name may be declared again as a typedef of the same type (C11
 * 6.7p3), as the kernel's headers do.
 */
static void check_redeclaration(struct sema *s, struct node *n)
{
    if (n->kind == NODE_TYPEDEF && n->redeclares != NULL && n->redeclares->kind == NODE_TYPEDEF) {
        if (!identical(n->type, n->redeclares->type)) {
            error_at(n->tok, "'%.*s' is declared again as a typedef of another type: the first is on line %d",
                n->tok.len, n->tok.start, n->redeclares->tok.line);
        }
        return;
    }
    /* a block's extern int x; means the x further out: the same object, of a compatible type */
    if (n->outer != NULL && n->redeclares == NULL && has_linkage(s, n) && !same_type(n, n->outer)) {
        error_at(n->tok, "'%.*s' is declared again with another type: the first is on line %d", n->tok.len,
            n->tok.start, n->outer->tok.line);
        fail_type(n);
        return;
    }
    if (n->redeclares != NULL && !(has_linkage(s, n) && has_linkage(s, n->redeclares))) {
        error_at(n->tok, "'%.*s' is declared twice in one scope: the first is on line %d", n->tok.len, n->tok.start,
            n->redeclares->tok.line);
        if (n->type != NULL && n->redeclares->type != NULL && !same_type(n, n->redeclares))
            fail_type(n);   /* which of the two a use means isn't known; an enumerator has no type yet */
        return;
    }
    if (n->redeclares != NULL && is_internal(n) != is_internal(n->redeclares)) {
        error_at(n->tok, "'%.*s' has %s linkage here, but %s linkage on line %d", n->tok.len, n->tok.start,
            is_internal(n) ? "internal" : "external", is_internal(n->redeclares) ? "internal" : "external",
            n->redeclares->tok.line);
        return;
    }
    if (n->redeclares != NULL && !same_type(n, n->redeclares)) {
        error_at(n->tok, "'%.*s' is declared again with another type: the first is on line %d", n->tok.len,
            n->tok.start, n->redeclares->tok.line);
        fail_type(n);
        return;
    }
    /* the declarations in scope agree: now those that aren't, anywhere in the file */
    if ((n->kind == NODE_VAR || n->kind == NODE_FUNC) && has_linkage(s, n))
        check_linked(s, n);
}

/* The kind of node a tag of a type of kind kind is declared by: struct, union or enum. */
static enum node_kind tag_node_kind(enum type_kind kind)
{
    if (kind == TY_UNION)
        return NODE_UNION;
    return kind == TY_ENUM ? NODE_ENUM : NODE_STRUCT;
}

/* "struct", "union" or "enum", for a node of one of those kinds. */
static const char *tag_kind_name(enum node_kind kind)
{
    if (kind == NODE_UNION)
        return "union";
    return kind == NODE_ENUM ? "enum" : "struct";
}

/*
 * C99 6.7.2.3: a tag names one kind of type. In struct T; union T *u; the
 * union T means the struct's tag, which is an error. kind is the kind of node
 * the use at token t asks for, and decl is the tag's node. Returns 0 if it
 * doesn't, once reported.
 */
static int check_tag_kind(struct token t, enum node_kind kind, const struct node *decl)
{
    if (decl != NULL && decl->kind != kind) {
        return error_at(t, "tag '%.*s' is declared as '%s' on line %d, not '%s'", t.len, t.start,
            tag_kind_name(decl->kind), decl->tok.line, tag_kind_name(kind));
    }
    return 1;
}

/* The node a tag node stands for: the first node of its tag in its scope. See parser.c, declare_tag. */
static struct node *tag_of(struct node *n)
{
    return n->decl != NULL ? n->decl : n;
}

/*
 * Is t complete at the point the walk has reached? Only a struct, union or
 * enum can be incomplete here: it is complete once a body of its tag has
 * ended, at the '}' (C99 6.7.2.1, 6.7.2.2), so inside its own body it is not
 * yet. An untagged one is its own body's, so it is complete wherever it is
 * named, after its '}'.
 */
static int is_complete(const struct type *t)
{
    return !is_tagged(t) || t->decl->complete;
}

/*
 * An error about the type of n, a declaration or a type name, which says what
 * of it: "'x' <what>", or for a type name "the type name <what>".
 */
static int report_type(const struct node *n, const char *what)
{
    if (n->kind != NODE_TYPE && n->kind != NODE_CAST && n->kind != NODE_COMPOUND && n->kind != NODE_VA_ARG &&
        n->kind != NODE_OFFSETOF && n->tok.len > 0)
        return error_at(n->tok, "'%.*s' %s", n->tok.len, n->tok.start, what);
    if (n->kind == NODE_PARAM)
        return error_at(n->tok, "a parameter with no name %s", what);
    return error_at(n->tok, "the type name %s", what);
}

/* n's type is what, which can't exist. */
static int shape_error(const struct node *n, const char *what)
{
    char text[96];

    sprintf(text, "%s %s, which C doesn't allow",
        n->kind == NODE_TYPE || n->kind == NODE_CAST || n->kind == NODE_COMPOUND || n->kind == NODE_VA_ARG ||
        n->kind == NODE_OFFSETOF ? "is" : "is declared as", what);
    return report_type(n, text);
}

static int has_flexible(const struct sema *s, const struct type *t);
/*
 * A value is kept in an unsigned long long, of 64 bits, wrapped as C's
 * unsigned arithmetic wraps, so a signed one is its two's complement; what
 * overflows is the caller's to judge. See ROADMAP.md, "Constant expression
 * design".
 */

/* a * b, of the low 64 bits; *overflow, if overflow is not NULL, is set to 1 if the whole product needs more. */
static unsigned long long multiply(unsigned long long a, unsigned long long b, int *overflow)
{
    if (overflow != NULL)
        *overflow = a != 0 && b > ULLONG_MAX / a;
    return a * b;
}

/*
 * a cut to its low bits bits, 1 to 64, and the rest of it made what the
 * value of that width is in 64: copies of its top bit if it is signed, so
 * that a negative value stays negative, or zeros.
 */
static unsigned long long cut(unsigned long long a, int bits, int is_signed)
{
    unsigned long long mask;

    if (bits >= 64)
        return a;
    mask = (1ULL << bits) - 1;
    a &= mask;
    if (is_signed && (a >> (bits - 1) & 1))
        a |= ~mask;
    return a;
}

static int known_size(const struct sema *s, const struct type *t, unsigned long long *size);
static int known_align(const struct sema *s, const struct type *t, int preferred, unsigned long long *align);

/*
 * GNU C: is t an array whose elements are aligned to more than their size,
 * which GCC rejects, as no element after the first could be aligned: an array
 * of a typedef char c8 __attribute__((aligned(8))).
 */
static int is_overaligned_array(const struct sema *s, const struct type *t)
{
    unsigned long long size, align;

    if (t->kind != TY_ARRAY || !known_size(s, t->base, &size) || !known_align(s, t->base, 0, &align) ||
        size == 0)
        return 0;
    return size % align != 0;
}

/*
 * The types that can't exist (C99 6.7.5.2-3), in the type of the node n, a
 * declaration or a type name: a function returning an array or a function, an
 * array of functions, of void, or of arrays of unknown size, whose elements are
 * incomplete; [*] has a size, one not known till the function runs. A func
 * node's type is what it returns. The types of a function's parameters are
 * checked with their param nodes. Returns 0 if n's type is one, once reported.
 */
static int is_shape_valid(const struct sema *s, const struct node *n)
{
    const struct type *t = n->type;

    if (n->kind == NODE_FUNC && t->kind == TY_ARRAY)
        return shape_error(n, "a function returning an array");
    if (n->kind == NODE_FUNC && t->kind == TY_FUNC)
        return shape_error(n, "a function returning a function");
    for (; t->base != NULL; t = t->base) {
        if (t->kind == TY_FUNC && t->base->kind == TY_ARRAY)
            return shape_error(n, "a function returning an array");
        if (t->kind == TY_FUNC && t->base->kind == TY_FUNC)
            return shape_error(n, "a function returning a function");
        if (t->kind == TY_ARRAY && t->base->kind == TY_FUNC)
            return shape_error(n, "an array of functions");
        if (t->kind == TY_ARRAY && t->base->kind == TY_VOID)
            return shape_error(n, "an array of void");
        if (t->kind == TY_ARRAY && t->base->kind == TY_ARRAY && t->base->size == NULL && !t->base->array_star)
            return shape_error(n, "an array of arrays of unknown size");   /* C99 6.7.5.2p1: of incomplete elements */
        if (t->kind == TY_ARRAY && !s->gnu && has_flexible(s, t->base))  /* C99 6.7.2.1p2; GNU C allows it */
            return shape_error(n, "an array of a type with a flexible array member");
        if (is_overaligned_array(s, t))
            return report_type(n, "is an array whose elements are aligned to more than their size, "
                "which GCC doesn't allow");
    }
    /* C99 6.7.3p2: restrict qualifies only a pointer to an object, at any level of the type */
    for (t = n->type; t != NULL; t = t->base) {
        if ((t->quals & Q_RESTRICT) && (t->kind != TY_PTR || t->base->kind == TY_FUNC))
            return report_type(n, "has restrict on a type that is no pointer to an object, which C doesn't allow");
    }
    /*
     * C99 6.7.5.2p1, p4: static or a qualifier in brackets only in a
     * parameter's outermost array, which becomes a pointer; [*] only in a
     * parameter, and not of a definition: check_definition sees to that.
     */
    for (t = n->type; t != NULL; t = t->base) {
        if (t->kind == TY_ARRAY && (t->array_static || t->array_quals != 0) && !(n->kind == NODE_PARAM && t == n->type))
            return report_type(n, "has static or a qualifier in brackets, "
                "which only a parameter's outermost array can have");
        if (t->kind == TY_ARRAY && t->array_star && n->kind != NODE_PARAM)
            return report_type(n, "has [*], which only a parameter of a function declaration can have");
    }
    return 1;
}

/* Report a type of n's that can't exist: see is_shape_valid. */
static void check_shape(const struct sema *s, struct node *n)
{
    if (!is_shape_valid(s, n))
        fail_type(n);
}

/* Whether t, a parameter's type, has [*] at any level of it. */
static int has_star(const struct type *t)
{
    for (; t != NULL; t = t->base) {
        if (t->kind == TY_ARRAY && t->array_star)
            return 1;
    }
    return 0;
}

/*
 * An object or a member needs a complete type, for its size, and so does an
 * array's element (C99 6.7, 6.7.2.1, 6.7.5.2). n is a var or a field. An
 * extern declaration needs none, as it defines nothing; nor does an object at
 * file scope with no initializer, a tentative definition, if a body comes
 * later in the file (C99 6.9.2): check() looks at those at the end.
 */
static void check_complete(struct sema *s, struct node *n)
{
    struct type *t;

    /*
     * void, itself: an array of void is check_shape's. C99 6.7p7, 6.9.2p3: an
     * object of no linkage, or a tentative definition of internal linkage, must
     * be complete, and void never is. A tentative definition of external
     * linkage, void x;, is accepted, as GCC does; so is extern void x;.
     */
    if (n->type->kind == TY_VOID) {
        if (n->kind == NODE_VAR && n->lhs == NULL &&
            (n->storage.kind == TOK_EXTERN || (s->file_scope && n->storage.kind != TOK_STATIC)))
            return;
        error_at(n->tok, "'%.*s' has type void, which no object can have", n->tok.len, n->tok.start);
        fail_type(n);
        return;
    }

    for (t = n->type; t->kind == TY_ARRAY; t = t->base)
        ;
    if (is_complete(t))
        return;
    if (t != n->type) {
        error_at(n->tok, "'%.*s' is an array of incomplete type '%s %.*s'", n->tok.len, n->tok.start,
            tag_kind_name(tag_node_kind(t->kind)), t->tag.len, t->tag.start);
        fail_type(n);
        return;
    }
    if (n->kind == NODE_VAR && n->storage.kind == TOK_EXTERN && n->lhs == NULL)
        return;
    if (n->kind == NODE_VAR && s->file_scope && n->lhs == NULL) {
        s->tentative = add_node(s->tentative, &s->ntentative, n);
        return;
    }
    if (n->kind == NODE_FIELD && n->tok.len == 0) {     /* struct S; as a member, with -fms-extensions */
        error_at(n->tok, "an anonymous member has incomplete type '%s %.*s'", tag_kind_name(tag_node_kind(t->kind)),
            t->tag.len, t->tag.start);
        return;     /* its type stays, as an anonymous member is always of a tagged one */
    }
    error_at(n->tok, "'%.*s' has incomplete type '%s %.*s'", n->tok.len, n->tok.start,
        tag_kind_name(tag_node_kind(t->kind)), t->tag.len, t->tag.start);
    fail_type(n);
}

/*
 * Add the named members of body, a struct or union's list, to s->members, and
 * report a name that is there already: outer is the struct or union whose
 * members they are. A member with no name is an unnamed bit-field, int : 3;,
 * which adds none, or an anonymous struct or union, whose members are outer's
 * (C11 6.7.2.1), however deep. A struct defined among the members, as in
 * struct T { int a; } t;, has members of its own: it is no field, and is
 * skipped.
 */
static void add_members(struct sema *s, struct node *outer, struct node *body)
{
    struct node *field;
    size_t i;

    for (field = body; field != NULL; field = field->next) {
        if (field->kind != NODE_FIELD)
            continue;
        if (field->tok.len == 0) {
            if (field->lhs == NULL)     /* not a bit-field: the parser allows only an anonymous struct or union */
                add_members(s, outer, field->type->decl->lhs);
            continue;
        }
        for (i = 0; i < s->nmembers; i++) {
            if (s->members[i]->tok.len == field->tok.len &&
                memcmp(s->members[i]->tok.start, field->tok.start, field->tok.len) == 0) {
                error_at(field->tok, "member '%.*s' is declared twice in one %s: the first is on line %d",
                    field->tok.len, field->tok.start, tag_kind_name(outer->kind), s->members[i]->tok.line);
                break;
            }
        }
        if (i == s->nmembers)
            s->members = add_node(s->members, &s->nmembers, field);
    }
}

/* C99 6.7.2.1: the members of a struct or union n have names of their own. */
static void check_members(struct sema *s, struct node *n)
{
    s->nmembers = 0;
    add_members(s, n, n->lhs);
}

/*
 * A function definition, f: its return type and its parameters must be
 * complete at its body (C99 6.9.1), as the body works with them. A prototype
 * needs neither: struct S f(struct S s); is fine before S's body. An unnamed
 * parameter has no place of its own, so the error is at f's name.
 */
static void check_definition(struct node *f)
{
    struct node *param;
    struct type *t;

    if (!is_complete(f->type)) {
        error_at(f->tok, "'%.*s' returns incomplete type '%s %.*s'", f->tok.len, f->tok.start,
            tag_kind_name(tag_node_kind(f->type->kind)), f->type->tag.len, f->type->tag.start);
        fail_type(f);
    }
    for (param = f->lhs; param != NULL; param = param->next) {
        t = param->type;
        if (param->kind != NODE_PARAM || is_complete(t))
            continue;
        if (param->tok.len == 0) {
            error_at(f->tok, "a parameter of '%.*s' has incomplete type '%s %.*s'", f->tok.len, f->tok.start,
                tag_kind_name(tag_node_kind(t->kind)), t->tag.len, t->tag.start);
        } else {
            error_at(param->tok, "parameter '%.*s' has incomplete type '%s %.*s'", param->tok.len, param->tok.start,
                tag_kind_name(tag_node_kind(t->kind)), t->tag.len, t->tag.start);
        }
        fail_type(param);
    }
    /* C99 6.7.5.2p4: a definition's parameters have their sizes, which [*] leaves out */
    for (param = f->lhs; param != NULL; param = param->next) {
        if (param->kind == NODE_PARAM && has_star(param->type)) {
            report_type(param, "has [*], which a parameter of a function definition can't have");
            fail_type(param);
        }
    }
    /* C99 6.9.1p5: each parameter of a definition has a name, but (void)'s, which declares none */
    for (param = f->lhs; param != NULL; param = param->next) {
        if (param->kind == NODE_PARAM && param->tok.len == 0 && param->type->kind != TY_VOID &&
            !is_error(param->type)) {
            error_at(param->tok, "a parameter of '%.*s' has no name, which a function definition needs", f->tok.len,
                f->tok.start);
        }
    }
}

/*
 * A struct, union or enum node: the kind of its tag, and, for a body, whether
 * the tag has one already. Every node that declares a tag again in one scope
 * is linked to the first (see parser.c, declare_tag), so a body whose tag's
 * first node is that of an earlier body defines the tag twice (C99 6.7.2.3).
 * enum E; alone, before E's body, is a use of an incomplete enum, which GNU C
 * allows: see check_type. Returns 0 if n defines a tag that it can't, which
 * then keeps the definition it has.
 */
static int check_tag_node(struct sema *s, struct node *n)
{
    struct node *tag;

    if (!check_tag_kind(n->tok, n->kind, n->decl)) {
        n->decl = NULL;     /* a tag of its own, then */
        return 1;
    }
    if (n->kind == NODE_ENUM && n->lhs == NULL && !s->gnu && !tag_of(n)->complete) {
        error_at(n->tok, "'enum %.*s' is used before its enumerators", n->tok.len, n->tok.start);
        tag_of(n)->complete = 1;    /* so that this is reported once */
    }
    if (!n->has_body || n->tok.len == 0)    /* struct S;, or an untagged body: no other can be its tag's */
        return 1;
    tag = tag_of(n);
    if (tag->tag_body != NULL)
        return error_at(n->tok, "'%s %.*s' is defined twice in one scope: the first body is on line %d",
            tag_kind_name(n->kind), n->tok.len, n->tok.start, tag->tag_body->tok.line);
    tag->tag_body = n;
    return 1;
}

/* Each node of a list of expressions, such as a call's arguments. */
static void check_expressions(struct sema *s, struct node *list)
{
    for (; list != NULL; list = list->next)
        check_expression(s, list);
}

static int check_array_size(struct sema *s, struct node *size);

/*
 * A parameter list, params (C99 6.7.5.3p10): a parameter of type void, which
 * says the function takes none, is the list's only one, with no name and no
 * qualifier: (void). A typedef for void will do, as GCC has it. Returns 0 if
 * the list isn't so, once reported.
 */
static int check_void_params(const struct node *params)
{
    const struct node *param;

    for (param = params; param != NULL; param = param->next) {
        if (param->kind != NODE_PARAM || param->type->kind != TY_VOID)
            continue;
        if (param != params || param->next != NULL || param->tok.len > 0)
            return error_at(param->tok, "a parameter of type void must be the only one, with no name");
        if (param->type->quals != 0)
            return error_at(param->tok, "the void of a (void) parameter list can't be qualified");
    }
    return 1;
}

/*
 * The expressions inside a type: the size of an array, such as int a[n], and
 * the types of a function's parameters, with any body written in one,
 * void f(struct S { int a[N]; } *p). A struct's members are in its own node,
 * not in its type, and so is an enum's. Returns 0 if t can't be, once
 * reported; a parameter that has an error gets the error type of its own.
 */
static int check_type(struct sema *s, struct type *t)
{
    struct node *param;
    int ok;

    for (; t != NULL; t = t->base) {
        if (is_tagged(t) && !check_tag_kind(t->tag, tag_node_kind(t->kind), t->decl))
            return 0;
        /*
         * C99 6.7.2.3: enum E only after E's enumerators, as C has no
         * incomplete enum. GNU C has, as GCC has it, which the kernel declares
         * functions with, as a struct before its body.
         */
        if (t->kind == TY_ENUM && !s->gnu && !is_complete(t)) {
            t->decl->complete = 1;      /* so that this is reported once */
            return error_at(t->tag, "'enum %.*s' is used before its enumerators", t->tag.len, t->tag.start);
        }
        /* C99 6.7.5.2: any array's element is complete, in a pointer, a parameter or a cast too */
        if (t->kind == TY_ARRAY && !is_complete(t->base)) {
            return error_at(t->base->tag, "an array of incomplete type '%s %.*s'",
                tag_kind_name(tag_node_kind(t->base->kind)), t->base->tag.len, t->base->tag.start);
        }
        if (t->kind == TY_ARRAY && t->size != NULL && !check_array_size(s, t->size))
            return 0;
        if (t->kind == TY_FUNC) {
            ok = check_void_params(t->params);
            for (param = t->params; param != NULL; param = param->next)
                check_param(s, param);
            if (!ok)
                return 0;
        }
    }
    return 1;
}

/*
 * The storage class of n, a var, func, param or typedef node, where C allows
 * it (C99 6.9p2, 6.7.5.3p2, 6.7.8p5, 6.7.1p5): no auto or register at file
 * scope; on a parameter, only register; no initializer on a block's extern;
 * and on a function declared in a block, only extern. And inline, which only
 * a function has, and not main.
 */
/* The type of t's elements, through every array, or t itself: where an array's qualifiers are. */
static const struct type *innermost(const struct type *t)
{
    while (t->kind == TY_ARRAY)
        t = t->base;
    return t;
}

/*
 * GNU C: the inline declarations of a function at file scope agree on
 * gnu_inline, as GCC has them: all have it, or none does. n, one of them, is
 * compared with the inline declaration of its name just before it, if there
 * is one; a declaration that isn't inline doesn't count.
 */
static void check_gnu_inline(const struct node *n)
{
    const struct node *d;
    int has = has_attribute_called(n->attrs, "gnu_inline");

    for (d = n->redeclares; d != NULL && d->kind == NODE_FUNC && !d->is_inline; d = d->redeclares)
        ;
    if (d == NULL || d->kind != NODE_FUNC || has_attribute_called(d->attrs, "gnu_inline") == has)
        return;
    if (has) {
        error_at(n->tok, "'%.*s' is declared inline with gnu_inline, which its inline declaration on line %d doesn't "
            "have", n->tok.len, n->tok.start, d->tok.line);
    } else {
        error_at(n->tok, "'%.*s' is declared inline without gnu_inline, which its inline declaration on line %d has",
            n->tok.len, n->tok.start, d->tok.line);
    }
}

static void check_storage(const struct sema *s, const struct node *n)
{
    char text[96];
    enum token_kind k = n->storage.kind;

    /* C99 6.7.4p1, p4: inline is for a function, and not main, in a hosted implementation as chk is */
    if (n->is_inline && n->kind != NODE_FUNC)
        report_type(n, "is declared inline, which only a function can be");
    if (n->is_inline && s->file_scope && n->tok.len == 4 && memcmp(n->tok.start, "main", 4) == 0)
        error_at(n->tok, "'main' can't be declared inline");
    if (n->is_inline && s->file_scope && n->kind == NODE_FUNC)
        check_gnu_inline(n);
    /* GNU C: an object of automatic storage lives on the stack, in no segment of its own */
    if (!s->file_scope && n->kind == NODE_VAR && k != TOK_STATIC && k != TOK_EXTERN &&
        (innermost(n->type)->quals & (Q_SEG_GS | Q_SEG_FS)))
        error_at(n->tok, "'%.*s' is an automatic object, which can't be in an address space of its own",
            n->tok.len, n->tok.start);
    if (n->storage.len == 0)
        return;
    if (n->kind == NODE_PARAM && k != TOK_REGISTER) {
        sprintf(text, "can't be declared '%.*s': a parameter takes only register", n->storage.len,
            n->storage.start);
        report_type(n, text);
    }
    if (n->kind == NODE_PARAM)
        return;
    /* GNU C: register at file scope with an asm label is a global register variable, asm ("rsp") */
    if (s->file_scope && (k == TOK_AUTO || (k == TOK_REGISTER && n->asm_label == NULL))) {
        error_at(n->tok, "'%.*s' can't be declared '%.*s' at file scope", n->tok.len, n->tok.start,
            n->storage.len, n->storage.start);
    }
    if (!s->file_scope && n->kind == NODE_VAR && k == TOK_EXTERN && n->lhs != NULL) {
        error_at(n->tok, "'%.*s' is declared extern in a block, where it can't have an initializer",
            n->tok.len, n->tok.start);
    }
    if (!s->file_scope && n->kind == NODE_FUNC && k != TOK_EXTERN) {
        error_at(n->tok, "'%.*s' is a function declared in a block, which can't be '%.*s': only extern",
            n->tok.len, n->tok.start, n->storage.len, n->storage.start);
    }
}

/*
 * Fill in each typeof of an expression in the type t (GNU C): the parser left
 * a placeholder, as only this phase knows the expression's type. The
 * placeholder becomes that type, in place, so that every type built on it
 * sees it, a typedef's uses too; with the qualifiers written on the typeof,
 * and without the expression's own for __typeof_unqual__. An array or a
 * function keeps its type, as no conversion is made: typeof ("ab") is a
 * char [3]. Like sizeof's, the expression is not evaluated when the program
 * runs: typeof (i++) leaves i as it is. A parameter's type is filled in by
 * check_param, which check_type calls for each.
 */
static void resolve_types(struct sema *s, struct type *t)
{
    struct node *e;
    struct type *r;

    for (; t != NULL; t = t->base) {
        if (t->kind != TY_TYPEOF)
            continue;
        e = t->expr;
        if (e->etype == NULL && !has_failed(s, e)) {    /* a copy made for its qualifiers may come first */
            check_expression(s, e);
            if (e->etype == NULL)
                s->failed_nodes = add_node(s->failed_nodes, &s->nfailed_nodes, e);
        }
        if (e->etype == NULL) {     /* it has an error, already reported */
            *t = *type_error();
            return;
        }
        if ((e->kind == NODE_DOT || e->kind == NODE_ARROW) && e->decl->lhs != NULL)
            r = no_type(e->tok, "%s can't be applied to a bit-field", t->auto_type ? "'__auto_type'" : "typeof");
        else if (t->auto_type)  /* __auto_type x = e: e's value's type, as an array or a function converts */
            r = converted(e->etype);
        else
            r = t->unqual ? without_quals(e->etype) : e->etype;
        *t = r != NULL ? *qualified(r, t->quals) : *type_error();
        return;     /* the type it now is has no typeof in it, as an expression's type never has */
    }
}

/* A param node: its name, once in its list, and its type, with any body written in it. An ellipsis has none. */
static void check_param(struct sema *s, struct node *param)
{
    if (param->kind != NODE_PARAM)
        return;
    resolve_types(s, param->type);
    check_storage(s, param);
    check_redeclaration(s, param);
    if (param->def != NULL)
        check_declaration(s, param->def);
    check_shape(s, param);
    if (!check_type(s, param->type))
        fail_type(param);
}

/* Is t an integer type (C99 6.2.5): _Bool, char, the signed and unsigned ones, or an enum? */
static int is_integer(const struct type *t)
{
    return (t->kind >= TY_BOOL && t->kind <= TY_UINT128) || t->kind == TY_ENUM;
}

/* Is t an arithmetic type (C99 6.2.5): an integer, real floating or complex type? */
static int is_arithmetic(const struct type *t)
{
    return is_integer(t) || (t->kind >= TY_FLOAT && t->kind <= TY_CLDOUBLE);
}

/* Is t a real type (C99 6.2.5): an integer or a real floating type, not a complex one? */
static int is_real(const struct type *t)
{
    return is_integer(t) || (t->kind >= TY_FLOAT && t->kind <= TY_FLOAT128);
}

/*
 * Are the pointers a and b a void * and a pointer to an object or an
 * incomplete type, which == may compare (C99 6.5.9)? A pointer to a function
 * isn't one: a void * may not hold it. In GNU C it is, as GCC has it, so the
 * kernel can return a void * as a pointer to a function.
 */
static int is_void_pointer_pair(const struct sema *s, const struct type *a, const struct type *b)
{
    if (a->base->kind == TY_VOID)
        return b->base->kind != TY_FUNC || s->gnu;
    return b->base->kind == TY_VOID && (a->base->kind != TY_FUNC || s->gnu);
}

/*
 * Is n a call of GCC's built-in function name, one chk declares in GNU C (see
 * builtins.c), not a function of the program's own?
 */
static int is_builtin_call(const struct node *n, const char *name)
{
    const struct node *f;

    if (n->kind != NODE_CALL || n->lhs->kind != NODE_IDENT)
        return 0;
    f = n->lhs->decl;
    return f != NULL && f->kind == NODE_FUNC && f->tok.line == 0 &&
        strncmp(f->tok.start, name, (size_t)f->tok.len) == 0 && name[f->tok.len] == '\0';
}

/*
 * What the selection n selects, once checked: the expression of a _Generic's
 * association, or the operand GNU C's __builtin_choose_expr chooses. NULL if
 * it selects nothing, or nothing known yet: see choose_type.
 */
static struct node *selection(const struct node *n)
{
    if (n->kind == NODE_GENERIC)
        return n->decl != NULL ? n->decl->rhs : NULL;
    return n->decl;
}

/* Is t a scalar type (C99 6.2.5): an arithmetic type or a pointer? */
static int is_scalar(const struct type *t)
{
    return is_arithmetic(t) || t->kind == TY_PTR;
}

/*
 * The type of the value of an expression of type t, where an operator uses it
 * (C99 6.3.2.1): an array becomes a pointer to its first element, a function a
 * pointer to it, and any other lvalue loses its qualifiers. sizeof, & and the
 * other operators that take the expression itself use its own type instead.
 */
static struct type *converted(struct type *t)
{
    if (t->kind == TY_ARRAY)
        return pointer_to(t->base);
    if (t->kind == TY_FUNC)
        return pointer_to(t);
    return unqualified(t);
}

/*
 * The integer promotions (C99 6.3.1.1): a type of lower rank than int becomes
 * int, which can hold all its values on every target chk has: int is wider
 * than short there. An enum becomes its integer type, which GCC makes unsigned
 * int unless a value is negative: see enum_integer. Any other type stays as it
 * is.
 */
static struct type *promoted(struct type *t)
{
    if (t->kind == TY_ENUM)     /* a packed one's may be a char or a short (GNU C) */
        t = type_basic(enum_integer(t));
    if (t->kind >= TY_BOOL && t->kind <= TY_USHORT)
        return type_basic(TY_INT);
    return t;
}

/*
 * The rank of an integer type after the promotions (C99 6.3.1.1): 0 for int,
 * 1 for long, 2 for long long, and 3 for GNU C's __int128, the widest.
 */
static int rank(enum type_kind kind)
{
    if (kind == TY_INT || kind == TY_UINT)
        return 0;
    if (kind == TY_INT128 || kind == TY_UINT128)
        return 3;
    return kind == TY_LONG || kind == TY_ULONG ? 1 : 2;
}

/* Is kind, an integer type after the promotions, unsigned? TY_UINT follows TY_INT, and so on. */
static int is_unsigned(enum type_kind kind)
{
    return kind == TY_UINT || kind == TY_ULONG || kind == TY_ULLONG || kind == TY_UINT128;
}

/*
 * The type of the operand n, converted, as the integer promotions see it (C99
 * 6.3.1.1p2): a bit-field narrower than int promotes to int, as an int holds
 * all its values, and one as wide as an int to int or unsigned int, by its
 * type's sign. Its own type would make s.u3 < -1, with unsigned u3 : 3, an
 * unsigned comparison. A bit-field wider than int, of a type GCC allows, keeps
 * its type, as Clang has it; GCC gives it a type of its own, unsigned long:40.
 * So does one whose width's value comes later.
 */
static struct type *operand_type(const struct sema *s, const struct node *n)
{
    struct type *t = converted(n->etype);
    const struct node *width;
    unsigned long w, int_bits = 8 * (unsigned long)basic_size(s->target, TY_INT);

    if ((n->kind != NODE_DOT && n->kind != NODE_ARROW) || n->decl == NULL || n->decl->lhs == NULL)
        return t;
    width = n->decl->lhs;
    if (!width->value_known || !is_integer(t))
        return t;
    w = (unsigned long)width->value;   /* no more than 64 */
    if (w < int_bits || (w == int_bits && !is_unsigned(promoted(t)->kind)))
        return type_basic(TY_INT);
    if (w == int_bits)
        return type_basic(TY_UINT);
    return t;
}

/*
 * Where the real floating kind k stands among the others, for the usual
 * arithmetic conversions: by its format's precision first, and then, for two
 * of one format, GNU C's _FloatN above a standard type, and that above a
 * _FloatNx, as GCC and C23 have it. So float + _Float32 is a _Float32, but
 * double + _Float32x a double. An integer's kind stands below them all.
 */
static int floating_order(const struct sema *s, enum type_kind k)
{
    switch (k) {
    case TY_FLOAT:
        return 4 * s->target->float_format->mant_dig + 1;
    case TY_FLOAT32:
        return 4 * s->target->float_format->mant_dig + 2;
    case TY_DOUBLE:
        return 4 * s->target->double_format->mant_dig + 1;
    case TY_FLOAT64:
        return 4 * s->target->double_format->mant_dig + 2;
    case TY_FLOAT32X:
        return 4 * s->target->double_format->mant_dig;
    case TY_LDOUBLE:
        return 4 * s->target->long_double_format->mant_dig + 1;
    case TY_FLOAT64X:
        return 4 * s->target->long_double_format->mant_dig;
    case TY_FLOAT128:
        return 4 * 113 + 2;
    default:
        return 0;
    }
}

/*
 * The usual arithmetic conversions (C99 6.3.1.8): the type that the arithmetic
 * types a and b, already converted, are both converted to by an operator such
 * as + or *, and that it gives. If either is floating, it is the wider of
 * float, double and long double, and complex if either is; GNU C's _FloatN
 * types stand among them as floating_order has it. Integers are
 * promoted first; then the one of lower rank is converted to the other's type,
 * except that where the signed one has the higher rank and an unsigned one of
 * its rank may not fit, both become that unsigned type. So the target counts:
 * unsigned int and long give long where long has 64 bits, and unsigned long
 * where it has 32.
 */
static struct type *arithmetic_type(struct sema *s, struct type *a, struct type *b)
{
    enum type_kind x, y, real;
    int complex;

    if (!is_integer(a) || !is_integer(b)) {
        x = a->kind >= TY_CFLOAT ? a->kind - TY_CFLOAT + TY_FLOAT : a->kind;     /* the real kinds' */
        y = b->kind >= TY_CFLOAT ? b->kind - TY_CFLOAT + TY_FLOAT : b->kind;
        complex = a->kind >= TY_CFLOAT || b->kind >= TY_CFLOAT;
        real = floating_order(s, x) > floating_order(s, y) ? x : y;
        if (!complex)
            return type_basic(real);
        if (real == TY_FLOAT32)     /* chk has no complex _FloatN yet: the standard one nearest it */
            real = TY_FLOAT;
        else if (real == TY_FLOAT64 || real == TY_FLOAT32X)
            real = TY_DOUBLE;
        else if (real == TY_FLOAT64X || real == TY_FLOAT128)
            real = TY_LDOUBLE;
        return type_basic(real - TY_FLOAT + TY_CFLOAT);
    }
    x = promoted(a)->kind;
    y = promoted(b)->kind;
    if (x == y)
        return type_basic(x);
    if (is_unsigned(x) == is_unsigned(y))
        return type_basic(rank(x) > rank(y) ? x : y);
    if (is_unsigned(y)) {   /* x is the signed one */
        real = x;
        x = y;
        y = real;
    }
    /* now x is unsigned and y signed */
    if (rank(x) >= rank(y))
        return type_basic(x);
    if (basic_size(s->target, y) > basic_size(s->target, x))
        return type_basic(y);
    return type_basic(y + 1);   /* the unsigned type of y's rank */
}

/*
 * The type the pointer p points to, without its qualifiers. In GNU C an
 * array is as qualified as its elements, as GCC has it, and as C23 does
 * (6.2.5): so its elements lose theirs too, and const char (*)[32] points to
 * a char [32]. The kernel passes a char (*)[32] for a const char (*)[32].
 */
static struct type *target_type(const struct sema *s, const struct type *p)
{
    return s->gnu ? without_quals(p->base) : unqualified(p->base);
}

/* The qualifiers of what the pointer p points to: in GNU C, an array's are its elements'. See target_type. */
static int target_quals(const struct sema *s, const struct type *p)
{
    return s->gnu ? innermost(p->base)->quals : p->base->quals;
}

/* Do the pointers a and b point to compatible types, whatever their qualifiers (C99 6.5.8, 6.5.9)? */
static int same_target(const struct sema *s, const struct type *a, const struct type *b)
{
    return compatible(target_type(s, a), target_type(s, b));
}

/*
 * Is t an incomplete type (C99 6.2.5): void, which no object has, a struct or
 * union not yet complete, or an array of unknown size? A function type is
 * neither complete nor incomplete: it is no object type at all.
 */
static int is_incomplete(const struct type *t)
{
    return t->kind == TY_VOID || !is_complete(t) || (t->kind == TY_ARRAY && t->size == NULL);
}

/*
 * Has void, or a function, the size 1, as GNU C has it? Then a pointer to it
 * steps by bytes, and sizeof and __alignof__ take it, as the kernel needs: in
 * C it has no size.
 */
static int has_gnu_size(const struct sema *s, const struct type *t)
{
    return s->gnu && (t->kind == TY_VOID || t->kind == TY_FUNC);
}

/*
 * Has the pointer t a type of known size to point to, so that an integer can
 * be added to it (C99 6.5.6)? Not an incomplete type, nor a function, which
 * is no object, but in GNU C: see has_gnu_size. Reports which, at n's
 * operator, if not, and returns 0.
 */
static int check_arithmetic_pointer(const struct sema *s, const struct node *n, const struct type *t)
{
    const struct type *base = t->base;

    if (has_gnu_size(s, base))
        return 1;
    if (base->kind == TY_FUNC)
        return error_at(n->tok, "arithmetic on a pointer to a function");
    if (is_incomplete(base))
        return error_at(n->tok, "arithmetic on a pointer to an incomplete type");
    return 1;
}

/*
 * The type of + or - with a pointer operand (C99 6.5.6): a pointer and an
 * integer, in either order for +, give the pointer's type, which points as
 * far past it as the integer says, in elements; two pointers to compatible
 * types, whatever their qualifiers, give their distance for -, a ptrdiff_t,
 * which the target names. The pointers must point to objects of known size.
 */
static struct type *pointer_arithmetic_type(struct sema *s, struct node *n, struct type *a, struct type *b)
{
    if (a->kind == TY_PTR && is_integer(b))
        return check_arithmetic_pointer(s, n, a) ? a : NULL;
    if (n->tok.kind == TOK_PLUS && is_integer(a) && b->kind == TY_PTR)
        return check_arithmetic_pointer(s, n, b) ? b : NULL;
    if (n->tok.kind == TOK_PLUS)
        return no_type(n->tok, "'%.*s' needs numbers, or a pointer and an integer", n->tok.len, n->tok.start);
    if (a->kind != TY_PTR || b->kind != TY_PTR)
        return no_type(n->tok, "'%.*s' needs numbers, a pointer and an integer, or two pointers", n->tok.len,
            n->tok.start);
    if (!same_target(s, a, b))
        return no_type(n->tok, "'-' subtracts pointers to different types");
    if (!check_arithmetic_pointer(s, n, a))
        return NULL;
    return type_basic(s->target->ptrdiff_type);
}

static int is_null_pointer_constant(struct sema *s, const struct node *n);
static struct type *fill_braced(struct sema *s, struct type *t, struct node *list, const struct node *var);
static int is_variable_length_array(struct sema *s, const struct type *t);

/*
 * The type of the comparison or logical operator n (C99 6.5.8, 6.5.9, 6.5.13,
 * 6.5.14), whose operands a and b have been converted: int, and an error if
 * they are not of types it may compare. < <= > >= compare real numbers, or
 * pointers to compatible object types. == and != compare numbers, complex
 * ones too, or pointers to compatible types, or a pointer to an object and a
 * void *. && and || take two scalars. == and != also take a pointer and a
 * null pointer constant, a 0 or (void *) 0, which may even be compared with a
 * pointer to a function; < and the others never take one.
 */
static struct type *comparison_type(struct sema *s, struct node *n, struct type *a, struct type *b)
{
    int pointers = a->kind == TY_PTR && b->kind == TY_PTR;
    int null = is_null_pointer_constant(s, n->lhs) || is_null_pointer_constant(s, n->rhs);

    switch (n->tok.kind) {
    case TOK_LT:
    case TOK_GT:
    case TOK_LE:
    case TOK_GE:
        if (pointers && (!same_target(s, a, b) || a->base->kind == TY_FUNC))
            return no_type(n->tok, "'%.*s' compares pointers to different types, or to functions", n->tok.len,
                n->tok.start);
        if (!pointers && (!is_real(a) || !is_real(b)))
            return no_type(n->tok, "'%.*s' needs real numbers or two pointers", n->tok.len, n->tok.start);
        break;
    case TOK_EQ:
    case TOK_NE:
        if ((a->kind == TY_PTR && is_integer(b)) || (is_integer(a) && b->kind == TY_PTR)) {
            if (!null)
                return no_type(n->tok, "'%.*s' compares a pointer with an integer that is no null pointer constant",
                    n->tok.len, n->tok.start);
            break;
        }
        if (pointers && !same_target(s, a, b) && !is_void_pointer_pair(s, a, b) && !null)
            return no_type(n->tok, "'%.*s' compares pointers to different types", n->tok.len, n->tok.start);
        if (!pointers && (!is_arithmetic(a) || !is_arithmetic(b)))
            return no_type(n->tok, "'%.*s' needs numbers or two pointers", n->tok.len, n->tok.start);
        break;
    default:    /* && and || */
        if (!is_scalar(a) || !is_scalar(b))
            return no_type(n->tok, "'%.*s' needs scalar operands: numbers or pointers", n->tok.len, n->tok.start);
        break;
    }
    return type_basic(TY_INT);
}

/*
 * The composite type of the compatible types a and b (C99 6.2.7p3): what both
 * say, so an array of 3 from an array of unknown size and one of 3, and a
 * prototype from it and a function declared with (). Only the outermost array
 * or function is merged: a composite deeper inside is taken from a.
 */
static struct type *composite(struct type *a, struct type *b)
{
    if (a->kind == TY_PTR)
        return qualified(pointer_to(composite(a->base, b->base)), a->quals);
    if (a->kind == TY_ARRAY && a->size == NULL)
        return b;
    if (a->kind == TY_FUNC && a->params == NULL)
        return b;
    return a;
}

/* The middle operand of the conditional n: GNU C's c ?: b has none, and c is its value. */
static const struct node *middle(const struct node *n)
{
    return n->rhs != NULL ? n->rhs : n->lhs;
}

/*
 * The type of the conditional expression n, c ? a : b (C99 6.5.15): c is a
 * scalar, and of a and b, converted, two numbers have their common type, two
 * compatible structs or unions their type, and two voids void. A pointer and
 * a null pointer constant have the pointer's type; two pointers to compatible
 * types a pointer to their composite, and a pointer to an object and a void *
 * a void *, each with what the two point to qualified by both qualifiers.
 * GNU C's c ?: b takes c for a, as its value is c's. GNU C lets one void go
 * with anything, as GCC has it, and the whole is void: the kernel's
 * nfs_errorf has a void call in one arm and an int in the other.
 */
static struct type *conditional_type(struct sema *s, struct node *n)
{
    const struct node *then = middle(n);
    struct type *c = n->lhs->etype, *a = then->etype, *b = n->els->etype, *target;
    int quals;

    if (c != NULL && !is_scalar(converted(c)))
        return no_type(n->tok, "the first operand of '?:' must be a scalar: a number or a pointer");
    if (a == NULL || b == NULL)
        return NULL;
    a = operand_type(s, then);
    b = operand_type(s, n->els);
    if (is_arithmetic(a) && is_arithmetic(b))
        return arithmetic_type(s, a, b);
    if ((a->kind == TY_STRUCT || a->kind == TY_UNION) && compatible(a, b))
        return a;
    if (a->kind == TY_VOID && b->kind == TY_VOID)
        return a;
    if (s->gnu && (a->kind == TY_VOID || b->kind == TY_VOID))
        return type_basic(TY_VOID);
    if (a->kind == TY_PTR && is_null_pointer_constant(s, n->els))
        return a;
    if (b->kind == TY_PTR && is_null_pointer_constant(s, then))
        return b;
    if (a->kind == TY_PTR && b->kind == TY_PTR) {
        quals = target_quals(s, a) | target_quals(s, b);
        if (same_target(s, a, b))
            target = composite(target_type(s, a), target_type(s, b));
        else if (is_void_pointer_pair(s, a, b))
            target = type_basic(TY_VOID);
        else
            return no_type(n->tok, "'?:' has pointers to different types");
        return pointer_to(qualified(target, quals));
    }
    return no_type(n->tok, "the second and third operands of '?:' have types that don't go together");
}

/*
 * The type of the binary operator n (C99 6.5.5 to 6.5.7, 6.5.10 to 6.5.12),
 * and an error if an operand has a type it can't take: * and / take
 * arithmetic operands, %, &, ^ and | integers, and all of them give their
 * operands' common type; << and >> take integers and give the left one
 * promoted, as the right one only counts the bits. + and - take arithmetic
 * operands too, or a pointer: see pointer_arithmetic_type. The comparisons and
 * the logical operators are typed by comparison_type.
 */
static struct type *binary_type(struct sema *s, struct node *n)
{
    struct type *a, *b;

    if (n->lhs->etype == NULL || n->rhs->etype == NULL)     /* an operand of a kind not typed yet */
        return NULL;
    a = operand_type(s, n->lhs);
    b = n->tok.kind == TOK_COMMA ? converted(n->rhs->etype) : operand_type(s, n->rhs);  /* a comma promotes not */
    switch (n->tok.kind) {
    case TOK_PLUS:
    case TOK_MINUS:
        if (a->kind == TY_PTR || b->kind == TY_PTR)
            return pointer_arithmetic_type(s, n, a, b);
        /* fall through */
    case TOK_STAR:
    case TOK_SLASH:
        if (!is_arithmetic(a) || !is_arithmetic(b))
            return no_type(n->tok, "'%.*s' needs arithmetic operands", n->tok.len, n->tok.start);
        return arithmetic_type(s, a, b);
    case TOK_PERCENT:
    case TOK_AMP:
    case TOK_CARET:
    case TOK_PIPE:
        if (!is_integer(a) || !is_integer(b))
            return no_type(n->tok, "'%.*s' needs integer operands", n->tok.len, n->tok.start);
        return arithmetic_type(s, a, b);
    case TOK_SHL:
    case TOK_SHR:
        if (!is_integer(a) || !is_integer(b))
            return no_type(n->tok, "'%.*s' needs integer operands", n->tok.len, n->tok.start);
        return promoted(a);
    case TOK_COMMA:     /* C99 6.5.17: the right operand's value, an array a pointer */
        return b;
    default:
        return comparison_type(s, n, a, b);
    }
}

/*
 * The type of ++ or --, prefix or postfix (C99 6.5.2.4, 6.5.3.1): the
 * operand's own type without its qualifiers, not promoted. It must be real,
 * not complex, or a pointer to an object of known size, as for p + 1. Whether
 * the operand may be changed is a question for the lvalue checks.
 */
static struct type *increment_type(struct sema *s, struct node *n)
{
    struct type *t;

    if (n->lhs->etype == NULL)  /* an operand of a kind not typed yet */
        return NULL;
    t = converted(n->lhs->etype);
    if (t->kind == TY_PTR && !check_arithmetic_pointer(s, n, t))
        return NULL;
    if (t->kind != TY_PTR && !is_real(t))
        return no_type(n->tok, "'%.*s' needs a real number or a pointer", n->tok.len, n->tok.start);
    return unqualified(n->lhs->etype);
}

/*
 * The binary operator that the compound assignment op applies, such as + for
 * +=, or TOK_EOF for a plain =.
 */
static enum token_kind assigned_operator(enum token_kind op)
{
    switch (op) {
    case TOK_PLUS_ASSIGN:
        return TOK_PLUS;
    case TOK_MINUS_ASSIGN:
        return TOK_MINUS;
    case TOK_STAR_ASSIGN:
        return TOK_STAR;
    case TOK_SLASH_ASSIGN:
        return TOK_SLASH;
    case TOK_PERCENT_ASSIGN:
        return TOK_PERCENT;
    case TOK_AMP_ASSIGN:
        return TOK_AMP;
    case TOK_CARET_ASSIGN:
        return TOK_CARET;
    case TOK_PIPE_ASSIGN:
        return TOK_PIPE;
    case TOK_SHL_ASSIGN:
        return TOK_SHL;
    case TOK_SHR_ASSIGN:
        return TOK_SHR;
    default:
        return TOK_EOF;
    }
}

/*
 * Can the expression from be converted to the type to, unqualified, as if by
 * assignment (C99 6.5.16.1)? Two numbers convert, and two compatible structs
 * or unions; a pointer takes a null pointer constant, or a pointer to a
 * compatible type, or one with void *, if what it points to has every
 * qualifier of what from points to; and a _Bool takes a pointer. So does a
 * __builtin_va_list take another, as GCC has it. NULL if it
 * can, or what is wrong, for an error that begins with the conversion's part
 * in the program, such as "the assignment". See ROADMAP.md, "Assignment
 * conversion design".
 */
/*
 * The unsigned kind of the integer kind k, as GCC pairs them: unsigned char
 * for each of the three chars, unsigned int for int. 0, which is TY_VOID, for
 * a kind that has none: _Bool, and every kind that is no integer.
 */
static enum type_kind unsigned_kind(enum type_kind k)
{
    switch (k) {
    case TY_CHAR:
    case TY_SCHAR:
        return TY_UCHAR;
    case TY_SHORT:
    case TY_INT:
    case TY_LONG:
    case TY_LLONG:
    case TY_INT128:
        return (enum type_kind)(k + 1);
    case TY_UCHAR:
    case TY_USHORT:
    case TY_UINT:
    case TY_ULONG:
    case TY_ULLONG:
    case TY_UINT128:
        return k;
    default:
        return TY_VOID;
    }
}

/*
 * GNU C: do the pointers to and from point to integer types that differ only
 * in signedness, as int and unsigned int, or char and unsigned char? GCC
 * converts one to the other as if by assignment, warning only, which the
 * kernel's build turns off: it passes an unsigned char * for a char *. Only
 * the types pointed to count, not those further in: int ** and unsigned **
 * don't convert.
 */
static int differ_in_signedness(const struct type *to, const struct type *from)
{
    enum type_kind a = unsigned_kind(to->base->kind), b = unsigned_kind(from->base->kind);

    return a != TY_VOID && a == b;
}

/*
 * May from, a null pointer constant, be a va_list, which GCC takes where the
 * target's is a pointer? It is a char * on i386; on x86_64 an array, so only a
 * parameter of the type is a pointer; and on aarch64 a struct.
 */
static int va_list_takes_null(struct sema *s, const struct node *from, int is_parameter)
{
    enum va_list_kind kind = s->target->va_list_kind;

    return (kind == VA_LIST_POINTER || (kind == VA_LIST_ARRAY && is_parameter)) && is_null_pointer_constant(s, from);
}

static const char *assignment_mismatch(struct sema *s, struct type *to, struct node *from)
{
    struct type *t;
    int dropped;

    if (to == NULL || has_error(to) || from->etype == NULL)
        return NULL;
    t = converted(from->etype);
    if (t->kind == TY_VOID)
        return "uses the value of a void expression, which has none";
    if (is_arithmetic(to) && is_arithmetic(t))
        return NULL;
    if ((to->kind == TY_STRUCT || to->kind == TY_UNION) && compatible(to, t))
        return NULL;
    if (to->kind == TY_VA_LIST && t->kind == TY_VA_LIST)    /* GCC's, which it passes to vprintf */
        return NULL;
    if (to->kind == TY_VA_LIST && va_list_takes_null(s, from, 0))
        return NULL;
    if (to->kind == TY_BOOL && t->kind == TY_PTR)
        return NULL;
    if (to->kind == TY_PTR && is_null_pointer_constant(s, from))
        return NULL;
    if (to->kind == TY_PTR && is_integer(t))
        return "makes a pointer from an integer that is no null pointer constant";
    if (is_integer(to) && t->kind == TY_PTR)
        return "makes an integer from a pointer";
    if (to->kind != TY_PTR || t->kind != TY_PTR)
        return "mixes types that don't convert to each other";
    if (!same_target(s, to, t) && !is_void_pointer_pair(s, to, t) && !(s->gnu && differ_in_signedness(to, t)))
        return "mixes pointers to different types";
    dropped = target_quals(s, t) & ~target_quals(s, to);
    if (dropped & Q_CONST)
        return "drops the 'const' of what the pointer points to";
    if (dropped & Q_VOLATILE)
        return "drops the 'volatile' of what the pointer points to";
    if (dropped & Q_RESTRICT)
        return "drops the 'restrict' of what the pointer points to";
    /*
     * GNU C: x86's address spaces don't enclose each other, nor the generic
     * one, either way. An array is in its elements' address space, as the
     * kernel's per-cpu cpumask_var_t, an array, is in that of gs.
     */
    if ((innermost(t->base)->quals ^ innermost(to->base)->quals) & (Q_SEG_GS | Q_SEG_FS))
        return "mixes pointers to different address spaces";
    return NULL;
}

/*
 * The type of the assignment n (C99 6.5.16): its left operand's, without its
 * qualifiers, as the value it stores. A compound assignment such as %= takes
 * the operands its operator does, which binary_type checks, with the errors
 * naming %=; += and -= take an arithmetic left operand, or a pointer and an
 * integer, but not a pointer on the right nor two pointers, whose difference
 * is no pointer to store. Whether the right operand of = may be stored in the
 * left one is checked by a later step.
 */
static struct type *assignment_type(struct sema *s, struct node *n)
{
    struct node op;
    const char *mismatch;

    if (n->lhs->etype == NULL)  /* an operand of a kind not typed yet */
        return NULL;
    memset(&op, 0, sizeof(op));
    memcpy(&op, n, offsetof(struct node, storage));     /* n is an assignment, which has only that part */
    op.tok.kind = assigned_operator(n->tok.kind);
    if (n->tok.kind == TOK_ASSIGN && (mismatch = assignment_mismatch(s, unqualified(n->lhs->etype), n->rhs)))
        return no_type(n->tok, "the assignment %s", mismatch);
    if (op.tok.kind != TOK_EOF && n->rhs->etype != NULL) {
        if ((op.tok.kind == TOK_PLUS || op.tok.kind == TOK_MINUS) && converted(n->rhs->etype)->kind == TY_PTR)
            return no_type(n->tok, "'%.*s' needs numbers, or a pointer and an integer", n->tok.len, n->tok.start);
        binary_type(s, &op);
    }
    return unqualified(n->lhs->etype);
}

/*
 * The body of the struct or union whose tag node is tag: its own, or that of a
 * later declaration of it in the same scope, as struct S; then struct S { ... }
 * have. An untagged one is its own tag. NULL if there is none so far.
 */
static struct node *body_of(struct node *tag)
{
    return tag->tok.len == 0 ? tag : tag->tag_body;
}

/* Whether the field f is a flexible array member (C99 6.7.2.1p16): an array of unknown size, int a[]. */
static int is_flexible(const struct node *f)
{
    return f->type->kind == TY_ARRAY && f->type->size == NULL && !f->type->array_star;
}

/*
 * Whether t is a struct whose last member is a flexible array member, or a
 * union holding such a struct at any depth: a type that can't be a member of
 * a struct or an array's element (C99 6.7.2.1p2).
 */
static int has_flexible(const struct sema *s, const struct type *t)
{
    struct node *body, *field, *last = NULL;

    if ((t->kind != TY_STRUCT && t->kind != TY_UNION) || t->decl == NULL)
        return 0;
    body = body_of(t->decl);
    if (body == NULL)
        return 0;
    for (field = body->lhs; field != NULL; field = field->next) {
        if (field->kind != NODE_FIELD)
            continue;
        if (t->kind == TY_UNION && has_flexible(s, field->type))
            return 1;
        last = field;
    }
    return t->kind == TY_STRUCT && last != NULL && is_flexible(last);
}

/*
 * The flexible array members of n, a struct or union with a body (C99
 * 6.7.2.1p2): one goes last in a struct, after a named member, and in no
 * union; and a member whose type has_flexible is in no struct, but in GNU C,
 * as GCC has it, where the kernel puts one anywhere. An anonymous struct or
 * union counts as a named member, as its members are n's. Run once the
 * members' own definitions are checked, for has_flexible to see them.
 */
static void check_flexible(const struct sema *s, struct node *n)
{
    struct node *field;
    const struct node *next;
    const char *what;
    int named = 0;

    for (field = n->lhs; field != NULL; field = field->next) {
        if (field->kind != NODE_FIELD)
            continue;
        for (next = field->next; next != NULL && next->kind != NODE_FIELD; next = next->next)
            ;
        what = NULL;
        if (is_flexible(field) && n->kind == NODE_UNION)
            what = "is a flexible array member, which a union can't have";
        else if (is_flexible(field) && next != NULL)
            what = "is a flexible array member, which must be the last member of its struct";
        else if (is_flexible(field) && !named)
            what = "is a flexible array member, which needs a named member before it";
        else if (n->kind == NODE_STRUCT && !s->gnu && has_flexible(s, field->type))
            what = "has a type with a flexible array member, which can't be a member of a struct";
        if (what != NULL) {
            report_type(field, what);
            if (field->tok.len > 0)     /* an anonymous member's type stays: see check_complete */
                fail_type(field);
        }
        if (field->tok.len > 0 || field->lhs == NULL)   /* named, or an anonymous struct or union */
            named = 1;
    }
}

/*
 * The member named name among the fields of a struct or union, or NULL. The
 * members of an anonymous struct or union inside it count as its own (C11
 * 6.7.2.1): they are looked for there too.
 */
static struct node *find_member(struct node *fields, struct token name)
{
    struct node *field, *found;

    for (field = fields; field != NULL; field = field->next) {
        if (field->kind != NODE_FIELD)
            continue;
        if (field->tok.len == 0 && field->lhs == NULL) {    /* an anonymous struct or union */
            found = find_member(field->type->decl->lhs, name);
            if (found != NULL)
                return found;
        } else if (field->tok.len == name.len && memcmp(field->tok.start, name.start, name.len) == 0) {
            return field;
        }
    }
    return NULL;
}

/*
 * The member called name of the struct or union t, which must be complete
 * here, to have members to look in; an error, and NULL, if there is none, as
 * there is for a name that is no member.
 */
static struct node *lookup_member(struct type *t, struct token name)
{
    struct node *body, *field;

    if (!is_complete(t) || (body = body_of(t->decl)) == NULL) {
        error_at(name, "'%s %.*s' is incomplete here: it has no members yet", tag_kind_name(tag_node_kind(t->kind)),
            t->tag.len, t->tag.start);
        return NULL;
    }
    field = find_member(body->lhs, name);
    if (field == NULL) {
        if (t->tag.len == 0)
            error_at(name, "'%.*s' is not a member of the %s", name.len, name.start,
                tag_kind_name(tag_node_kind(t->kind)));
        else
            error_at(name, "'%.*s' is not a member of '%s %.*s'", name.len, name.start,
                tag_kind_name(tag_node_kind(t->kind)), t->tag.len, t->tag.start);
    }
    return field;
}

/*
 * The type of the member access n, s.x or p->x (C99 6.5.2.3), and its link to
 * the field it names: the member's type, with the struct's qualifiers added,
 * as an lvalue. The left operand of . is a struct or union, and that of -> a
 * pointer to one, complete there. A bit-field has its declared type, here
 * and in the dump: what it promotes to, by its width, is operand_type's.
 */
static struct type *member_type(struct node *n)
{
    struct type *t;
    struct node *field;

    if (n->lhs->etype == NULL)  /* an operand of a kind not typed yet */
        return NULL;
    t = n->lhs->etype;
    if (n->kind == NODE_ARROW) {
        t = converted(t);
        if (t->kind != TY_PTR || (t->base->kind != TY_STRUCT && t->base->kind != TY_UNION))
            return no_type(n->tok, "'->' needs a pointer to a struct or union on its left");
        t = t->base;
    } else if (t->kind != TY_STRUCT && t->kind != TY_UNION) {
        return no_type(n->tok, "'.' needs a struct or union on its left");
    }
    field = lookup_member(t, n->tok);
    if (field == NULL)
        return NULL;
    n->decl = field;
    return qualified(field->type, t->quals);
}

/*
 * The type of offsetof (C99 7.17), GCC's __builtin_offsetof: a size_t. Its
 * member is a path into the struct or union it names, as a designation is:
 * a member's name first, then any of .name, for a member of a struct or union
 * reached so far, and [i], for an element of an array, with an integer index.
 * Each name links to its field, as member access does, and the member the
 * path ends at can't be a bit-field, which may start inside a byte.
 */
static struct type *offsetof_type(struct sema *s, struct node *n)
{
    struct type *t = n->type;
    struct node *d, *field = NULL;     /* the last member named: an array's, if an index follows */

    if (t->kind != TY_STRUCT && t->kind != TY_UNION)
        return no_type(n->tok, "offsetof needs a struct or union");
    for (d = n->lhs; d != NULL; d = d->next) {
        if (d->lhs == NULL) {   /* a name */
            if (t->kind != TY_STRUCT && t->kind != TY_UNION)
                return no_type(d->tok, "'.' needs a struct or union on its left");
            field = lookup_member(t, d->tok);
            if (field == NULL)
                return NULL;
            d->decl = field;
            t = field->type;
        } else {
            if (t->kind != TY_ARRAY)
                return no_type(n->tok, "only an array can be indexed in offsetof");
            if (d->lhs->etype != NULL && !is_integer(converted(d->lhs->etype)))
                return no_type(n->tok, "an index must be an integer");
            t = t->base;
        }
        if (is_error(t))
            return NULL;
    }
    if (field != NULL && field->lhs != NULL)
        return no_type(n->tok, "offsetof can't be applied to a bit-field");
    return type_basic(s->target->size_type);
}

/*
 * The type of the index n, a[i] (C99 6.5.2.1): the element, what the pointer
 * points to, as an lvalue that keeps its qualifiers. a[i] is *(a + i), so one
 * operand is a pointer, or an array, which is one here, and the other an
 * integer, in either order: i[a] is a[i]. The pointer must point to an
 * object of known size, as for a + i.
 */
static struct type *index_type(struct sema *s, struct node *n)
{
    struct type *a, *b, *ptr;

    if (n->lhs->etype == NULL || n->rhs->etype == NULL)     /* an operand of a kind not typed yet */
        return NULL;
    a = converted(n->lhs->etype);
    b = converted(n->rhs->etype);
    if (a->kind == TY_PTR && is_integer(b))
        ptr = a;
    else if (is_integer(a) && b->kind == TY_PTR)
        ptr = b;
    else if (a->kind == TY_PTR || b->kind == TY_PTR)
        return no_type(n->tok, "an index must be an integer");
    else
        return no_type(n->tok, "only an array or a pointer can be indexed");
    return check_arithmetic_pointer(s, n, ptr) ? ptr->base : NULL;
}

/*
 * The type of the call n (C99 6.5.2.2): the return type of the function it
 * calls, without qualifiers. What is called must be a function or a pointer to
 * one, which the conversions make the same, so f(), (*f)() and fp() all call;
 * and what it returns must be void or complete there, as the call makes one.
 * Its arguments are checked against the parameters by a later step.
 */
static struct type *call_type(struct node *n)
{
    struct type *t, *ret;

    if (n->lhs->etype == NULL)  /* a callee of a kind not typed yet */
        return NULL;
    t = converted(n->lhs->etype);
    if (t->kind != TY_PTR || t->base->kind != TY_FUNC)
        return no_type(n->tok, "what is called is not a function or a pointer to one");
    ret = t->base->base;
    if (!is_complete(ret)) {
        return no_type(n->tok, "the call returns incomplete type '%s %.*s'", tag_kind_name(tag_node_kind(ret->kind)),
            ret->tag.len, ret->tag.start);
    }
    return unqualified(ret);
}

/*
 * GNU C: mark the union t transparent if attrs, written for it or for a
 * typedef of it, have transparent_union: a parameter of its type then takes
 * what one of its members would, as GCC has it. See transparent_mismatch.
 */
static void note_transparent(struct type *t, const struct node *attrs)
{
    if (t->kind == TY_UNION && t->decl != NULL && has_attribute_called(attrs, "transparent_union"))
        tag_of(t->decl)->transparent = 1;
}

/*
 * GNU C: the type of the call n of __builtin_counted_by_ref, as GCC 16 has
 * it: its one argument is a struct's or union's member that is an array or a
 * pointer, and the call a pointer to the member its counted_by attribute names,
 * the counter of its elements, or a null void * if it has none. The kernel's
 * __set_flex_counter stores through it.
 */
static struct type *counted_by_ref_type(struct node *n)
{
    struct node *arg = n->rhs, *a, *counter;
    struct token name;
    struct type *t, *agg;

    if (arg == NULL || arg->next != NULL)
        return no_type(n->tok, "'__builtin_counted_by_ref' takes one argument");
    t = arg->etype;
    if (t == NULL)
        return pointer_to(type_basic(TY_VOID));
    if (t->kind != TY_ARRAY && t->kind != TY_PTR)
        return no_type(arg->tok, "the argument of '__builtin_counted_by_ref' must be an array or a pointer");
    if (arg->kind != NODE_DOT && arg->kind != NODE_ARROW)
        return no_type(arg->tok, "the argument of '__builtin_counted_by_ref' must be a member of a struct or union");
    for (a = arg->decl->attrs; a != NULL; a = a->next) {
        name = bare_attribute(a->tok);
        if (name.len == 10 && strncmp(name.start, "counted_by", 10) == 0 && a->lhs != NULL &&
            a->lhs->kind == NODE_IDENT) {
            agg = arg->kind == NODE_DOT ? arg->lhs->etype : converted(arg->lhs->etype)->base;
            counter = lookup_member(unqualified(agg), a->lhs->tok);
            return counter != NULL ? pointer_to(counter->type) : NULL;
        }
    }
    return pointer_to(type_basic(TY_VOID));
}

/*
 * GNU C: the type of the call n of a built-in such as __builtin_isnan, an
 * int: see is_floating_test. It takes one argument, of any real floating type,
 * which no prototype can say; GCC converts no integer to one.
 */
static struct type *floating_test_type(struct node *n)
{
    const struct node *arg;
    int count = 0;

    for (arg = n->rhs; arg != NULL; arg = arg->next)
        count++;
    if (count != 1)
        return no_type(n->tok, "'%.*s' takes 1 argument, not %d", n->lhs->tok.len, n->lhs->tok.start, count);
    if (n->rhs->etype != NULL && (is_integer(n->rhs->etype) || !is_real(n->rhs->etype)))
        return no_type(n->rhs->tok, "the argument of '%.*s' must be a real floating number", n->lhs->tok.len,
            n->lhs->tok.start);
    return type_basic(TY_INT);
}

/*
 * GNU C: may arg go to the member m of a transparent union, as GCC has it?
 * If its type is m's; or, if m is a pointer, if arg is a null pointer
 * constant, or a pointer to a type compatible with what m points to, or one
 * of the two a void *, with no qualifier that m's lacks. Not one whose type
 * differs only in signedness, as an assignment would take in GNU C.
 */
static int fits_member(struct sema *s, const struct node *m, struct node *arg)
{
    struct type *to = unqualified(m->type), *t = converted(arg->etype);

    if (to->kind != TY_PTR)
        return compatible(to, unqualified(t));
    if (is_null_pointer_constant(s, arg))
        return 1;
    return t->kind == TY_PTR && (same_target(s, to, t) || is_void_pointer_pair(s, to, t)) &&
        (target_quals(s, t) & ~target_quals(s, to) & (Q_CONST | Q_VOLATILE | Q_RESTRICT)) == 0;
}

/*
 * GNU C: may arg be passed for a parameter of the transparent union type t,
 * as GCC has it? If it fits one of its members: the kernel's release_pages
 * takes a struct page ** or a struct folio ** so. NULL if it may, else
 * mismatch, the error for the union itself.
 */
static const char *transparent_mismatch(struct sema *s, struct type *t, struct node *arg, const char *mismatch)
{
    struct node *body, *field;

    if (!s->gnu || !tag_of(t->decl)->transparent || arg->etype == NULL || (body = body_of(t->decl)) == NULL)
        return mismatch;
    for (field = body->lhs; field != NULL; field = field->next) {
        if (field->kind == NODE_FIELD && fits_member(s, field, arg))
            return NULL;
    }
    return mismatch;
}

/* An error about argument index of the call n, which says why: mismatch. */
static void argument_error(const struct node *n, struct token where, int index, const char *mismatch)
{
    if (n->lhs->kind == NODE_IDENT)
        error_at(where, "argument %d of '%.*s' %s", index, n->lhs->tok.len, n->lhs->tok.start, mismatch);
    else
        error_at(where, "argument %d of the function called %s", index, mismatch);
}

/*
 * The arguments of the call n to a function whose parameters are params
 * (C99 6.5.2.2): with a prototype, as many as there are parameters, (void)
 * being none, or at least as many with ..., each converted as if by
 * assignment to its parameter's type, adjusted and unqualified. One past the
 * parameters, or to a function declared with (), may be anything but void.
 */
static void check_arguments(struct sema *s, struct node *n, struct node *params)
{
    struct node *arg, *param;
    const char *mismatch;
    int index = 0, count = 0, needed = 0, prototype = params != NULL;

    if (prototype && params->kind == NODE_PARAM && params->type->kind == TY_VOID && params->next == NULL)
        params = NULL;      /* (void): a prototype with no parameters */
    for (arg = n->rhs; arg != NULL; arg = arg->next)
        count++;
    for (param = params; param != NULL && param->kind == NODE_PARAM; param = param->next)
        needed++;
    if (prototype && (count < needed || (count > needed && param == NULL))) {
        if (n->lhs->kind == NODE_IDENT) {
            error_at(n->tok, "'%.*s' takes %s%d argument%s, not %d", n->lhs->tok.len, n->lhs->tok.start,
                param != NULL ? "at least " : "", needed, needed == 1 ? "" : "s", count);
        } else {
            error_at(n->tok, "the function called takes %s%d argument%s, not %d", param != NULL ? "at least " : "",
                needed, needed == 1 ? "" : "s", count);
        }
        return;
    }
    for (arg = n->rhs, param = params; arg != NULL; arg = arg->next) {
        index++;
        if (param != NULL && param->kind == NODE_PARAM) {
            mismatch = assignment_mismatch(s, unqualified(adjusted(param->type)), arg);
            if (mismatch != NULL && param->type->kind == TY_UNION)
                mismatch = transparent_mismatch(s, param->type, arg, mismatch);
            if (mismatch != NULL && param->type->kind == TY_VA_LIST && va_list_takes_null(s, arg, 1))
                mismatch = NULL;
            param = param->next;
        } else if (arg->etype != NULL && arg->etype->kind == TY_VOID) {
            mismatch = "uses the value of a void expression, which has none";
        } else {
            mismatch = NULL;
        }
        if (mismatch != NULL)
            argument_error(n, arg->tok, index, mismatch);
    }
}

/*
 * Has the object an earlier declaration d, or d itself, completed an array
 * of unknown size that d declares? An initializer completes it (C99 6.7.8:
 * int a[] = { 1, 2 }), and so does a declaration with a size, whose type
 * joins with the others' into one, of that size (C99 6.2.7: extern int a[];
 * int a[3];). A name links to its latest declaration, so the chain is walked
 * back from it, through declarations in the same scope, then those further
 * out that a block's extern means.
 */
static int is_completed_array(const struct node *d)
{
    while (d != NULL) {
        if (d->kind != NODE_VAR)
            return 0;
        if (d->lhs != NULL || d->type->size != NULL)
            return 1;
        d = d->redeclares != NULL ? d->redeclares : d->outer;
    }
    return 0;
}

/* Is the enum t complete, its integer type known: has the semantic phase seen its body? */
static int is_known_enum(const struct type *t)
{
    return t->kind == TY_ENUM && t->decl != NULL && t->decl->enum_integer != TY_VOID;
}

/*
 * Does a typedef the type t was named by have an attribute that changes its
 * layout in a way chk doesn't compute, as mode does (GNU C)? Its aligned chk
 * does: see attribute_alignment; packed GCC ignores on a typedef.
 */
static int is_named_unknown(const struct type *t)
{
    const struct node *d;

    for (d = t->named; d != NULL; d = d->type->named) {
        if (changes_layout(d->attrs, 0))
            return 1;
    }
    return 0;
}

/* Is t a struct or union whose layout is known (see lay_out)? Its size and alignment are kept on its tag. */
static int is_laid_out(const struct type *t)
{
    return (t->kind == TY_STRUCT || t->kind == TY_UNION) && t->decl != NULL && t->decl->value_known;
}

/*
 * The size of the type t, in *size, if it is known: a basic type's or a
 * pointer's, which the target gives, an enum's, its integer type's, a struct's
 * or a union's once it is laid out (see lay_out), or an array's of those, of
 * a constant size; in GNU C, void's or a function's, 1 (see has_gnu_size). 0
 * if it isn't known yet: an incomplete type, a struct whose layout chk doesn't
 * compute yet, or an array of variable length.
 */
static int known_size(const struct sema *s, const struct type *t, unsigned long long *size)
{
    unsigned long long n;
    int overflow;

    if (t == NULL || is_named_unknown(t))
        return 0;
    if (is_laid_out(t)) {
        *size = t->decl->value;
        return 1;
    }
    if (has_gnu_size(s, t)) {
        *size = 1;
        return 1;
    }
    if ((t->kind > TY_VOID && t->kind < TY_PTR) || t->kind == TY_PTR || is_known_enum(t)) {
        *size = basic_size(s->target, t->kind == TY_ENUM ? enum_integer(t) : t->kind);
        return 1;
    }
    if (t->kind != TY_ARRAY || t->size == NULL || !t->size->value_known || !known_size(s, t->base, &n))
        return 0;
    *size = multiply(t->size->value, n, &overflow);
    return !overflow;
}

/*
 * The alignment of the type t, in *align, as known_size has its size: a
 * basic type's or a pointer's, which the target gives, an enum's, its
 * integer type's, a struct's or a union's once it is laid out, or an
 * array's, its elements', even of variable length; in
 * GNU C, void's, 1, or a function's, which the target gives, its code's; and
 * one named by a typedef with aligned, that (see attribute_alignment). With
 * preferred, GCC's preferred one,
 * which its __alignof__ gives, and which differs on i386 alone, else the one
 * a member of a struct gets, which _Alignof gives (C11 6.5.3.4); a struct's
 * is its members', so it has no other. 0 if it isn't known yet, as known_size.
 */
static int known_align(const struct sema *s, const struct type *t, int preferred, unsigned long long *align)
{
    const struct node *d;

    if (t == NULL)
        return 0;
    for (;;) {
        if (is_named_unknown(t))
            return 0;
        for (d = t->named; d != NULL; d = d->type->named) {     /* GNU C: through typedefs of typedefs */
            if (d->aligned < 0)         /* see attribute_alignment */
                return 0;
            if (d->aligned != 0) {
                *align = d->aligned;
                return 1;
            }
        }
        if (t->kind != TY_ARRAY)
            break;
        t = t->base;
    }
    if (is_laid_out(t)) {           /* the preferred one is the same */
        *align = t->decl->aligned;
        return 1;
    }
    if (has_gnu_size(s, t)) {
        *align = t->kind == TY_FUNC ? (unsigned long)s->target->function_align : 1;
        return 1;
    }
    if ((t->kind > TY_VOID && t->kind < TY_PTR) || t->kind == TY_PTR || is_known_enum(t)) {
        *align = basic_align(s->target, t->kind == TY_ENUM ? enum_integer(t) : t->kind, preferred);
        return 1;
    }
    return 0;
}

/* v rounded up to a multiple of align, a power of 2. */
static unsigned long long round_up(unsigned long long v, unsigned long align)
{
    return (v + align - 1) & ~(unsigned long long)(align - 1);
}

/*
 * Does a bit-field of width bits, at the bit pos, span more units of align
 * bits than its type of size bits has (GCC's excess_unit_span)? Then it
 * starts at the next unit instead: an int : 5 after 30 bits, at 32.
 */
static int spans_too_many(unsigned long long pos, unsigned long width, unsigned long align, unsigned long size)
{
    unsigned long start = (unsigned long)(pos & (align - 1));    /* align is at most 128 bits */

    return (start + width + align - 1) / align > size / align;
}

/*
 * Lay out the struct or union whose body is n, as the target's ABI does, and
 * GCC: each member of a struct at the next multiple of its alignment, in
 * order; the struct aligned as its most aligned member, and its size rounded
 * up to that. A union's members all start at 0, and its size is its biggest
 * member's, rounded up. A flexible array member, and in GNU C a zero-length
 * array, add their alignment and no size; an empty struct, which GNU C allows,
 * has size 0 and alignment 1. Under #pragma pack(n) no member is aligned to
 * more than n, not even one an aligned typedef raised.
 *
 * A bit-field goes at the next free bit, unless it would span more units of
 * its type's alignment than its type has (see spans_too_many), when it starts
 * at the next unit; under #pragma pack it never moves. A zero-width one ends
 * the unit: the next member starts at the next unit of its type's alignment,
 * which #pragma pack doesn't lessen.
 * A named bit-field aligns the struct as a member of its type would; an
 * unnamed one does on aarch64, and not on x86, as the target says.
 *
 * The size and the alignment are kept on the tag, and each field's offset, in
 * bits, and its alignment on it: see is_laid_out. A layout with an attribute
 * that changes it in a way chk doesn't compute (see changes_layout) isn't
 * kept, so that a size is never wrong.
 */
static void lay_out(const struct sema *s, struct node *n, int requested)
{
    struct node *tag = tag_of(n), *f;
    unsigned long long pos = 0, end = 0, size, align;
    unsigned long a, natural, width, most = 1;
    int packed = has_attribute_called(n->attrs, "packed"), loose;

    if (changes_layout(n->attrs, 0) || requested < 0)   /* GCC ignores the attributes of struct S; */
        return;
    for (f = n->lhs; f != NULL; f = f->next) {
        if (f->kind != NODE_FIELD)
            continue;
        if (changes_layout(f->attrs, f->lhs != NULL) || f->aligned < 0)   /* an aligned bit-field: not yet */
            return;
        if (is_flexible(f))
            size = 0;
        else if (!known_size(s, f->type, &size))
            return;
        if (!known_align(s, f->type, 0, &align))
            return;
        a = (unsigned long)align;   /* no more than 2^28, which a typedef's aligned allows */
        natural = a;
        loose = packed || has_attribute_called(f->attrs, "packed");    /* GNU C's packed: 1-aligned */
        if (loose)
            a = 1;
        if (f->aligned > 0 && (unsigned long)f->aligned > a)    /* aligned: no less than it says */
            a = (unsigned long)f->aligned;
        if (n->pack != 0 && a > (unsigned long)n->pack)
            a = (unsigned long)n->pack;
        if (f->lhs != NULL) {       /* a bit-field */
            if (!f->lhs->value_known)
                return;
            width = (unsigned long)f->lhs->value;   /* no more than 64 */
            if (width == 0)             /* #pragma pack doesn't move it less */
                a = natural;
            else if (n->pack != 0)      /* which then counts, not packed, for the struct's alignment */
                a = natural < (unsigned long)n->pack ? natural : (unsigned long)n->pack;
            if (n->kind == NODE_UNION)
                ;
            else if (width == 0)
                pos = round_up(pos, 8 * a);
            else if (n->pack == 0 && !loose && spans_too_many(pos, width, 8 * a, 8 * (unsigned long)size))
                pos = round_up(pos, 8 * a);
            size = width;
        } else {
            if (n->kind == NODE_STRUCT)
                pos = round_up(pos, 8 * a);
            size <<= 3;
        }
        f->value = n->kind == NODE_STRUCT ? pos : 0;
        f->value_known = 1;
        f->aligned = (int)a;
        if (n->kind == NODE_STRUCT)
            pos += size;
        else if (size > end)
            end = size;
        if (a > most && (f->lhs == NULL || f->tok.len > 0 || s->target->unnamed_bit_fields_align))
            most = a;
    }
    if ((unsigned long)requested > most)       /* aligned on the struct: no less than it says */
        most = (unsigned long)requested;
    tag->value = round_up(round_up(n->kind == NODE_STRUCT ? pos : end, 8) >> 3, most);
    tag->value_known = 1;
    tag->aligned = (int)most;
}

/*
 * The offset of the field target among fields, those of a struct or union
 * laid out, added to *bits; or 0 if it isn't among them, or its offset isn't
 * known. The members of an anonymous struct or union inside it count as its
 * own, as find_member has them, at their offset in it.
 */
static int member_offset(const struct sema *s, struct node *fields, const struct node *target, unsigned long long *bits)
{
    struct node *f, *body;
    unsigned long long inner;

    for (f = fields; f != NULL; f = f->next) {
        if (f->kind != NODE_FIELD || !f->value_known)
            continue;
        if (f == target) {
            *bits += f->value;
            return 1;
        }
        if (f->tok.len == 0 && f->lhs == NULL && (body = body_of(f->type->decl)) != NULL) {
            inner = f->value;
            if (member_offset(s, body->lhs, target, &inner)) {
                *bits += inner;
                return 1;
            }
        }
    }
    return 0;
}

/* The alignment GNU C's aligned gives without an argument: the biggest any type has, 16 on every target chk knows. */
#define BIGGEST_ALIGNMENT 16

/*
 * The value of _Alignof n, in *v, if it is known (see known_align). GNU C's
 * spellings, __alignof__ and __alignof, give GCC's preferred alignment, and
 * take an expression too: a member's alignment is the one it has in its
 * struct, as GCC has it, so __alignof__ (s.d) is 4 on i386, where
 * __alignof__ (double) is 8; any other expression's is its type's.
 */
static int alignof_value(const struct sema *s, const struct node *n, unsigned long long *v)
{
    const struct node *operand = n->lhs;
    int gnu = n->tok.start[1] == '_';       /* __alignof__, not _Alignof */

    if (operand->kind == NODE_TYPE)
        return known_align(s, operand->type, gnu, v);
    if ((operand->kind == NODE_DOT || operand->kind == NODE_ARROW) && operand->decl != NULL &&
        operand->decl->value_known) {
        *v = operand->decl->aligned;   /* under #pragma pack, perhaps less */
        return 1;
    }
    if (operand->kind == NODE_DOT || operand->kind == NODE_ARROW)
        return known_align(s, operand->etype, 0, v);
    return known_align(s, operand->etype, 1, v);
}

/*
 * The type of sizeof (C99 6.5.3.4): a size_t, which the target names. Its
 * operand, a type-name or an expression, which is not converted, so that an
 * array's size is the whole array's, must have a type of known size: not a
 * function, nor an incomplete type such as void or a struct before its body,
 * nor a bit-field, which may start inside a byte. GNU C gives void and a
 * function the size 1: see has_gnu_size.
 */
static struct type *sizeof_type(struct sema *s, struct node *n)
{
    struct node *operand = n->lhs;
    struct type *t = operand->kind == NODE_TYPE ? operand->type : operand->etype;

    if (t != NULL && !has_gnu_size(s, t)) {     /* an operand of a kind not typed yet is not checked */
        if (t->kind == TY_FUNC)
            return no_type(n->tok, "sizeof can't be applied to a function");
        if (is_incomplete(t) && !(operand->kind == NODE_IDENT && is_completed_array(operand->decl)))
            return no_type(n->tok, "sizeof can't be applied to an incomplete type");
    }
    if ((operand->kind == NODE_DOT || operand->kind == NODE_ARROW) && operand->etype != NULL &&
        operand->decl->lhs != NULL)
        return no_type(n->tok, "sizeof can't be applied to a bit-field");
    return type_basic(s->target->size_type);
}

/*
 * The type of the generic selection n (C11 6.5.1.1): that of the expression
 * of the association it selects, which it links in decl. That is the one
 * whose type is compatible with the controlling expression's, converted as
 * a value is, so const int selects int and char [4] char *; or else the
 * default. Each association's expression is checked, selected or not, and
 * its type is a complete object type, none compatible with another's.
 */
static struct type *generic_type(struct sema *s, struct node *n)
{
    struct node *a, *b, *chosen = NULL, *dflt = NULL;
    struct type *t;
    int ok = 1;

    check_expression(s, n->lhs);
    t = n->lhs->etype != NULL ? converted(n->lhs->etype) : NULL;    /* NULL: nothing is selected */
    for (a = n->rhs; a != NULL; a = a->next) {
        if (a->lhs == NULL) {
            if (dflt != NULL)
                ok = error_at(a->tok, "'_Generic' has a second default, after the one on line %d", dflt->tok.line);
            dflt = a;
        } else {
            check_expression(s, a->lhs);
            if (a->lhs->type->kind == TY_FUNC)
                ok = error_at(a->tok, "a '_Generic' association can't have a function type");
            else if (is_incomplete(a->lhs->type))
                ok = error_at(a->tok, "a '_Generic' association can't have an incomplete type");
            else if (is_variably_modified(s, a->lhs->type))
                ok = error_at(a->tok, "a '_Generic' association can't have a variably modified type");
            for (b = n->rhs; b != a; b = b->next) {
                if (b->lhs != NULL && !is_error(a->lhs->type) && !is_error(b->lhs->type) &&
                    compatible(b->lhs->type, a->lhs->type))
                    ok = error_at(a->tok, "'_Generic' has an association of a type compatible with the one on line %d",
                        b->tok.line);
            }
            if (t != NULL && !is_error(a->lhs->type) && compatible(a->lhs->type, t))
                chosen = a;
        }
        check_expression(s, a->rhs);
    }
    if (t == NULL || !ok)
        return NULL;
    if (chosen == NULL)
        chosen = dflt;
    if (chosen == NULL)
        return no_type(n->tok, "'_Generic' has no association of its controlling expression's type, nor a default");
    n->decl = chosen;
    return chosen->rhs->etype;
}

/*
 * The type of _Alignof n (C11 6.5.3.4), whose operand is a type node: size_t,
 * the target's. Not of a function, nor of an incomplete type, which has no
 * alignment yet; an array's is its elements', so int [n] has one. In GNU C
 * the operand may be an expression, as __alignof__ x, of its type, but not a
 * bit-field, as with sizeof. A name alone is the object's or the function's
 * own alignment, as GCC has it, which a declaration of incomplete type has
 * too: __alignof__ s, with extern struct S s, though not __alignof__ *p. So is
 * a member, as the kernel's __alignof__(tfm->__crt_ctx) of a flexible array.
 */
static struct type *alignof_type(struct sema *s, struct node *n)
{
    struct node *operand = n->lhs;
    struct type *t = operand->kind == NODE_TYPE ? operand->type : operand->etype;

    if ((operand->kind == NODE_DOT || operand->kind == NODE_ARROW) && operand->etype != NULL &&
        operand->decl->lhs != NULL)
        return no_type(n->tok, "_Alignof can't be applied to a bit-field");
    if (t == NULL || is_error(t) || operand->kind == NODE_IDENT || operand->kind == NODE_DOT ||
        operand->kind == NODE_ARROW || has_gnu_size(s, t))
        return type_basic(s->target->size_type);
    if (t->kind == TY_FUNC)
        return no_type(n->tok, "_Alignof can't be applied to a function");
    if (is_incomplete(t))
        return no_type(n->tok, "_Alignof can't be applied to an incomplete type");
    return type_basic(s->target->size_type);
}

/* Is t a floating type (C99 6.2.5): a real floating or a complex one? */
static int is_floating(const struct type *t)
{
    return is_arithmetic(t) && !is_integer(t);
}

/*
 * GNU C: has the union u a member whose type, unqualified, is compatible
 * with the type t of an operand, converted as a value is, as GCC has it? An
 * array is then a pointer to its first element and a function a pointer to
 * it, but no null pointer constant or void * stands in for another pointer.
 */
static int has_member_of_type(struct type *u, struct type *t)
{
    struct node *body = body_of(u->decl), *field;

    if (body == NULL)
        return 0;
    for (field = body->lhs; field != NULL; field = field->next) {
        if (field->kind == NODE_FIELD && compatible(unqualified(field->type), converted(t)))
            return 1;
    }
    return 0;
}

/*
 * The type of the cast n (C99 6.5.4): the type cast to, a value without its
 * qualifiers. It casts to void, which throws any value away, or else from a
 * scalar to a scalar: an array or a function operand is converted to a
 * pointer first, but a struct is no scalar, nor void, which has no value. A
 * pointer and a floating number can't be cast to each other, as an integer
 * can be cast to a pointer and back. GNU C casts a struct or union to its own
 * type too, as GCC has it, which the kernel's (sockptr_t) dst does; and to a
 * union the value of one of its members' types, which it then holds, as the
 * kernel's (union ibs_fetch_ctl)config does. See has_member_of_type.
 */
static struct type *cast_type(const struct sema *s, struct node *n)
{
    struct type *to = unqualified(n->type);
    struct type *from;

    if (to->kind == TY_VOID)
        return to;
    if (s->gnu && (to->kind == TY_STRUCT || to->kind == TY_UNION) && n->lhs->etype != NULL &&
        compatible(to, unqualified(n->lhs->etype)))
        return to;
    if (s->gnu && to->kind == TY_UNION && n->lhs->etype != NULL && has_member_of_type(to, n->lhs->etype))
        return to;
    if (!is_scalar(to))
        return no_type(n->tok, "a cast must be to void or to a scalar type: a number or a pointer");
    if (n->lhs->etype == NULL)  /* an operand of a kind not typed yet */
        return to;
    from = converted(n->lhs->etype);
    if (!is_scalar(from))
        return no_type(n->tok, "a cast needs a scalar operand: a number or a pointer");
    if ((to->kind == TY_PTR && is_floating(from)) || (is_floating(to) && from->kind == TY_PTR))
        return no_type(n->tok, "a pointer and a floating number can't be cast to each other");
    return to;
}

/*
 * The type of the compound literal n (C99 6.5.2.5): the type it names, an
 * lvalue that keeps its qualifiers, as a variable of that type would. It
 * must be an object type, not a function, nor incomplete, but an array of
 * unknown size, which its brace list completes: (int []) { 1, 2 } has 2
 * elements. Counting them waits for the step on initializers, and until then
 * such a literal has no type.
 */
static struct type *compound_type(struct node *n)
{
    struct type *t = n->type;

    if (t->kind == TY_FUNC)
        return no_type(n->tok, "a compound literal can't have a function type");
    if (t->kind == TY_ARRAY && t->size == NULL)
        return NULL;
    if (is_incomplete(t))
        return no_type(n->tok, "a compound literal can't have an incomplete type");
    return t;
}

/*
 * The type of va_arg (C99 7.15.1.1), GCC's __builtin_va_arg: the type asked
 * for, a value without its qualifiers. Its first operand must be a va_list,
 * not converted, and the type a complete object type, which the next argument
 * is read as.
 */
static struct type *va_arg_type(struct node *n)
{
    struct type *t = n->type;

    if (n->lhs->etype != NULL && unqualified(n->lhs->etype)->kind != TY_VA_LIST)
        return no_type(n->tok, "the first operand of va_arg must be a va_list");
    if (t->kind == TY_FUNC)
        return no_type(n->tok, "va_arg can't read a function");
    if (is_incomplete(t))
        return no_type(n->tok, "va_arg can't read an incomplete type");
    return unqualified(t);
}

/*
 * Is the expression n, whose type is known if it can be, an lvalue (C99
 * 6.3.2.1), one that designates an object? A name of a variable or a
 * parameter is one, not of an enumerator, which is a value, nor of a
 * function; so is a string literal, an array of its characters, and *p when
 * p points to an object. a[i], p->x and a compound literal are objects too,
 * and s.x is one when s is: the member of the struct a call returns is not.
 * Parentheses make no node, so (x) is an lvalue as x is. A *p of a kind not
 * typed yet, such as *(c ? p : q), counts as one.
 */
static int is_lvalue(const struct node *n)
{
    /* C99 6.3.2.1p1: no void expression is one; *p is let through, as &*p is p (C99 6.5.3.2p3) */
    if (n->etype != NULL && n->etype->kind == TY_VOID && !(n->kind == NODE_UNARY && n->tok.kind == TOK_STAR))
        return 0;
    switch (n->kind) {
    case NODE_IDENT:
        return n->decl->kind == NODE_VAR || n->decl->kind == NODE_PARAM;
    case NODE_STRING:
    case NODE_INDEX:
    case NODE_ARROW:
    case NODE_COMPOUND:
        return 1;
    case NODE_GENERIC:      /* C11: as what it selects is */
    case NODE_CHOOSE_EXPR:  /* GNU C: so is this */
        return selection(n) != NULL && is_lvalue(selection(n));
    case NODE_UNARY:
        return n->tok.kind == TOK_STAR && (n->etype == NULL || n->etype->kind != TY_FUNC);
    case NODE_DOT:
        return is_lvalue(n->lhs);
    default:
        return 0;
    }
}

/*
 * & takes the address of the lvalue n->lhs (C99 6.5.3.2), which can't be a
 * bit-field, as one may start inside a byte, nor an object declared
 * register, which may have no address; nor a part of one, so &rs.m is out
 * when rs is register, as GCC has it. A member reached through a pointer,
 * p->m or (*p).m, is in another object, which is not a variable's. Returns 0 if
 * n can't take it, once reported.
 */
static int check_address(const struct node *n)
{
    const struct node *operand = n->lhs;

    if ((operand->kind == NODE_DOT || operand->kind == NODE_ARROW) && operand->decl != NULL &&
        operand->decl->lhs != NULL) {
        return error_at(n->tok, "'&' can't take the address of bit-field '%.*s'", operand->decl->tok.len,
            operand->decl->tok.start);
    }
    while (operand->kind == NODE_DOT)
        operand = operand->lhs;
    if (operand->kind == NODE_IDENT && operand->decl->storage.kind == TOK_REGISTER) {
        return error_at(n->tok, "'&' can't take the address of register variable '%.*s'", operand->tok.len,
            operand->tok.start);
    }
    return 1;
}

/*
 * The member of the struct or union t, which is complete, that is const, if
 * it has one (C99 6.3.2.1): its own, or one of a struct or union it holds,
 * anonymous or named, or held in an array, at any depth. A member reached
 * through a pointer is in another object, so struct { const int *p; } has
 * none. NULL if there is none.
 */
static struct node *const_member(const struct sema *s, const struct type *t)
{
    struct node *field, *found;
    const struct type *ft;

    for (field = body_of(t->decl)->lhs; field != NULL; field = field->next) {
        if (field->kind != NODE_FIELD)
            continue;
        ft = field->type;
        while (ft->kind == TY_ARRAY)
            ft = ft->base;
        if (ft->quals & Q_CONST)
            return field;
        if ((ft->kind == TY_STRUCT || ft->kind == TY_UNION) && (found = const_member(s, ft)) != NULL)
            return found;
    }
    return NULL;
}

/*
 * What an assignment, ++ or -- stores into must be a modifiable lvalue (C99
 * 6.3.2.1): not an array, which is never assigned whole; not of incomplete
 * type, which has no size to store; not const; and not a struct or union with
 * a const member, which storing the whole would change. A member's type has
 * its struct's qualifiers, so cs.m is const when cs is. The error points at
 * the operator. Returns 0 after one.
 */
static int check_modifiable(const struct sema *s, const struct node *n)
{
    const struct type *t = n->lhs->etype;
    const struct node *field;

    if (t == NULL)              /* an operand of a kind not typed yet */
        return 1;
    if (t->kind == TY_ARRAY)
        return error_at(n->tok, "'%.*s' can't change an array", n->tok.len, n->tok.start);
    if (is_incomplete(t))
        return error_at(n->tok, "'%.*s' can't change an object of incomplete type", n->tok.len, n->tok.start);
    if (t->quals & Q_CONST)
        return error_at(n->tok, "'%.*s' can't change a const object", n->tok.len, n->tok.start);
    if ((t->kind == TY_STRUCT || t->kind == TY_UNION) && (field = const_member(s, t)) != NULL) {
        return error_at(n->tok, "'%.*s' can't change a %s with a const member, '%.*s'", n->tok.len, n->tok.start,
            tag_kind_name(tag_node_kind(t->kind)), field->tok.len, field->tok.start);
    }
    return 1;
}

/*
 * The operand of an operator that stores into it or takes its address must
 * be an lvalue (C99 6.5.2.4, 6.5.3.1, 6.5.3.2, 6.5.16): the left one of an
 * assignment, that of ++ and --, and that of &, which also takes a function
 * designator, a function's name or *fp, so &f is the function's address. An
 * lvalue stored into must be a modifiable one, and one & takes must have an
 * address. The error points at the operator. GNU C's & takes the name of an
 * object of type void too, as GCC has it, declared extern: the kernel's
 * linker symbols, as extern const void __nosave_begin, are only addresses.
 * Returns 0 after an error.
 */
static int check_lvalue(const struct sema *s, const struct node *n)
{
    const struct node *operand = n->lhs;

    if (operand->etype == NULL)     /* it has an error, already reported */
        return 1;
    if (is_lvalue(operand))
        return n->tok.kind == TOK_AMP ? check_address(n) : check_modifiable(s, n);
    if (n->kind == NODE_ASSIGN)
        return error_at(n->tok, "lvalue required as left operand of assignment");
    if (n->tok.kind == TOK_INC)
        return error_at(n->tok, "lvalue required as increment operand");
    if (n->tok.kind == TOK_DEC)
        return error_at(n->tok, "lvalue required as decrement operand");
    if (s->gnu && n->tok.kind == TOK_AMP && operand->kind == NODE_IDENT && operand->decl->kind == NODE_VAR)
        return check_address(n);
    if (operand->etype->kind != TY_FUNC)
        return error_at(n->tok, "lvalue required as unary '&' operand");
    return 1;
}

/*
 * The type of the unary operator n (C99 6.5.3.2, 6.5.3.3), whose operand has
 * been given its type, and an error if the operand has a type the operator
 * can't take: + and - take an arithmetic operand, ~ an integer, and both give
 * it promoted; ! takes a scalar and gives int. * takes a pointer and gives
 * what it points to; & gives a pointer to its operand's own type, which an
 * array or a function keeps, and the parser has checked that it is one & may
 * take. increment_type gives ++ and --, sizeof_type gives sizeof.
 */
static struct type *unary_type(const struct sema *s, struct node *n)
{
    struct type *t;

    if (n->lhs->etype == NULL)  /* an operand of a kind not typed yet */
        return NULL;
    if (n->tok.kind == TOK_AMP)
        return pointer_to(n->lhs->etype);
    t = operand_type(s, n->lhs);
    switch (n->tok.kind) {
    case TOK_PLUS:
    case TOK_MINUS:
        if (!is_arithmetic(t))
            return no_type(n->tok, "unary '%.*s' needs an arithmetic operand", n->tok.len, n->tok.start);
        return promoted(t);
    case TOK_TILDE:
        if (!is_integer(t))
            return no_type(n->tok, "'~' needs an integer operand");
        return promoted(t);
    case TOK_BANG:
        if (!is_scalar(t))
            return no_type(n->tok, "'!' needs a scalar operand: a number or a pointer");
        return type_basic(TY_INT);
    case TOK_STAR:
        if (t->kind != TY_PTR)
            return no_type(n->tok, "unary '*' needs a pointer operand");
        return t->base;
    default:
        return NULL;
    }
}

/*
 * The type of a name used in an expression, from the node that declares it
 * (C99 6.5.1): a variable's declared type, qualifiers and all; a parameter's
 * as the function sees it, adjusted, so int a[] is int *; a function's, which
 * its node holds as a return type and a list of parameters; and int for an
 * enumerator (C99 6.4.4.3).
 */
static struct type *name_type(struct node *decl)
{
    switch (decl->kind) {
    case NODE_FUNC:
        if (is_error(decl->type))
            return decl->type;
        return func_returning(decl->type, decl->lhs);
    case NODE_PARAM:
        return adjusted(decl->type);
    case NODE_ENUMERATOR:       /* int, or in GNU C a wider type: see check_enumerators */
        return decl->type != NULL ? decl->type : type_basic(TY_INT);
    default:
        return decl->type;
    }
}

/* Is kind one of the unsigned integer types an integer constant may have? */
static int is_unsigned_kind(enum type_kind kind)
{
    return kind == TY_UINT || kind == TY_ULONG || kind == TY_ULLONG;
}

/* How many l a type needs in a suffix to be on a constant's list: 0 for int, 1 for long, 2 for long long. */
static int longs_of(enum type_kind kind)
{
    if (kind == TY_INT || kind == TY_UINT)
        return 0;
    return kind == TY_LONG || kind == TY_ULONG ? 1 : 2;
}

/* The value of the hexadecimal digit c, which may also be a decimal or octal one. */
static unsigned digit_value(char c)
{
    return isdigit((unsigned char)c) ? (unsigned)(c - '0') : (unsigned)(tolower((unsigned char)c) - 'a' + 10);
}

/*
 * The value of the integer constant t, in decimal, octal or hexadecimal, or
 * GNU C's binary, as its digits say, and in *base, if it is not NULL, which of
 * them. A value of more than 64 bits is an error, and *base is then 0. The
 * scanner has checked the digits.
 */
static unsigned long long integer_value(struct token t, unsigned *base)
{
    const char *p = t.start, *end = t.start + t.len;
    unsigned b = 10, d;
    unsigned long long value = 0;

    if (p[0] == '0' && (p[1] == 'x' || p[1] == 'X')) {
        b = 16;
        p += 2;
    } else if (p[0] == '0' && (p[1] == 'b' || p[1] == 'B')) {
        b = 2;
        p += 2;
    } else if (p[0] == '0') {
        b = 8;
    }
    for (; p < end && isxdigit((unsigned char)*p); p++) {
        d = digit_value(*p);
        if (value > (ULLONG_MAX - d) / b) {
            error_at(t, "integer constant '%.*s' is too large for any type", t.len, t.start);
            b = 0;
            break;
        }
        value = value * b + d;
    }
    if (base != NULL)
        *base = b;
    return value;
}

/*
 * The type of the integer constant t (C99 6.4.4.1): the first type, in the
 * order below, that its suffix allows and that holds its value. A suffix of
 * l or ll skips the shorter types, and u the signed ones; without u, a
 * decimal constant never becomes unsigned, but an octal or hexadecimal one
 * may. So 2147483648 is a long where long has 64 bits, and a long long where
 * it has 32. A value that no allowed type holds is an error. The scanner has
 * checked the digits and the suffix.
 */
static struct type *integer_type(struct sema *s, struct token t)
{
    static const enum type_kind kinds[] = { TY_INT, TY_UINT, TY_LONG, TY_ULONG, TY_LLONG, TY_ULLONG };
    const char *p = t.start + t.len, *end = p;
    unsigned base;
    int is_unsigned = 0, longs = 0, bits, size;
    size_t i;
    unsigned long long value = integer_value(t, &base);

    if (base == 0)
        return NULL;
    while (p > t.start && strchr("uUlL", p[-1]) != NULL)    /* back over the suffix */
        p--;
    for (; p < end; p++) {
        if (*p == 'u' || *p == 'U')
            is_unsigned = 1;
        else
            longs++;    /* l, L, or each letter of ll or LL */
    }
    for (bits = 0; value != 0; value >>= 1)    /* the bits value needs */
        bits++;
    for (i = 0; i < ARRAY_SIZE(kinds); i++) {
        if (longs_of(kinds[i]) < longs)
            continue;
        if (is_unsigned && !is_unsigned_kind(kinds[i]))     /* u: the unsigned types only */
            continue;
        if (!is_unsigned && base == 10 && is_unsigned_kind(kinds[i]))   /* decimal: the signed ones only */
            continue;
        size = basic_size(s->target, kinds[i]) * 8;
        if (is_unsigned_kind(kinds[i]) ? bits <= size : bits < size)   /* a signed type's top bit is its sign */
            return type_basic(kinds[i]);
    }
    return no_type(t, "integer constant '%.*s' is too large for any type it may have", t.len, t.start);
}

/*
 * The type of the floating constant t (C99 6.4.4.2): double, or float with an
 * f suffix, long double with l. The suffix is the last character: a
 * hexadecimal constant ends in its exponent's digits, so its last f is never a
 * digit. The scanner has checked the rest.
 */
static struct type *floating_type(struct token t)
{
    char last = t.start[t.len - 1];

    if (last == 'f' || last == 'F')
        return type_basic(TY_FLOAT);
    if (last == 'l' || last == 'L')
        return type_basic(TY_LDOUBLE);
    return type_basic(TY_DOUBLE);
}

/*
 * The number of characters between the quotes of the string literal t (C99
 * 6.4.5), in a literal that is wide if wide is not 0. An escape is one
 * character, however many digits it has. In a wide literal, so is a character
 * written in UTF-8: the bytes after its first one, 10xxxxxx, add none. The
 * scanner has checked the escapes, and joined any line splices. If nul is not
 * NULL, the count stops before the first character whose value is 0, an
 * escape such as \0 or \x00, and *nul says whether there was one.
 */
static size_t string_chars(struct token t, int wide, int *nul)
{
    const char *p = t.start, *end = t.start + t.len - 1;   /* end: the closing quote */
    size_t n;
    int digits, zero;

    if (*p == 'L')
        p++;
    if (nul != NULL)
        *nul = 0;
    for (p++, n = 0; p < end; n++) {
        zero = 0;
        if (*p != '\\') {
            for (p++; wide && p < end && ((unsigned char)*p & 0xc0) == 0x80; p++)
                ;
        } else if (p[1] == 'x') {
            for (p += 2, zero = 1; p < end && isxdigit((unsigned char)*p); p++)
                zero = zero && *p == '0';
        } else if (p[1] >= '0' && p[1] <= '7') {
            for (p++, digits = 0, zero = 1; digits < 3 && *p >= '0' && *p <= '7'; p++, digits++)
                zero = zero && *p == '0';
        } else {
            p += 2;     /* \n, \", and the other simple escapes */
        }
        if (zero && nul != NULL) {
            *nul = 1;
            return n;
        }
    }
    return n;
}

/*
 * The length of the string literal n, as strlen would count it: its
 * characters, all its pieces' joined, before the first whose value is 0. A
 * wide one is no argument of strlen.
 */
static size_t string_length(const struct node *n)
{
    const struct node *part, *parts = n->lhs != NULL ? n->lhs : n;
    size_t len = 0;
    int nul;

    for (part = parts; part != NULL; part = n->lhs != NULL ? part->next : NULL) {
        len += string_chars(part->tok, 0, &nul);
        if (nul)
            break;
    }
    return len;
}

/*
 * An array of n elements of type base, whose size no source text gives: a
 * string's, or one counted from an initializer. Its size is a number node made
 * for it, at where, whose text the dump prints and whose value is known, as an
 * array size's is once checked.
 */
static struct type *sized_array(struct type *base, unsigned long long n, struct token where)
{
    struct node *size;
    char *text = alloc(24);     /* 20 digits at most, for 64 bits */

    format_value(n, 0, text);
    where.kind = TOK_NUMBER;
    where.start = text;
    where.len = (int)strlen(text);
    size = new_leaf(NODE_NUMBER, where);
    size->value_known = 1;
    size->value = n;
    return array_of(base, size);
}

/*
 * The type of the string literal n, one or adjacent ones (C99 6.4.5): an array
 * of char, or of wchar_t if any of them is wide, L"...", of its characters
 * and a '\0', all the literals' joined. The array's size is a number node of
 * its own, which no source text has: "ab" "c" is char [4].
 */
static struct type *string_type(struct sema *s, struct node *n)
{
    struct node *part, *parts = n->lhs != NULL ? n->lhs : n;
    size_t chars = 1;   /* the '\0' */
    int wide = 0;

    for (part = parts; part != NULL; part = n->lhs != NULL ? part->next : NULL) {
        if (part->tok.start[0] == 'L')
            wide = 1;
    }
    for (part = parts; part != NULL; part = n->lhs != NULL ? part->next : NULL)
        chars += string_chars(part->tok, wide, NULL);
    return sized_array(type_basic(wide ? s->target->wchar_type : TY_CHAR), chars, parts->tok);
}

/*
 * What evaluating an expression where C needs an integer constant finds
 * (C99 6.6): no constant; a constant, with its value; or a constant whose
 * value needs what chk doesn't compute yet, the layout of types for sizeof or
 * offsetof, or the value of a floating constant cast to an integer. See
 * ROADMAP.md, "Constant expression design".
 */
enum constness {
    NOT_CONSTANT,
    CONSTANT,
    CONSTANT_LATER
};

/* Is the integer type t signed? An enum is as its integer type is. */
static int is_signed_type(const struct sema *s, const struct type *t)
{
    switch (t->kind) {
    case TY_CHAR:
        return s->target->char_signed;
    case TY_ENUM:
        return is_signed_type(s, type_basic(enum_integer(t)));
    case TY_SCHAR:
    case TY_SHORT:
    case TY_INT:
    case TY_LONG:
    case TY_LLONG:
    case TY_INT128:
        return 1;
    default:
        return 0;
    }
}

/* The width of the integer type t, in bits. */
static int type_bits(const struct sema *s, const struct type *t)
{
    return basic_size(s->target, t->kind == TY_ENUM ? enum_integer(t) : t->kind) * 8;
}

/*
 * The built-ins on the bits of an integer that GCC folds when its argument is
 * a constant, each with its forms for unsigned int or int, for long, and for
 * long long, or for 16, 32 and 64 bits.
 */
static const char *const bit_builtins[] = {
    "__builtin_bswap16", "__builtin_bswap32", "__builtin_bswap64",
    "__builtin_clrsb", "__builtin_clrsbl", "__builtin_clrsbll", "__builtin_clz", "__builtin_clzl",
    "__builtin_clzll", "__builtin_ctz", "__builtin_ctzl", "__builtin_ctzll",
    "__builtin_ffs", "__builtin_ffsl", "__builtin_ffsll", "__builtin_parity", "__builtin_parityl",
    "__builtin_parityll", "__builtin_popcount", "__builtin_popcountl", "__builtin_popcountll"
};

/* Is n a call of one of bit_builtins? */
static int is_bit_builtin(const struct node *n)
{
    size_t i;

    for (i = 0; i < ARRAY_SIZE(bit_builtins); i++) {
        if (is_builtin_call(n, bit_builtins[i]))
            return 1;
    }
    return 0;
}

/*
 * The value of the call n of one of bit_builtins, whose argument's value is
 * a, as GCC folds it: a is converted to the parameter's type, so only the
 * bits of its width count. clz counts the 0 bits above the highest 1, ctz those
 * below the lowest, both the width when a is 0, as GCC 16 has it; clrsb the
 * copies of the sign bit below it; ffs is one
 * more than the lowest 1's place, or 0; popcount counts the 1 bits, parity
 * whether they are odd; bswap reverses the bytes.
 */
static unsigned long long bit_builtin_value(const struct sema *s, const struct node *n, unsigned long long a)
{
    const char *name = n->lhs->decl->tok.start + strlen("__builtin_");
    const struct type *param = n->lhs->decl->lhs->type;     /* a func node's parameters are in lhs */
    unsigned long long r = 0;
    int width = type_bits(s, param), i, ones = 0, low = -1, high = -1;

    for (i = 0; i < width; i++) {      /* only the bits the parameter's type has */
        if (a >> i & 1) {
            ones++;
            high = i;
            if (low < 0)
                low = i;
        }
    }
    if (strncmp(name, "bswap", 5) == 0) {
        for (i = 0; i < width; i += 8)
            r |= (a >> i & 0xff) << (width - 8 - i);
        return r;
    }
    if (strncmp(name, "clrsb", 5) == 0) {
        for (i = width - 2; i >= 0 && (a >> i & 1) == (a >> (width - 1) & 1); i--)
            r++;
        return r;
    }
    if (strncmp(name, "clz", 3) == 0)
        return width - 1 - high;
    if (strncmp(name, "ctz", 3) == 0)
        return low < 0 ? width : low;
    if (strncmp(name, "ffs", 3) == 0)
        return low + 1;
    if (strncmp(name, "parity", 6) == 0)
        return ones & 1;
    return ones;   /* popcount */
}

/*
 * Is n a call of one of GCC's built-ins that ask what kind of number a
 * floating one is, as __builtin_isnan? It gives an int.
 */
static int is_floating_test(const struct node *n)
{
    static const char *const names[] = {
        "__builtin_isfinite", "__builtin_isinf", "__builtin_isinf_sign", "__builtin_isnan", "__builtin_isnormal",
        "__builtin_signbit"
    };
    size_t i;

    for (i = 0; i < ARRAY_SIZE(names); i++) {
        if (is_builtin_call(n, names[i]))
            return 1;
    }
    return 0;
}

/*
 * Is n a call of one of GCC's built-ins that give an infinity, as
 * __builtin_inf does, or a NaN whose bits a string says, as __builtin_nan ("")
 * does? It is then a constant, but for a NaN of a string that is no literal.
 */
static int is_floating_constant_call(const struct node *n)
{
    static const char *const infinities[] = {
        "__builtin_huge_val", "__builtin_huge_valf", "__builtin_huge_vall", "__builtin_inf", "__builtin_inff",
        "__builtin_infl"
    };
    size_t i;

    for (i = 0; i < ARRAY_SIZE(infinities); i++) {
        if (is_builtin_call(n, infinities[i]))
            return 1;
    }
    return (is_builtin_call(n, "__builtin_nan") || is_builtin_call(n, "__builtin_nanf") ||
        is_builtin_call(n, "__builtin_nanl")) && n->rhs != NULL && n->rhs->kind == NODE_STRING;
}

/*
 * The value v converted to the integer type t (C99 6.3.1.2, 6.3.1.3): kept in
 * as many bits as t has and extended as t's values are, so that the 64 bits
 * hold the same number. To _Bool, anything but 0 is 1; to an unsigned type
 * the value wraps; to a signed one too narrow for it, GCC keeps the low bits.
 */
static unsigned long long converted_value(const struct sema *s, unsigned long long v, const struct type *t)
{
    if (t->kind == TY_BOOL)
        return v != 0;
    return cut(v, type_bits(s, t), is_signed_type(s, t));
}

/* Is v, a value of the integer type t, below 0? */
static int is_negative_value(const struct sema *s, unsigned long long v, const struct type *t)
{
    return is_signed_type(s, t) && v >> 63 != 0;
}

/* The magnitude of v, a value of the integer type t: |v|. */
static unsigned long long magnitude(const struct sema *s, unsigned long long v, const struct type *t)
{
    return is_negative_value(s, v, t) ? -v : v;
}

/*
 * Is a value that C doesn't allow in a constant (C99 6.6p4), such as one that
 * overflows or a division by zero, an error here? Not where it is not
 * evaluated, as in 0 && 1 / 0, where only the form counts; nor while quiet,
 * where it makes the expression no constant instead.
 */
static int reports_value_error(struct sema *s)
{
    if (s->unevaluated)
        return 0;
    if (s->quiet) {
        s->failed = 1;
        return 0;
    }
    return 1;
}

/* C99 6.6: a constant must be a value its type has, and n's, of the signed type t, isn't. */
static void overflow_error(struct sema *s, const struct node *n, const struct type *t)
{
    if (reports_value_error(s))
        error_at(n->tok, "the value of '%.*s' overflows its type, '%s'", n->tok.len, n->tok.start, type_name(t));
}

/*
 * The value of the magnitude m with the sign negative, in the signed type t,
 * or an error at n if t can't hold it: its values go from -2^(w-1) to
 * 2^(w-1) - 1, for its width w. overflow says that m needed more than 64 bits.
 */
static unsigned long long signed_value(struct sema *s, const struct node *n, unsigned long long m, int negative,
    int overflow, const struct type *t)
{
    unsigned long long limit = 1ULL << (type_bits(s, t) - 1);   /* 2^(w-1) */

    if (!negative)
        limit--;
    if (overflow || m > limit)
        overflow_error(s, n, t);
    return negative ? -m : m;
}

/*
 * The value of the character constant t (C99 6.4.4.4): its character's code,
 * a byte for a plain one, as a char: '\xff' is -1 where char is signed; and
 * for L'x' the character written in UTF-8, as a wchar_t. One of several
 * characters, 'ab', is GCC's: each byte shifted in from the right, as an int.
 */
static unsigned long long char_value(const struct sema *s, struct token t)
{
    const char *p = t.start, *end = t.start + t.len - 1;   /* end: the closing quote */
    int wide = 0, digits, chars = 0, extra;
    unsigned long c;
    unsigned long long v = 0;

    if (*p == 'L') {
        wide = 1;
        p++;
    }
    for (p++; p < end; chars++) {
        if (*p != '\\') {
            c = (unsigned char)*p++;
            if (wide && c >= 0xc0) {    /* UTF-8: the bits of the bytes that follow, 10xxxxxx */
                extra = c >= 0xf0 ? 3 : c >= 0xe0 ? 2 : 1;
                c &= 0x3f >> extra;
                for (; extra > 0 && p < end; extra--)
                    c = c << 6 | ((unsigned char)*p++ & 0x3f);
            }
        } else if (p[1] == 'x') {
            for (p += 2, c = 0; p < end && isxdigit((unsigned char)*p); p++)
                c = c * 16 + digit_value(*p);
        } else if (p[1] >= '0' && p[1] <= '7') {
            for (p++, c = 0, digits = 0; digits < 3 && *p >= '0' && *p <= '7'; p++, digits++)
                c = c * 8 + (unsigned long)(*p - '0');
        } else {
            c = (unsigned long)(unsigned char)p[1];
            switch (p[1]) {
            case 'a': c = 7; break;
            case 'b': c = 8; break;
            case 'f': c = 12; break;
            case 'n': c = 10; break;
            case 'r': c = 13; break;
            case 't': c = 9; break;
            case 'v': c = 11; break;
            case 'e': case 'E': c = 27; break;  /* GNU C's escape character */
            }
            p += 2;
        }
        v = wide ? c : v << 8 | (c & 0xff);
    }
    if (wide)
        return converted_value(s, v, type_basic(s->target->wchar_type));
    if (chars == 1)
        return converted_value(s, v, type_basic(TY_CHAR));
    return converted_value(s, v, type_basic(TY_INT));
}

unsigned long long character_value(const struct target *target, struct token t)
{
    struct sema s = { 0 };

    s.target = target;
    return char_value(&s, t);
}

static enum constness evaluate(struct sema *s, const struct node *n, unsigned long long *v);
static enum constness evaluate_constant(struct sema *s, const struct node *n, unsigned long long *v);
static enum constness offsetof_value(struct sema *s, const struct node *n, unsigned long long *v);

/*
 * What kind of constant an initializer is (C99 6.6p7-9): an arithmetic
 * constant, which may hold floating constants and casts between arithmetic
 * types, a null pointer constant among them; or an address constant, the
 * address of an object of static storage duration or of a function, give or
 * take an integer constant, or an integer constant cast to a pointer.
 */
enum init_constness {
    NO_CONSTANT,
    ARITHMETIC_CONSTANT,
    ADDRESS_CONSTANT
};

static enum init_constness init_constant(struct sema *s, const struct node *n);
static enum init_constness condition_constant(struct sema *s, const struct node *n, unsigned long long *v, int *known);

/* Does the list of attribute nodes attrs have one with the name of the attribute node a? */
static int has_attribute_in(const struct node *attrs, const struct node *a)
{
    struct token name = bare_attribute(a->tok), t;

    for (; attrs != NULL; attrs = attrs->next) {
        t = bare_attribute(attrs->tok);
        if (t.len == name.len && strncmp(t.start, name.start, (size_t)name.len) == 0)
            return 1;
    }
    return 0;
}

/*
 * Has what GNU C's __builtin_has_attribute n asks about the attribute it
 * names, as far as chk can tell? What a name declares, in any declaration of
 * it so far, or a member; else the struct, union or enum the type, or the
 * expression's, is.
 */
static int is_attribute_known(const struct node *n)
{
    const struct node *what = n->lhs, *d;
    const struct type *t = what->kind == NODE_TYPE ? what->type : what->etype;

    if (what->kind == NODE_IDENT) {
        for (d = what->decl; d != NULL; d = d->redeclares) {
            if (has_attribute_in(d->attrs, n->rhs))
                return 1;
        }
    }
    if ((what->kind == NODE_DOT || what->kind == NODE_ARROW) && what->decl != NULL &&
        has_attribute_in(what->decl->attrs, n->rhs))
        return 1;
    return t != NULL && is_tagged(t) && t->decl != NULL && has_attribute_in(t->decl->attrs, n->rhs);
}

/*
 * The type of GNU C's __builtin_choose_expr n: that of the operand its first,
 * an integer constant expression, chooses, the second if it isn't 0, else the
 * third, which it links in decl. As GCC has it, neither is converted, so the
 * choice is an lvalue, or a constant, if what it chooses is. Where the
 * condition's value waits for the layout of structs, nothing is chosen yet,
 * and the type is the second's.
 */
static struct type *choose_type(struct sema *s, struct node *n)
{
    unsigned long long v;

    check_expression(s, n->lhs);
    check_expression(s, n->rhs);
    check_expression(s, n->els);
    if (n->lhs->etype == NULL)
        return n->rhs->etype;
    if (!is_integer(converted(n->lhs->etype)))
        return no_type(n->tok, "the condition of '__builtin_choose_expr' must be an integer");
    switch (evaluate_constant(s, n->lhs, &v)) {
    case NOT_CONSTANT:
        return no_type(n->tok, "the condition of '__builtin_choose_expr' must be a constant");
    case CONSTANT_LATER:
        return n->rhs->etype;
    case CONSTANT:
        break;
    }
    n->decl = v == 0 ? n->els : n->rhs;
    return n->decl->etype;
}

/*
 * The value of the binary operator n whose operands are a and b, already
 * evaluated, in n's type t: the arithmetic and bitwise operators compute in
 * it, the operands converted to it, and its signed values must not overflow;
 * a shift computes in the promoted left operand's, by a count that must be
 * below its width and not negative. In GNU C a left shift of a signed value
 * moves its bits, as GCC's manual has it, so 1 << 31 is INT_MIN and -1 << 1
 * is -2: the kernel's flags are made so.
 */
static unsigned long long binary_value(struct sema *s, const struct node *n, unsigned long long a, unsigned long long b)
{
    const struct type *t = n->etype, *rt;
    int sa, sb, overflow, count;
    unsigned long long q;

    if (n->tok.kind == TOK_SHL || n->tok.kind == TOK_SHR) {
        rt = promoted(converted(n->rhs->etype));
        if (is_negative_value(s, b, rt) || b >= (unsigned)type_bits(s, t)) {
            if (reports_value_error(s))
                error_at(n->tok, "a shift by a count that is negative or not below the width of '%s'", type_name(t));
            return 0;
        }
        count = (int)b;
        if (n->tok.kind == TOK_SHR) {
            if (is_negative_value(s, a, t))     /* GCC's: copies of the sign come in */
                return ~(~a >> count);
            return a >> count;
        }
        if (!is_signed_type(s, t) || s->gnu)
            return converted_value(s, a << count, t);
        if (is_negative_value(s, a, t)) {
            if (reports_value_error(s))
                error_at(n->tok, "a left shift of a negative value");
            return 0;
        }
        q = a << count;
        return signed_value(s, n, q, 0, (q >> count) != a, t);
    }
    a = converted_value(s, a, t);
    b = converted_value(s, b, t);
    if ((n->tok.kind == TOK_SLASH || n->tok.kind == TOK_PERCENT) && b == 0) {
        if (reports_value_error(s))
            error_at(n->tok, "division by zero in a constant expression");
        return 0;      /* not evaluated: any value will do */
    }
    if (!is_signed_type(s, t)) {
        switch (n->tok.kind) {
        case TOK_PLUS:
            return converted_value(s, a + b, t);
        case TOK_MINUS:
            return converted_value(s, a - b, t);
        case TOK_STAR:
            return converted_value(s, multiply(a, b, NULL), t);
        case TOK_SLASH:
            return a / b;
        case TOK_PERCENT:
            return a % b;
        default:
            break;
        }
    } else if (n->tok.kind == TOK_PLUS || n->tok.kind == TOK_MINUS) {
        q = n->tok.kind == TOK_PLUS ? a + b : a - b;
        if (type_bits(s, t) < 64) {     /* both fit in fewer bits, so q is exact: does t hold it? */
            overflow = q != converted_value(s, q, t);
        } else {        /* 64 bits: adding two of one sign, or a - b of two, gives one of the other */
            sa = (int)(a >> 63);
            sb = (int)(b >> 63) != (n->tok.kind == TOK_MINUS);
            overflow = sa == sb && (int)(q >> 63) != sa;
        }
        if (overflow)
            overflow_error(s, n, t);
        return q;
    } else if (n->tok.kind == TOK_STAR || n->tok.kind == TOK_SLASH || n->tok.kind == TOK_PERCENT) {
        sa = is_negative_value(s, a, t);
        sb = is_negative_value(s, b, t);
        if (n->tok.kind == TOK_STAR) {
            q = multiply(magnitude(s, a, t), magnitude(s, b, t), &overflow);
            return signed_value(s, n, q, sa != sb, overflow, t);
        }
        a = magnitude(s, a, t);
        b = magnitude(s, b, t);
        q = a / b;      /* toward zero (C99 6.5.5) */
        if (n->tok.kind == TOK_PERCENT)
            return sa ? -(a % b) : a % b;     /* a % b has a's sign */
        return signed_value(s, n, q, sa != sb, 0, t);
    }
    switch (n->tok.kind) {
    case TOK_AMP:
        return a & b;
    case TOK_PIPE:
        return a | b;
    default:    /* TOK_CARET */
        return a ^ b;
    }
}

/*
 * Compare a and b, the values of the comparison n's operands, in the type
 * both are converted to (C99 6.5.8, 6.5.9): 1 if the comparison holds, else 0.
 */
static int compare_values(struct sema *s, const struct node *n, unsigned long long a, unsigned long long b)
{
    const struct type *t = arithmetic_type(s, converted(n->lhs->etype), converted(n->rhs->etype));
    int c;

    a = converted_value(s, a, t);
    b = converted_value(s, b, t);
    if (is_signed_type(s, t)) {         /* with the sign bit flipped, the order is the unsigned one */
        a ^= 1ULL << 63;
        b ^= 1ULL << 63;
    }
    c = (a > b) - (a < b);
    switch (n->tok.kind) {
    case TOK_LT:
        return c < 0;
    case TOK_GT:
        return c > 0;
    case TOK_LE:
        return c <= 0;
    case TOK_GE:
        return c >= 0;
    case TOK_EQ:
        return c == 0;
    default:    /* TOK_NE */
        return c != 0;
    }
}

/*
 * The operand n of && or ||, as a truth value in *truth: what an integer
 * constant's value says, 0 or not.
 */
static enum constness evaluate_truth(struct sema *s, const struct node *n, int *truth)
{
    unsigned long long v;
    enum constness c = evaluate(s, n, &v);

    *truth = c == CONSTANT && v != 0;
    return c;
}

static int is_comparison(enum token_kind k)
{
    return k == TOK_LT || k == TOK_GT || k == TOK_LE || k == TOK_GE || k == TOK_EQ || k == TOK_NE;
}

/*
 * GNU C: the address the pointer n is, if it is made of an integer constant,
 * as (int *) -1 or (void *) 0 is, into *v, the address as an unsigned number
 * as wide as a pointer: CONSTANT then, as evaluate has it; else NOT_CONSTANT.
 * A null pointer constant is 0.
 */
static enum constness integer_address(struct sema *s, const struct node *n, unsigned long long *v)
{
    enum constness c;
    const struct type *from;

    if (n->kind == NODE_CAST && n->lhs->etype == NULL)
        return CONSTANT_LATER;
    if (n->kind == NODE_CAST) {
        from = converted(n->lhs->etype);
        if (from->kind == TY_PTR)
            return integer_address(s, n->lhs, v);
        c = evaluate(s, n->lhs, v);     /* an integer: a cast takes no other number to a pointer */
        if (c == CONSTANT)
            *v = cut(*v, 8 * (int)basic_size(s->target, TY_PTR), 0);
        return c;
    }
    if (n->etype != NULL && is_integer(converted(n->etype)) && is_null_pointer_constant(s, n)) {
        *v = 0;
        return CONSTANT;
    }
    return NOT_CONSTANT;
}

/*
 * GNU C: the comparison n of two pointers made of integer constants, as GCC
 * folds it, as an unsigned comparison of their addresses: the kernel's
 * is_signed_type compares (T) -1 < (T) 1 for any type T, a pointer too.
 */
static enum constness address_comparison(struct sema *s, const struct node *n, unsigned long long *v)
{
    unsigned long long a, b;
    enum constness ca, cb;
    int cmp;

    ca = integer_address(s, n->lhs, &a);
    cb = integer_address(s, n->rhs, &b);
    if (ca == NOT_CONSTANT || cb == NOT_CONSTANT)
        return NOT_CONSTANT;
    if (ca == CONSTANT_LATER || cb == CONSTANT_LATER)
        return CONSTANT_LATER;
    cmp = (a > b) - (a < b);
    switch (n->tok.kind) {
    case TOK_LT:
        *v = cmp < 0;
        break;
    case TOK_GT:
        *v = cmp > 0;
        break;
    case TOK_LE:
        *v = cmp <= 0;
        break;
    case TOK_GE:
        *v = cmp >= 0;
        break;
    case TOK_EQ:
        *v = cmp == 0;
        break;
    default:
        *v = cmp != 0;
        break;
    }
    return CONSTANT;
}

/* Does the comparison n, in GNU C, compare pointers, which address_comparison may fold? */
static int is_address_comparison(const struct sema *s, const struct node *n)
{
    return s->gnu && n->kind == NODE_BINARY && is_comparison(n->tok.kind) && n->lhs->etype != NULL &&
        n->rhs->etype != NULL && (converted(n->lhs->etype)->kind == TY_PTR || converted(n->rhs->etype)->kind == TY_PTR);
}

/*
 * Evaluate the operand n of a constant that is not evaluated, the right one
 * of 0 && x or the arm ?: doesn't take: it must still be built of constants
 * (C99 6.6p6), but its value is no matter, so a division by zero in it is
 * fine, and so is a comma (C99 6.6p3). In GNU C it may be anything, as GCC
 * folds it away, so 1 ? 4 : x is 4, as the kernel's _IOC_TYPECHECK has it in
 * a case value; though not in an array size, which GCC makes variable then.
 */
static enum constness evaluate_unevaluated(struct sema *s, const struct node *n)
{
    unsigned long long v;
    enum constness c;

    if (s->gnu && s->array_size == 0)
        return CONSTANT;
    s->unevaluated++;
    c = evaluate(s, n, &v);
    s->unevaluated--;
    return c;
}

/*
 * Evaluate n, an expression that has been given its type, as an integer
 * constant expression (C99 6.6), into *v if it is a constant whose value is
 * known; see enum constness. A value that C doesn't allow, such as one that
 * overflows or a division by zero, is an error at its operator: see
 * reports_value_error.
 */
static enum constness evaluate(struct sema *s, const struct node *n, unsigned long long *v)
{
    unsigned long long a, b;
    enum constness ca, cb;
    int truth;
    const struct type *t;

    if (n->etype == NULL)       /* it has an error, already reported: not another for what it isn't */
        return CONSTANT_LATER;
    /* GNU C's __int128 is wider than the 64 bits chk computes in: its values wait */
    if (n->etype != NULL && (n->etype->kind == TY_INT128 || n->etype->kind == TY_UINT128))
        return CONSTANT_LATER;
    switch (n->kind) {
    case NODE_NUMBER:
        if (n->etype == NULL || !is_integer(n->etype))
            return NOT_CONSTANT;    /* a floating constant is one only under a cast */
        *v = converted_value(s, integer_value(n->tok, NULL), n->etype);
        return CONSTANT;
    case NODE_CHAR:
        *v = char_value(s, n->tok);
        return CONSTANT;
    case NODE_IDENT:
        if (n->decl->kind != NODE_ENUMERATOR)
            return NOT_CONSTANT;
        if (!n->decl->value_known)      /* one after a sizeof, whose value waits for the layout of types */
            return CONSTANT_LATER;
        *v = n->decl->value;
        return CONSTANT;
    case NODE_OFFSETOF:
        return offsetof_value(s, n, v);
    case NODE_GENERIC:              /* C11: a constant if what it selects is */
        return n->decl != NULL ? evaluate(s, n->decl->rhs, v) : NOT_CONSTANT;
    case NODE_CHOOSE_EXPR:          /* GNU C: so is this, once known */
        return selection(n) != NULL ? evaluate(s, selection(n), v) : CONSTANT_LATER;
    case NODE_HAS_ATTRIBUTE:
        /*
         * GNU C: 1 where chk finds the attribute. Else it may still come
         * through a typedef, which chk doesn't keep, and arguments, as in
         * aligned(16), are compared as GCC has it for each attribute, which
         * chk doesn't do yet: the value waits, as a sizeof's of a struct does.
         */
        if (n->rhs->lhs == NULL && is_attribute_known(n)) {
            *v = 1;
            return CONSTANT;
        }
        return CONSTANT_LATER;
    case NODE_TYPES_COMPATIBLE:     /* qualifiers at the top, and on an array's elements, don't count */
        *v = compatible(without_quals(n->lhs->type), without_quals(n->rhs->type));
        return CONSTANT;
    case NODE_CAST:
        if (!is_integer(n->etype))
            return NOT_CONSTANT;
        if (s->gnu && s->array_size == 0 && n->lhs->etype != NULL && converted(n->lhs->etype)->kind == TY_PTR) {
            ca = integer_address(s, n->lhs, &a);    /* (unsigned long) SEND_SIG_NOINFO, folded as GCC has it */
            if (ca == CONSTANT)     /* GCC sign-extends a pointer to a wider integer */
                *v = converted_value(s, cut(a, 8 * (int)basic_size(s->target, TY_PTR), 1), n->etype);
            return ca;
        }
        if (n->lhs->kind == NODE_NUMBER && n->lhs->etype != NULL && !is_integer(n->lhs->etype))
            return CONSTANT_LATER;      /* (int) 3.5: a floating constant's value isn't read yet */
        ca = evaluate(s, n->lhs, &a);
        if (ca == CONSTANT)
            *v = converted_value(s, a, n->etype);
        return ca;
    case NODE_UNARY:
        t = n->lhs->kind == NODE_TYPE ? n->lhs->type : n->lhs->etype;
        if (n->tok.kind == TOK_SIZEOF && t != NULL && is_variably_modified(s, t))
            return NOT_CONSTANT;        /* the size of a variable length array is known only as it runs */
        if (n->tok.kind == TOK_SIZEOF && known_size(s, t, v))
            return CONSTANT;
        if (n->tok.kind == TOK_ALIGNOF && alignof_value(s, n, v))
            return CONSTANT;
        if (n->tok.kind == TOK_SIZEOF || n->tok.kind == TOK_ALIGNOF)
            return CONSTANT_LATER;      /* the sizes of structs, and alignments, wait for their layout */
        if (n->etype == NULL || !is_integer(n->etype))
            return NOT_CONSTANT;
        ca = evaluate(s, n->lhs, &a);
        if (ca != CONSTANT)
            return ca;
        switch (n->tok.kind) {
        case TOK_PLUS:
            *v = converted_value(s, a, n->etype);
            return CONSTANT;
        case TOK_MINUS:
            a = converted_value(s, a, n->etype);
            if (!is_signed_type(s, n->etype))
                *v = converted_value(s, -a, n->etype);
            else
                *v = signed_value(s, n, magnitude(s, a, n->etype), !is_negative_value(s, a, n->etype), 0, n->etype);
            return CONSTANT;
        case TOK_TILDE:
            *v = converted_value(s, ~converted_value(s, a, n->etype), n->etype);
            return CONSTANT;
        case TOK_BANG:
            *v = a == 0;
            return CONSTANT;
        default:        /* & and * give no integer constant */
            return NOT_CONSTANT;
        }
    case NODE_BINARY:
        if (is_address_comparison(s, n))
            return address_comparison(s, n, v);
        if (n->tok.kind == TOK_COMMA) {
            if (!s->unevaluated)
                return NOT_CONSTANT;
            ca = evaluate(s, n->lhs, &a);
            cb = evaluate(s, n->rhs, &b);
            return ca == NOT_CONSTANT || cb == NOT_CONSTANT ? NOT_CONSTANT : CONSTANT_LATER;
        }
        if (n->tok.kind == TOK_ANDAND || n->tok.kind == TOK_OROR) {
            ca = evaluate_truth(s, n->lhs, &truth);
            if (ca == NOT_CONSTANT)
                return NOT_CONSTANT;
            if (ca == CONSTANT && truth == (n->tok.kind == TOK_OROR)) {     /* 1 || x and 0 && x */
                *v = truth;
                return evaluate_unevaluated(s, n->rhs) == NOT_CONSTANT ? NOT_CONSTANT : CONSTANT;
            }
            cb = evaluate_truth(s, n->rhs, &truth);
            if (cb == NOT_CONSTANT && ca == CONSTANT_LATER && s->gnu && s->array_size == 0)
                return CONSTANT_LATER;      /* GNU C: the left operand's value may leave x unevaluated */
            if (cb == NOT_CONSTANT || ca == CONSTANT_LATER || cb == CONSTANT_LATER)
                return cb == NOT_CONSTANT ? NOT_CONSTANT : CONSTANT_LATER;
            *v = truth;
            return CONSTANT;
        }
        if (n->etype == NULL || !is_integer(n->etype) || !is_integer(converted(n->lhs->etype)) ||
            !is_integer(converted(n->rhs->etype)))
            return NOT_CONSTANT;
        ca = evaluate(s, n->lhs, &a);
        cb = evaluate(s, n->rhs, &b);
        if (ca == NOT_CONSTANT || cb == NOT_CONSTANT)
            return NOT_CONSTANT;
        if (ca == CONSTANT_LATER || cb == CONSTANT_LATER)
            return CONSTANT_LATER;
        switch (n->tok.kind) {
        case TOK_LT:
        case TOK_GT:
        case TOK_LE:
        case TOK_GE:
        case TOK_EQ:
        case TOK_NE:
            *v = compare_values(s, n, a, b);
            break;
        default:
            *v = binary_value(s, n, a, b);
            break;
        }
        return CONSTANT;
    case NODE_COND:     /* the operand it takes, converted to its type */
        if (n->etype == NULL || !is_integer(n->etype))
            return NOT_CONSTANT;
        ca = evaluate_truth(s, n->lhs, &truth);
        if (ca == NOT_CONSTANT)
            return NOT_CONSTANT;
        if (ca == CONSTANT) {
            /* GNU C: on __builtin_constant_p, as GCC has it, the arm not taken may be anything */
            if (!is_builtin_call(n->lhs, "__builtin_constant_p") &&
                evaluate_unevaluated(s, truth ? n->els : middle(n)) == NOT_CONSTANT)
                return NOT_CONSTANT;
            cb = evaluate(s, truth ? middle(n) : n->els, &a);
            if (cb == CONSTANT)
                *v = converted_value(s, a, n->etype);
            return cb;
        }
        ca = evaluate(s, middle(n), &a);
        cb = evaluate(s, n->els, &b);
        /* GNU C: the arm not taken may be anything, and which is taken waits for the layout */
        if (s->gnu && s->array_size == 0)
            return ca == NOT_CONSTANT && cb == NOT_CONSTANT ? NOT_CONSTANT : CONSTANT_LATER;
        return ca == NOT_CONSTANT || cb == NOT_CONSTANT ? NOT_CONSTANT : CONSTANT_LATER;
    case NODE_CALL:     /* GNU C: one of the built-ins GCC folds */
        if (is_builtin_call(n, "__builtin_constant_p") && n->rhs != NULL) {
            *v = n->rhs->kind == NODE_STRING || init_constant(s, n->rhs) == ARITHMETIC_CONSTANT;
            return CONSTANT;
        }
        if (is_builtin_call(n, "__builtin_strlen") && n->rhs != NULL && n->rhs->kind == NODE_STRING) {
            *v = string_length(n->rhs);
            return CONSTANT;
        }
        if (is_floating_test(n))        /* a floating constant's value isn't read yet */
            return init_constant(s, n->rhs) == ARITHMETIC_CONSTANT ? CONSTANT_LATER : NOT_CONSTANT;
        if (!is_bit_builtin(n) || n->rhs == NULL)
            return NOT_CONSTANT;
        ca = evaluate(s, n->rhs, &a);
        if (ca == CONSTANT)
            *v = converted_value(s, bit_builtin_value(s, n, a), n->etype);
        return ca;
    default:
        return NOT_CONSTANT;
    }
}

/*
 * Evaluate n where C needs an integer constant. One with a value C doesn't
 * allow, reported by then, has a value that isn't known, so that no error comes
 * of the one it was given to go on with.
 */
static enum constness evaluate_constant(struct sema *s, const struct node *n, unsigned long long *v)
{
    int errors = error_count();
    enum constness c = evaluate(s, n, v);

    return c == CONSTANT && error_count() > errors ? CONSTANT_LATER : c;
}

/*
 * The value of offsetof n, in *v: the offset of the member its path ends at,
 * the sum of each member's in the one before, and of each index times the
 * size of its array's elements. CONSTANT_LATER while a layout it needs isn't
 * known; an index that is no constant makes no constant either, as in GCC.
 */
static enum constness offsetof_value(struct sema *s, const struct node *n, unsigned long long *v)
{
    const struct type *t = n->type;
    const struct node *d;
    struct node *body;
    unsigned long long bits = 0, index, size;
    enum constness c;
    int overflow;

    for (d = n->lhs; d != NULL; d = d->next) {
        if (d->lhs == NULL) {
            if (!is_laid_out(t) || (body = body_of(t->decl)) == NULL || !member_offset(s, body->lhs, d->decl, &bits))
                return CONSTANT_LATER;
            t = d->decl->type;
        } else {
            c = evaluate(s, d->lhs, &index);
            if (c != CONSTANT)
                return c;
            if (!known_size(s, t->base, &size))
                return CONSTANT_LATER;
            bits += multiply(index, size, &overflow) << 3;
            t = t->base;
        }
    }
    *v = bits >> 3;
    return CONSTANT;
}

/*
 * The name n is used, and nothing declares it: an error the first time in a
 * function, or in a declaration at file scope, as each further use would only
 * say the same.
 */
static void report_undeclared(struct sema *s, struct node *n)
{
    size_t i;

    for (i = 0; i < s->nundeclared; i++) {
        if (s->undeclared[i]->tok.name == n->tok.name)
            return;
    }
    s->undeclared = add_node(s->undeclared, &s->nundeclared, n);
    error_at(n->tok, "'%.*s' undeclared", n->tok.len, n->tok.start);
}

/*
 * An expression, and the expressions and types inside it. An initializer's
 * brace list is one too, with its designations, so that a designator's index,
 * [i] = 1, is reached. An expression with an error, or one that uses what was
 * declared with one, gets no type: whatever takes it as an operand then has
 * nothing to say about it, and has no type either.
 */
static void check_expression(struct sema *s, struct node *n)
{
    int outer;

    switch (n->kind) {
    case NODE_IDENT:
        /* C99 6.5.1: a name is an expression only if it is declared; C89 took an undeclared f() as a function */
        if (n->decl == NULL) {
            report_undeclared(s, n);
            break;
        }
        if (n->decl->is_func_name && n->decl->type->size == NULL && s->function != NULL) {
            /* C99 6.4.2.2: static const char __func__[] = "name"; its size is the name's, with its '\0' */
            n->decl->type = sized_array(n->decl->type->base, s->function->tok.len + 1,
                n->decl->tok);
        }
        n->etype = name_type(n->decl);
        /* a name of internal linkage: declared at file scope or extern, not a block's static object */
        if ((n->decl->kind == NODE_FUNC || (n->decl->kind == NODE_VAR &&
            (n->decl->file_scope || n->decl->storage.kind == TOK_EXTERN))) && is_internal(n->decl))
            note_inline_use(s, n);
        break;
    case NODE_NUMBER:
        if (n->tok.kind == TOK_NUMBER)
            n->etype = integer_type(s, n->tok);
        else
            n->etype = floating_type(n->tok);
        break;
    case NODE_CHAR:
        /* C99 6.4.4.4: 'x' is an int, and L'x' a wchar_t, which the target names */
        n->etype = type_basic(n->tok.start[0] == 'L' ? s->target->wchar_type : TY_INT);
        break;
    case NODE_STRING:
        n->etype = string_type(s, n);
        break;
    case NODE_STMT_EXPR:
        n->etype = statement_expression_type(s, n);
        break;
    case NODE_UNARY:
        check_expression(s, n->lhs);
        if ((n->tok.kind == TOK_INC || n->tok.kind == TOK_DEC || n->tok.kind == TOK_AMP) && !check_lvalue(s, n))
            break;
        if (n->tok.kind == TOK_INC || n->tok.kind == TOK_DEC)
            n->etype = increment_type(s, n);
        else if (n->tok.kind == TOK_SIZEOF)
            n->etype = sizeof_type(s, n);
        else if (n->tok.kind == TOK_ALIGNOF)
            n->etype = alignof_type(s, n);
        else
            n->etype = unary_type(s, n);
        break;
    case NODE_POSTFIX:
        check_expression(s, n->lhs);
        if (check_lvalue(s, n))
            n->etype = increment_type(s, n);
        break;
    case NODE_ASSIGN:
        check_expression(s, n->lhs);
        check_expression(s, n->rhs);
        if (check_lvalue(s, n))
            n->etype = assignment_type(s, n);
        break;
    case NODE_BINARY:
        check_expression(s, n->lhs);
        check_expression(s, n->rhs);
        n->etype = binary_type(s, n);
        break;
    case NODE_TYPE:
    case NODE_CAST:
    case NODE_COMPOUND:
    case NODE_VA_ARG:
    case NODE_OFFSETOF:
        if (n->def != NULL)     /* sizeof (struct S { int a[N]; }) */
            check_declaration(s, n->def);
        resolve_types(s, n->type);
        check_shape(s, n);
        if (!check_type(s, n->type))
            fail_type(n);
        if (n->lhs != NULL)
            check_expressions(s, n->lhs);
        if (is_error(n->type))      /* no type to cast to, or to read */
            break;
        if (n->kind == NODE_CAST)
            n->etype = cast_type(s, n);
        if (n->kind == NODE_COMPOUND) {
            n->etype = compound_type(n);
            if (n->etype == NULL && !(n->type->kind == TY_ARRAY && n->type->size == NULL))
                break;
            if (is_variable_length_array(s, n->type)) {     /* C99 6.5.2.5p1 */
                n->etype = no_type(n->tok, "a compound literal can't have a variable length array type");
                break;
            }
            outer = s->constant_init;
            s->constant_init = s->file_scope;   /* at file scope, it lives as long as the program */
            n->type = fill_braced(s, n->type, n->lhs, NULL);    /* (int []) { 1, 2 } is an int [2] */
            s->constant_init = outer;
            n->etype = compound_type(n);
        }
        else if (n->kind == NODE_VA_ARG)
            n->etype = va_arg_type(n);
        else if (n->kind == NODE_OFFSETOF)
            n->etype = offsetof_type(s, n);
        break;
    case NODE_GENERIC:
        n->etype = generic_type(s, n);
        break;
    case NODE_CHOOSE_EXPR:
        n->etype = choose_type(s, n);
        break;
    case NODE_HAS_ATTRIBUTE:        /* 1, or not known yet: an int, and an integer constant */
        if (n->lhs->kind == NODE_TYPE)
            check_type(s, n->lhs->type);
        else
            check_expression(s, n->lhs);
        n->etype = type_basic(TY_INT);
        break;
    case NODE_TYPES_COMPATIBLE:     /* 1 or 0: an int, and an integer constant */
        check_expression(s, n->lhs);
        check_expression(s, n->rhs);
        n->etype = type_basic(TY_INT);
        break;
    case NODE_LABEL_ADDR:   /* GNU C: &&name, a void *, linked to its label as a goto is */
        if (s->function == NULL)
            error_at(n->tok, "the address of label '%.*s' is taken outside any function", n->tok.len, n->tok.start);
        else
            note_goto(s, n);
        n->etype = pointer_to(type_basic(TY_VOID));
        break;
    case NODE_DESIGNATOR:
        if (n->lhs != NULL)     /* [i]; .x names a member, not an ordinary name */
            check_expression(s, n->lhs);
        if (n->rhs != NULL)     /* GNU C: [a ... b] */
            check_expression(s, n->rhs);
        break;
    case NODE_DESIGNATION:
        check_expressions(s, n->lhs);
        check_expression(s, n->rhs);
        break;
    case NODE_INIT:
        check_expressions(s, n->lhs);
        check_expressions(s, n->rhs);
        break;
    case NODE_CALL:
        check_expression(s, n->lhs);
        check_expressions(s, n->rhs);
        n->etype = call_type(n);
        if (is_builtin_call(n, "__builtin_counted_by_ref"))
            n->etype = counted_by_ref_type(n);
        else if (is_floating_test(n))
            n->etype = floating_test_type(n);
        else if (n->etype != NULL)
            check_arguments(s, n, converted(n->lhs->etype)->base->params);
        break;
    case NODE_INDEX:
        check_expression(s, n->lhs);
        check_expression(s, n->rhs);
        n->etype = index_type(s, n);
        break;
    case NODE_DOT:
    case NODE_ARROW:
        check_expression(s, n->lhs);
        n->etype = member_type(n);
        break;
    default:
        /* cond */
        check_expression(s, n->lhs);
        if (n->rhs != NULL)     /* GNU C's c ?: b has none: its value is c's */
            check_expression(s, n->rhs);
        check_expression(s, n->els);
        n->etype = conditional_type(s, n);
        break;
    }
    if (n->etype != NULL && has_error(n->etype))
        n->etype = NULL;
}

/*
 * Does v, a value below 0 if negative, fit the integer type kind k? An
 * unsigned value of 64 bits with its top bit set fits no signed type, though
 * its bits look like a negative value's, and a negative one no unsigned type.
 */
static int fits(const struct sema *s, unsigned long long v, int negative, enum type_kind k)
{
    struct type *t = type_basic(k);

    if (negative != is_signed_type(s, t) && (negative || v >> 63 != 0))
        return 0;
    return converted_value(s, v, t) == v;
}

/* Is v, a value of the integer type t, one that an int has? */
static int fits_int(const struct sema *s, unsigned long long v, const struct type *t)
{
    return fits(s, v, is_negative_value(s, v, t), TY_INT);
}

/*
 * The integer type of an enum whose values reach from least, below 0 if
 * negative, to most, not below 0, as GCC has it: the first of unsigned int,
 * unsigned long and unsigned long long that holds them all, or if one is
 * negative of int, long and long long. TY_VOID if none does. GNU C's packed
 * enum starts with char and short, as the kernel's __packed enums do: one of
 * 0 and 1 is an unsigned char, of 1 byte.
 */
static enum type_kind enum_type_for(const struct sema *s, unsigned long long least, int negative,
    unsigned long long most, int packed)
{
    static const enum type_kind unsigned_kinds[] = { TY_UCHAR, TY_USHORT, TY_UINT, TY_ULONG, TY_ULLONG };
    static const enum type_kind signed_kinds[] = { TY_SCHAR, TY_SHORT, TY_INT, TY_LONG, TY_LLONG };
    size_t i;

    for (i = packed ? 0 : 2; i < ARRAY_SIZE(signed_kinds); i++) {
        if (!negative && fits(s, most, 0, unsigned_kinds[i]))
            return unsigned_kinds[i];
        if (negative && fits(s, most, 0, signed_kinds[i]) && fits(s, least, 1, signed_kinds[i]))
            return signed_kinds[i];
    }
    return TY_VOID;
}

/*
 * The enumerators of an enum's body, each declared in turn (C99 6.7.2.2):
 * its value is the one given, which must be an integer constant expression
 * an int has, or one more than the one before, the first's 0. The value is
 * kept on the node, for the dump and for the constants that use it, and the
 * enum's integer type on enum_tag, the node of its tag: see enum_integer.
 * After a constant whose value isn't known yet, such as a sizeof, the values
 * that count on it aren't either, and are taken as not negative.
 *
 * GNU C allows a value no int has, as GCC has it, which the kernel's flags
 * such as 1U << 31 are: the enum's type is then the first that holds all its
 * values (see enum_type_for), and each enumerator has that type, once the
 * body ends; till then, one whose value no int has has the first type of
 * int, unsigned int, long and so on that has it. In C an enumerator is an
 * int. With packed, the enum is GNU C's packed one: see enum_type_for.
 */
static void check_enumerators(struct sema *s, struct node *enum_tag, struct node *list, int packed)
{
    static const enum type_kind kinds[] = { TY_INT, TY_UINT, TY_LONG, TY_ULONG, TY_LLONG, TY_ULLONG };
    struct node *item;
    unsigned long long next = 0, least = 0, most = 0, largest;
    int next_known = 1, negative = 0, any_negative = 0, wide = 0, wrapped = 0;
    enum constness c;
    char text[22];
    size_t i;

    largest = (1ULL << (type_bits(s, type_basic(TY_INT)) - 1)) - 1;
    for (item = list; item != NULL; item = item->next) {
        check_redeclaration(s, item);
        if (item->lhs != NULL) {
            check_expression(s, item->lhs);
            c = evaluate_constant(s, item->lhs, &next);
            if (c == NOT_CONSTANT) {
                error_at(item->tok, "the value of enumerator '%.*s' must be an integer constant expression",
                    item->tok.len, item->tok.start);
            }
            if (c == CONSTANT && !s->gnu && !fits_int(s, next, item->lhs->etype)) {
                format_value(next, is_signed_type(s, item->lhs->etype), text);
                error_at(item->tok, "the value of enumerator '%.*s', %s, is not one an int has", item->tok.len,
                    item->tok.start, text);
                c = CONSTANT_LATER;     /* its value, and those that count on it, are taken as unknown */
            }
            next_known = c == CONSTANT;
            negative = c == CONSTANT && is_negative_value(s, next, item->lhs->etype);
        } else if (next_known && !s->gnu && next == largest + 1) {
            error_at(item->tok, "the value of enumerator '%.*s' would be one more than the largest int",
                item->tok.len, item->tok.start);
            next_known = 0;
        } else if (next_known && wrapped) {
            error_at(item->tok, "the value of enumerator '%.*s' would be one more than the largest an unsigned long "
                "long has", item->tok.len, item->tok.start);
            next_known = 0;
        }
        if (next_known) {
            item->value_known = 1;
            item->value = next;
            for (i = 0; i + 1 < ARRAY_SIZE(kinds) && !fits(s, next, negative, kinds[i]); i++)
                ;       /* a 64-bit value fits long long, or unsigned long long, the last */
            if (i > 0)          /* an int is left with no type: see ident_type */
                item->type = type_basic(kinds[i]);
            wide |= i > 0;
            if (negative && (!any_negative || next < least))
                least = next;
            if (!negative && next > most)
                most = next;
            any_negative |= negative;
            next++;
            wrapped = !negative && next == 0;   /* past the largest unsigned long long */
            negative = negative && next >> 63 != 0;   /* -1 + 1 is 0 */
        }
    }
    enum_tag->enum_integer = enum_type_for(s, least, any_negative, most, packed);
    if (enum_tag->enum_integer == TY_VOID) {
        if (enum_tag->tok.len == 0)
            error_at(list->tok, "no integer type has all the values of this enum");
        else
            error_at(enum_tag->tok, "no integer type has all the values of 'enum %.*s'", enum_tag->tok.len,
                enum_tag->tok.start);
        return;     /* each enumerator keeps the first type that has its value */
    }
    for (item = list; item != NULL && wide; item = item->next)
        item->type = type_basic((enum type_kind)enum_tag->enum_integer);
}

/*
 * Evaluate n where a constant may be but needn't be, as an array's size or a
 * null pointer constant: a value C doesn't allow in a constant, such as a
 * division by zero, makes n no constant, as GCC has it, so int a[1 / 0] in a
 * block is a variable length array.
 */
static enum constness evaluate_quietly(struct sema *s, const struct node *n, unsigned long long *v)
{
    enum constness c;
    int failed = s->failed;

    s->failed = 0;
    s->quiet++;
    c = evaluate(s, n, v);
    s->quiet--;
    if (s->failed)
        c = NOT_CONSTANT;
    s->failed = failed;
    return c;
}

/*
 * Is n a null pointer constant (C99 6.3.2.3): an integer constant expression
 * whose value is 0, or one cast to void *? One whose value comes later,
 * such as sizeof (int) - 4, may be 0, and is taken as one, so that no valid
 * program is rejected.
 */
static int is_null_pointer_constant(struct sema *s, const struct node *n)
{
    unsigned long long v;
    enum constness c;

    while ((n->kind == NODE_GENERIC || n->kind == NODE_CHOOSE_EXPR) && selection(n) != NULL)
        n = selection(n);   /* as what it selects is */
    if (n->etype == NULL)
        return 0;
    if (n->kind == NODE_CAST && n->etype->kind == TY_PTR && n->etype->base->kind == TY_VOID &&
        n->etype->base->quals == 0)
        n = n->lhs;
    if (n->etype == NULL)       /* (void *) of what has an error */
        return 1;
    if (!is_integer(n->etype))
        return 0;
    c = evaluate_quietly(s, n, &v);
    return c == CONSTANT_LATER || (c == CONSTANT && v == 0);
}

/*
 * An array's size (C99 6.7.5.2): an integer, and if it is a constant, one
 * greater than zero, whose value is kept on the node for compatible. A size
 * that is no constant, as n or 1 / 0 is, makes a variable length array: see
 * evaluate_quietly. GNU C allows a size of 0 too, as GCC has it, for the
 * kernel's int a[0], which may stand anywhere an array may. Returns 0 if the
 * size can't be one, once reported.
 */
static int is_array_size(struct sema *s, struct node *size)
{
    unsigned long long v;
    enum constness c;
    char text[22];

    check_expression(s, size);
    if (size->etype == NULL)
        return 0;
    if (!is_integer(converted(size->etype)))
        return error_at(size->tok, "an array size must be an integer");
    s->array_size++;
    c = evaluate_quietly(s, size, &v);
    s->array_size--;
    if (c != CONSTANT)
        return 1;
    if (is_negative_value(s, v, converted(size->etype)) && s->gnu) {
        format_value(v, 1, text);
        return error_at(size->tok, "an array size can't be negative, as %s is", text);
    }
    if ((v == 0 && !s->gnu) || is_negative_value(s, v, converted(size->etype))) {
        format_value(v, is_signed_type(s, converted(size->etype)), text);
        return error_at(size->tok, "an array size must be greater than zero, not %s", text);
    }
    size->value_known = 1;
    size->value = v;
    return 1;
}

/* Check the array size size, once if it has an error: see is_array_size. */
static int check_array_size(struct sema *s, struct node *size)
{
    if (has_failed(s, size))
        return 0;
    if (is_array_size(s, size))
        return 1;
    s->failed_nodes = add_node(s->failed_nodes, &s->nfailed_nodes, size);
    return 0;
}

/* Is the array size size, of a type that has been checked, no constant? */
static int is_variable_size(struct sema *s, const struct node *size)
{
    unsigned long long v;
    enum constness c;

    if (size == NULL || size->value_known)
        return 0;
    s->array_size++;
    c = evaluate_quietly(s, size, &v);
    s->array_size--;
    return c == NOT_CONSTANT;
}

/*
 * Is t variably modified (C99 6.7.5p3): an array whose size is no constant,
 * or [*], or a type derived from one, such as a pointer to it? A function's
 * parameters don't count, as they are adjusted in their own scope.
 */
static int is_variably_modified(struct sema *s, const struct type *t)
{
    for (; t != NULL; t = t->base) {
        if (t->kind == TY_ARRAY && (t->array_star || is_variable_size(s, t->size)))
            return 1;
    }
    return 0;
}

/* Is t itself a variable length array, an array whose size or whose element's is no constant? */
static int is_variable_length_array(struct sema *s, const struct type *t)
{
    for (; t != NULL && t->kind == TY_ARRAY; t = t->base) {
        if (t->array_star || is_variable_size(s, t->size))
            return 1;
    }
    return 0;
}

/*
 * C99 6.7.5.2: only an identifier of block scope with no linkage may be
 * variably modified, as in int a[n] or int (*p)[n], and a static object of
 * block scope can't be a variable length array, though it may point to one.
 * A member can't be variably modified either (C99 6.7.2.1). Returns 0 if n is
 * where it can't be, once reported.
 */
static int is_size_allowed(struct sema *s, struct node *n)
{
    if (!is_variably_modified(s, n->type))
        return 1;
    if (n->kind == NODE_FIELD)
        return error_at(n->tok, "member '%.*s' can't be variably modified", n->tok.len, n->tok.start);
    if (s->file_scope)
        return error_at(n->tok, "'%.*s' can't be variably modified at file scope", n->tok.len, n->tok.start);
    if (n->kind != NODE_TYPEDEF && has_linkage(s, n))
        return error_at(n->tok, "'%.*s' has linkage, so it can't be variably modified", n->tok.len, n->tok.start);
    if (n->storage.kind == TOK_STATIC && is_variable_length_array(s, n->type))
        return error_at(n->tok, "'%.*s' is static, so its size must be a constant", n->tok.len, n->tok.start);
    return 1;
}

static void check_variable_size(struct sema *s, struct node *n)
{
    if (!is_size_allowed(s, n))
        fail_type(n);
}

/*
 * The bit-field n (C99 6.7.2.1): of an integer type, as GCC allows any, with
 * a width that is an integer constant expression, not negative, and no more
 * than the bits of its type, one for _Bool; zero only with no name, as int : 0
 * ends the unit bit-fields are packed in. The width's value is kept on its
 * node; a width whose value comes later, such as a sizeof, isn't checked.
 */
static void check_bit_field(struct sema *s, struct node *n)
{
    struct node *width = n->lhs;
    unsigned long long v;
    enum constness c;
    int bits;
    char text[22];

    check_expression(s, width);
    if (is_error(n->type))
        return;
    if (!is_integer(n->type)) {
        error_at(width->tok, "a bit-field must have an integer type");
        return;
    }
    c = evaluate_constant(s, width, &v);
    if (c == NOT_CONSTANT)
        error_at(width->tok, "a bit-field's width must be an integer constant expression");
    if (c != CONSTANT)
        return;
    format_value(v, is_signed_type(s, converted(width->etype)), text);
    if (is_negative_value(s, v, converted(width->etype))) {
        error_at(width->tok, "a bit-field's width can't be negative, as %s is", text);
        return;
    }
    bits = n->type->kind == TY_BOOL ? 1 : type_bits(s, n->type);
    if (v > (unsigned)bits) {
        error_at(width->tok, "a bit-field's width, %s, is more than the %d bits of '%s'", text, bits,
            type_name(n->type));
        return;
    }
    if (v == 0 && n->tok.len != 0) {
        error_at(width->tok, "bit-field '%.*s' has a width of zero, which only one with no name may have",
            n->tok.len, n->tok.start);
        return;
    }
    width->value_known = 1;
    width->value = v;
}

/*
 * The text of the string node n, its pieces joined, without their quotes or
 * prefixes, as written: "no" "pe" is nope. For a message.
 */
static char *string_text(const struct node *n)
{
    const struct node *piece = n->lhs != NULL ? n->lhs : n;
    char *text = grow(NULL, 1);
    size_t len = 0;
    int q;

    for (; piece != NULL; piece = n->lhs != NULL ? piece->next : NULL) {
        for (q = 0; piece->tok.start[q] != '"'; q++)
            ;   /* past a prefix, such as L */
        text = grow(text, len + piece->tok.len + 1);
        memcpy(text + len, piece->tok.start + q + 1, piece->tok.len - q - 2);
        len += piece->tok.len - q - 2;
    }
    text[len] = '\0';
    return text;
}

/*
 * A _Static_assert (C11 6.7.10): its expression must be an integer constant
 * expression, and not 0, or chk reports the message. One whose value needs
 * what chk doesn't work out yet, such as the size of a struct, passes.
 */
static void check_static_assert(struct sema *s, struct node *n)
{
    unsigned long long v;
    enum constness c;

    check_expression(s, n->lhs);
    c = evaluate_constant(s, n->lhs, &v);
    if (c == NOT_CONSTANT)
        error_at(n->lhs->tok, "the expression of '_Static_assert' must be an integer constant expression");
    if (c == CONSTANT && v == 0)
        error_at(n->tok, "static assertion failed: \"%s\"", string_text(n->rhs));
}

/* An error at where about the initializer of var, or of a compound literal if var is NULL. */
static void initializer_error(const struct node *var, struct token where, const char *what)
{
    if (var != NULL)
        error_at(where, "the initialization of '%.*s' %s", var->tok.len, var->tok.start, what);
    else
        error_at(where, "the initialization of a compound literal %s", what);
}


/* Whether evaluating the integer expression n meets a value C doesn't allow, as 1 / 0 or an overflow. */
static int fails_in_value(struct sema *s, const struct node *n)
{
    unsigned long long v;
    int failed = s->failed, fails;

    s->failed = 0;
    s->quiet++;
    evaluate(s, n, &v);
    s->quiet--;
    fails = s->failed;
    s->failed = failed;
    return fails;
}

/*
 * Whether the lvalue n designates an object of static storage duration or a
 * function, without the value of any object being read: a variable declared
 * at file scope, static or extern; a string; a compound literal at file
 * scope; a member of one; an element by an integer constant; *p, p->m of an
 * address constant p.
 */
static int is_static_place(struct sema *s, const struct node *n)
{
    switch (n->kind) {
    case NODE_IDENT:
        return n->decl->kind == NODE_FUNC || (n->decl->kind == NODE_VAR && n->decl->static_storage);
    case NODE_STRING:
        return 1;
    case NODE_COMPOUND:
        return s->file_scope;
    case NODE_GENERIC:
    case NODE_CHOOSE_EXPR:
        return selection(n) != NULL && is_static_place(s, selection(n));
    case NODE_DOT:
        return is_static_place(s, n->lhs);
    case NODE_ARROW:
        return init_constant(s, n->lhs) == ADDRESS_CONSTANT;
    case NODE_INDEX:
        return (init_constant(s, n->lhs) == ADDRESS_CONSTANT && init_constant(s, n->rhs) == ARITHMETIC_CONSTANT) ||
            (init_constant(s, n->lhs) == ARITHMETIC_CONSTANT && init_constant(s, n->rhs) == ADDRESS_CONSTANT);
    case NODE_UNARY:
        return n->tok.kind == TOK_STAR && init_constant(s, n->lhs) == ADDRESS_CONSTANT;
    default:
        return 0;
    }
}

/* An lvalue n: an address if it is an array or a function, which becomes its address; else its value is read. */
static enum init_constness place_constant(struct sema *s, const struct node *n)
{
    if ((n->etype->kind == TY_ARRAY || n->etype->kind == TY_FUNC) && is_static_place(s, n))
        return ADDRESS_CONSTANT;
    return NO_CONSTANT;
}

/*
 * Can an address constant be cast to the type t and stay one? In GNU C, if t
 * is an integer as wide as a pointer, as GCC has it, for the kernel's
 * (void *)(uintptr_t)&x; C99 6.6p9 makes no address constant of an integer.
 */
static int is_address_wide(const struct sema *s, const struct type *t)
{
    return s->gnu && is_integer(t) && t->kind != TY_BOOL && t->kind != TY_ENUM &&
        basic_size(s->target, t->kind) == basic_size(s->target, TY_PTR);
}

static int is_aggregate(const struct type *t)
{
    return t->kind == TY_ARRAY || t->kind == TY_STRUCT || t->kind == TY_UNION;
}

/*
 * Is every item of the brace list list, in braces of its own or designated,
 * a constant of some kind?
 */
static int is_constant_list(struct sema *s, const struct node *list)
{
    const struct node *item, *x;

    for (item = list->lhs; item != NULL; item = item->next) {
        x = item->kind == NODE_DESIGNATION ? item->rhs : item;
        if (x->kind == NODE_INIT ? !is_constant_list(s, x) : init_constant(s, x) == NO_CONSTANT)
            return 0;
    }
    return 1;
}

/*
 * GNU C: the value of the compound literal n, of a type no array, as a
 * constant, which GCC lets initialize an object of static storage duration,
 * as the kernel's (raw_spinlock_t) { ... } does: a scalar's is its item's
 * kind, in its braces; a struct's or a union's a constant if all its items
 * are. C has none.
 */
static enum init_constness compound_constant(struct sema *s, const struct node *n)
{
    const struct node *item = n->lhs;

    if (!s->gnu || n->type->kind == TY_ARRAY)
        return place_constant(s, n);
    if (is_aggregate(n->type))
        return is_constant_list(s, n->lhs) ? ARITHMETIC_CONSTANT : NO_CONSTANT;
    while (item != NULL && item->kind == NODE_INIT)
        item = item->lhs;
    if (item != NULL && item->kind == NODE_DESIGNATION)
        item = item->rhs;
    return item != NULL ? init_constant(s, item) : ARITHMETIC_CONSTANT;    /* (int) { } is 0 */
}

/* Both operands arithmetic constants. */
static enum init_constness both_arithmetic(struct sema *s, const struct node *a, const struct node *b)
{
    if (init_constant(s, a) == ARITHMETIC_CONSTANT && init_constant(s, b) == ARITHMETIC_CONSTANT)
        return ARITHMETIC_CONSTANT;
    return NO_CONSTANT;
}

/* The kind of constant n is, ignoring what isn't evaluated: the other arm of ?: with a constant condition. */
static enum init_constness init_constant_kind(struct sema *s, const struct node *n)
{
    enum init_constness a, b;
    unsigned long long v;
    int known;
    struct type *t;

    switch (n->kind) {
    case NODE_NUMBER:
    case NODE_CHAR:
    case NODE_OFFSETOF:
    case NODE_TYPES_COMPATIBLE:
    case NODE_HAS_ATTRIBUTE:
        return ARITHMETIC_CONSTANT;
    case NODE_LABEL_ADDR:   /* GNU C: a label's address, known once the function is */
        return ADDRESS_CONSTANT;
    case NODE_GENERIC:
        return n->decl != NULL ? init_constant(s, n->decl->rhs) : NO_CONSTANT;
    case NODE_CHOOSE_EXPR:      /* not known yet: the kind both have, if they have one */
        if (selection(n) != NULL)
            return init_constant(s, selection(n));
        a = init_constant(s, n->rhs);
        return a == init_constant(s, n->els) ? a : NO_CONSTANT;
    case NODE_IDENT:
        if (n->decl->kind == NODE_ENUMERATOR)
            return ARITHMETIC_CONSTANT;
        return place_constant(s, n);
    case NODE_COMPOUND:
        return compound_constant(s, n);
    case NODE_STRING:
    case NODE_DOT:
    case NODE_ARROW:
    case NODE_INDEX:
        return place_constant(s, n);
    case NODE_UNARY:
        switch (n->tok.kind) {
        case TOK_AMP:
            return is_static_place(s, n->lhs) ? ADDRESS_CONSTANT : NO_CONSTANT;
        case TOK_STAR:
            return place_constant(s, n);
        case TOK_SIZEOF:
            t = n->lhs->kind == NODE_TYPE ? n->lhs->type : n->lhs->etype;
            return t != NULL && is_variably_modified(s, t) ? NO_CONSTANT : ARITHMETIC_CONSTANT;
        case TOK_ALIGNOF:       /* even of a variable length array, whose elements have a fixed one */
            return ARITHMETIC_CONSTANT;
        case TOK_PLUS:
        case TOK_MINUS:
        case TOK_TILDE:
            return init_constant(s, n->lhs) == ARITHMETIC_CONSTANT ? ARITHMETIC_CONSTANT : NO_CONSTANT;
        case TOK_BANG:
            return condition_constant(s, n->lhs, &v, &known);
        default:        /* ++, -- */
            return NO_CONSTANT;
        }
    case NODE_CAST:
        if (n->lhs->etype == NULL)
            return ARITHMETIC_CONSTANT;     /* as init_constant takes it */
        a = init_constant(s, n->lhs);
        if (n->type->kind == TY_UNION && n->etype != NULL && !compatible(unqualified(n->type),
            unqualified(n->lhs->etype)))
            return a;       /* GNU C: a member's value, which the union holds */
        if (is_arithmetic(n->type) && a == ADDRESS_CONSTANT && is_address_wide(s, n->type))
            return ADDRESS_CONSTANT;
        if (is_arithmetic(n->type))
            return a == ARITHMETIC_CONSTANT ? ARITHMETIC_CONSTANT : NO_CONSTANT;
        if (n->type->kind == TY_PTR &&
            (a == ADDRESS_CONSTANT || (a == ARITHMETIC_CONSTANT && is_integer(converted(n->lhs->etype)))))
            return ADDRESS_CONSTANT;
        return NO_CONSTANT;
    case NODE_BINARY:
        switch (n->tok.kind) {
        case TOK_ANDAND:
        case TOK_OROR:
            if (condition_constant(s, n->lhs, &v, &known) != ARITHMETIC_CONSTANT)
                return NO_CONSTANT;
            if (known && (v == 0) == (n->tok.kind == TOK_ANDAND))
                return ARITHMETIC_CONSTANT;     /* the right operand isn't evaluated */
            return condition_constant(s, n->rhs, &v, &known);
        case TOK_PLUS:
        case TOK_MINUS:
            a = init_constant(s, n->lhs);
            b = init_constant(s, n->rhs);
            if (a == ARITHMETIC_CONSTANT && b == ARITHMETIC_CONSTANT)
                return ARITHMETIC_CONSTANT;
            if ((a == ADDRESS_CONSTANT && b == ARITHMETIC_CONSTANT && is_integer(converted(n->rhs->etype))) ||
                (n->tok.kind == TOK_PLUS && b == ADDRESS_CONSTANT && a == ARITHMETIC_CONSTANT))
                return ADDRESS_CONSTANT;
            return NO_CONSTANT;
        case TOK_COMMA:
            return NO_CONSTANT;
        default:
            if (is_address_comparison(s, n))
                return evaluate_quietly(s, n, &v) == NOT_CONSTANT ? NO_CONSTANT : ARITHMETIC_CONSTANT;
            return both_arithmetic(s, n->lhs, n->rhs);
        }
    case NODE_COND:
        if (condition_constant(s, n->lhs, &v, &known) != ARITHMETIC_CONSTANT)
            return NO_CONSTANT;
        if (known)
            return init_constant(s, v == 0 ? n->els : middle(n));
        a = init_constant(s, middle(n));
        b = init_constant(s, n->els);
        if (a == NO_CONSTANT || b == NO_CONSTANT)
            return NO_CONSTANT;
        return a == ARITHMETIC_CONSTANT && b == ARITHMETIC_CONSTANT ? ARITHMETIC_CONSTANT : ADDRESS_CONSTANT;
    case NODE_CALL:     /* GNU C: __builtin_constant_p, and the bit and floating ones of a constant, are folded */
        if (is_builtin_call(n, "__builtin_constant_p") ||
            (is_builtin_call(n, "__builtin_strlen") && n->rhs != NULL && n->rhs->kind == NODE_STRING))
            return ARITHMETIC_CONSTANT;
        if (is_floating_constant_call(n))
            return ARITHMETIC_CONSTANT;
        return (is_bit_builtin(n) || is_floating_test(n)) && n->rhs != NULL ? init_constant(s, n->rhs) : NO_CONSTANT;
    default:            /* assignments, ++ and --, other calls, va_arg */
        return NO_CONSTANT;
    }
}

/*
 * The condition n of ?:, of !, or an operand of && or ||, in an initializer
 * of an object of static storage duration: ARITHMETIC_CONSTANT if it is a
 * constant there, else NO_CONSTANT. If its truth is known, *known is 1 and
 * *v is 0 when it is false. In GNU C an address constant is one too, as GCC
 * folds it: a pointer made of an integer, as (void *) 0 is, is true if the
 * integer isn't 0, and any other address, a string's or an object's, is
 * true. The kernel's SIP_HDR tests a string or (void *) 0 so.
 */
static enum init_constness condition_constant(struct sema *s, const struct node *n, unsigned long long *v, int *known)
{
    enum init_constness c = init_constant(s, n);

    *known = 0;
    if (c == ARITHMETIC_CONSTANT) {
        *known = evaluate_quietly(s, n, v) == CONSTANT;
        return c;
    }
    if (c != ADDRESS_CONSTANT || !s->gnu)
        return NO_CONSTANT;
    s->quiet++;
    if (integer_address(s, n, v) != CONSTANT)
        *v = 1;
    s->quiet--;
    *known = 1;
    return ARITHMETIC_CONSTANT;
}

/*
 * The kind of constant the expression n is. An integer one is evaluated too:
 * a value C doesn't allow, such as 1 / 0, makes it none, as GCC has it. An
 * expression whose type isn't known yet is taken for a constant.
 */
static enum init_constness init_constant(struct sema *s, const struct node *n)
{
    enum init_constness c;

    if (n->etype == NULL)
        return ARITHMETIC_CONSTANT;
    c = init_constant_kind(s, n);
    if (c == ARITHMETIC_CONSTANT && is_integer(converted(n->etype)) && fails_in_value(s, n))
        return NO_CONSTANT;
    return c;
}

/* The item n of an initializer: a constant if it initializes an object of static storage duration (C99 6.7.8p4). */
static void check_constant(struct sema *s, const struct node *n, const struct node *var)
{
    if (s->constant_init && init_constant(s, n) == NO_CONSTANT)
        initializer_error(var, n->tok, "is not a constant, which an object of static storage duration needs");
}


/*
 * Whether the item n is a string literal that fills the array t whole, an
 * array of an integer type: check_string says whether it may.
 */
static int is_string_for(const struct type *t, const struct node *n)
{
    return n->kind == NODE_STRING && t->kind == TY_ARRAY && is_integer(unqualified(t->base));
}

static int is_character(const struct type *t)
{
    return t->kind == TY_CHAR || t->kind == TY_SCHAR || t->kind == TY_UCHAR;
}

/*
 * The string literal n, initializing the array t (C99 6.7.8p14-15): "..." an
 * array of any character type, L"..." one of wchar_t's type; and its
 * characters, the '\0' aside, no more than the array has room for.
 */
static void check_string(const struct type *t, const struct node *n, const struct node *var)
{
    struct type *elem = unqualified(t->base), *chars = n->etype->base;
    unsigned long long len = n->etype->size->value - 1;
    char what[160], len_text[24], size_text[24];

    if (chars->kind == TY_CHAR ? !is_character(elem) : elem->kind != chars->kind) {
        sprintf(what, "gives an array of '%s' a string of '%s'", type_name(elem), type_name(chars));
        initializer_error(var, n->tok, what);
        return;
    }
    if (t->size != NULL && t->size->value_known && len > t->size->value) {
        format_value(len, 0, len_text);
        format_value(t->size->value, 0, size_text);
        sprintf(what, "has a string of %s characters and a '\\0', for an array of %s", len_text, size_text);
        initializer_error(var, n->tok, what);
    }
}

/* The scalar of type t that the item n initializes, as if by assignment. */
static void fill_scalar(struct sema *s, struct type *t, struct node *n, const struct node *var)
{
    const char *mismatch = assignment_mismatch(s, unqualified(t), n);

    if (mismatch != NULL)
        initializer_error(var, n->tok, mismatch);
    else
        check_constant(s, n, var);
}

/*
 * A place in an aggregate being filled: the element of an array, index, or the
 * member of a struct or union, field. Past its end, if index is the array's
 * size, or field is NULL.
 */
struct place {
    struct type *t;
    unsigned long long index;
    struct node *field;
};

/* A struct's or union's named members, from field on: an unnamed bit-field takes no initializer. */
static struct node *named_member(struct node *field)
{
    while (field != NULL && (field->kind != NODE_FIELD || (field->tok.len == 0 && field->lhs != NULL)))
        field = field->next;
    return field;
}

/* The first place in t; field is NULL if t is a struct with no body, already reported. */
static struct place first_place(struct type *t)
{
    struct place p;
    struct node *body;

    p.t = t;
    p.index = 0;
    p.field = NULL;
    if (t->kind == TY_STRUCT || t->kind == TY_UNION) {
        body = body_of(t->decl);
        p.field = body != NULL ? named_member(body->lhs) : NULL;
    }
    return p;
}

static int is_past_end(const struct place *p)
{
    if (p->t->kind == TY_ARRAY)
        return p->t->size != NULL && p->t->size->value_known && p->index >= p->t->size->value;
    return p->field == NULL;
}

/* The place after p: the next element, the next member of a struct, past a union's one. */
static void next_place(struct place *p)
{
    if (p->t->kind == TY_ARRAY)
        p->index++;
    else if (p->t->kind == TY_STRUCT)
        p->field = named_member(p->field->next);
    else
        p->field = NULL;
}

static struct type *place_type(const struct place *p)
{
    return p->t->kind == TY_ARRAY ? p->t->base : p->field->type;
}

/*
 * The places being filled in a brace list: the first is the list's object, each
 * next one is in the one before, for an aggregate whose braces are left out or
 * that a designator goes into.
 */
struct places {
    struct place *list;
    size_t len;
};

static void push_place(struct places *ps, struct place p)
{
    if (may_be_full(ps->len))
        ps->list = grow(ps->list, (ps->len > 0 ? 2 * ps->len : 1) * sizeof(*ps->list));
    ps->list[ps->len++] = p;
}

/* The member of fields that is name, or the anonymous struct or union that holds it; NULL if none. */
static struct node *member_holding(struct node *fields, struct token name)
{
    struct node *field;

    for (field = named_member(fields); field != NULL; field = named_member(field->next)) {
        if (field->tok.len == 0) {
            if (find_member(field->type->decl->lhs, name) != NULL)
                return field;
        } else if (field->tok.len == name.len && memcmp(field->tok.start, name.start, name.len) == 0) {
            return field;
        }
    }
    return NULL;
}

/*
 * The index e of a designator, made the index of the place top: an integer
 * constant, not negative, not past the end of its array. 0 if it isn't, once
 * reported, or if its value waits for the layout of types. See designate.
 */
static int designated_index(struct sema *s, struct place *top, struct node *e)
{
    unsigned long long v;
    char text[24], size[24];

    if (e->etype == NULL)
        return 0;
    if (!is_integer(converted(e->etype)))
        return error_at(e->tok, "an index designator must be an integer");
    switch (evaluate_constant(s, e, &v)) {
    case NOT_CONSTANT:
        return error_at(e->tok, "an index designator must be a constant");
    case CONSTANT_LATER:
        return 0;
    case CONSTANT:
        break;
    }
    if (is_negative_value(s, v, converted(e->etype))) {
        format_value(v, 1, text);
        return error_at(e->tok, "an index designator can't be negative, as %s is", text);
    }
    top->index = v;
    if (is_past_end(top)) {
        format_value(v, 0, text);
        format_value(top->t->size->value, 0, size);
        return error_at(e->tok, "the index %s is past the end of an array of %s", text, size);
    }
    return 1;
}

/*
 * The designator d, in the place at the top of ps (C99 6.7.8p6-7): .x names a
 * member of a struct or union, found in an anonymous one by going into it; [i]
 * an element of an array, by an integer constant expression, not negative and
 * less than its size if that is known. Returns 0 after an error, or if the
 * index's value waits for the layout of types, as one with sizeof does: the
 * place isn't known then.
 * GNU C's range [a ... b] names the elements from a to b, both such indexes,
 * a no greater than b: each gets the value, and the place is b, after which
 * the list goes on.
 */
static int designate(struct sema *s, struct places *ps, struct node *d)
{
    struct place *top = &ps->list[ps->len - 1];
    struct node *field;
    unsigned long long low;
    char text[24], size[24];

    if (is_error(top->t))
        return 0;
    if (d->lhs == NULL) {
        if (top->t->kind != TY_STRUCT && top->t->kind != TY_UNION)
            return error_at(d->tok, "the designator '.%.*s' needs a struct or union", d->tok.len, d->tok.start);
        field = body_of(top->t->decl);
        field = field != NULL ? member_holding(field->lhs, d->tok) : NULL;
        if (field == NULL) {
            lookup_member(top->t, d->tok);   /* reports why: no such member */
            return 0;
        }
        top->field = field;
        while (field->tok.len == 0) {   /* into the anonymous struct or union that holds it */
            push_place(ps, first_place(field->type));
            top = &ps->list[ps->len - 1];
            field = member_holding(top->field, d->tok);
            top->field = field;
        }
        return 1;
    }
    if (top->t->kind != TY_ARRAY)
        return error_at(d->lhs->tok, "an index designator needs an array");
    if (!designated_index(s, top, d->lhs))
        return 0;
    if (d->rhs == NULL)
        return 1;
    low = top->index;
    if (!designated_index(s, top, d->rhs))
        return 0;
    if (top->index < low) {     /* neither is negative */
        format_value(low, 0, text);
        format_value(top->index, 0, size);
        return error_at(d->lhs->tok, "the designator range [%s ... %s] is empty", text, size);
    }
    return 1;
}

/*
 * The item n, filling the next place in ps (C99 6.7.8p17-20): past the end of
 * an aggregate, the next place is after it in the one that holds it. A brace
 * list fills that place's object whole; so does a string, if it is an array of
 * an integer type, and an expression of its own struct or union type. Any other
 * item fills its first scalar, going into the aggregates it is in, whose braces
 * are left out. Returns 0 if the list's object is full: n has no place; and
 * -1 if an error, already reported, hides how many places n takes.
 */
static int fill_next(struct sema *s, struct places *ps, struct node *n, const struct node *var)
{
    struct place *top;
    struct type *t;

    for (;;) {
        top = &ps->list[ps->len - 1];
        if (is_past_end(top)) {
            if (ps->len == 1)
                return 0;
            ps->len--;
            next_place(&ps->list[ps->len - 1]);
            continue;
        }
        t = place_type(top);
        if (n->kind != NODE_INIT && (is_error(t) || (n->etype == NULL && is_aggregate(t))))
            return -1;
        if (n->kind == NODE_INIT) {
            fill_braced(s, t, n, var);
        } else if (is_string_for(t, n)) {
            check_string(t, n, var);
        } else if ((t->kind == TY_STRUCT || t->kind == TY_UNION) && n->etype != NULL &&
            compatible(unqualified(t), unqualified(n->etype))) {
            check_constant(s, n, var);
        } else if (is_aggregate(t)) {
            push_place(ps, first_place(t));
            continue;
        } else {
            fill_scalar(s, t, n, var);
        }
        next_place(top);
        return 1;
    }
}

/*
 * The brace list list, which initializes an object of type t, the variable
 * var or a compound literal (C99 6.7.8). A scalar's braces hold one item, with
 * no braces or designation of its own. An aggregate's items fill it in order,
 * a designation starting again from the list's object at the place it names;
 * no item may be past its end. Returns the type of what list initializes: t,
 * or for an array of unknown size, one of as many elements as the list fills,
 * one more than the highest index (C99 6.7.8p22). The init node gets it.
 * Where the place of an item isn't known, those after it are passed over, up to
 * the next designation, which names its own; nor then is their number.
 */
static struct type *fill_braced(struct sema *s, struct type *t, struct node *list, const struct node *var)
{
    struct places ps;
    struct node *item, *d, *value;
    unsigned long long count = 0, filled;
    int ok = 1, placed;
    int known = 1;      /* 0 once an item has had no known place */

    if (is_error(t))
        return t;
    list->etype = t;
    item = list->lhs;
    if (item == NULL) {     /* GNU C's {}: zeros, filling no place; an array of unknown size gets no element */
        if (t->kind == TY_ARRAY && t->size == NULL)
            list->etype = t = sized_array(t->base, count, list->tok);
        return t;
    }
    if (!is_aggregate(t) && item->kind != NODE_DESIGNATION) {
        if (item->kind == NODE_INIT)
            initializer_error(var, item->tok, "has braces inside the braces of a scalar");
        else
            fill_scalar(s, t, item, var);
        if (item->next != NULL)
            initializer_error(var, item->next->tok, "has more items than the object takes");
        return t;
    }
    if (is_string_for(t, item)) {     /* char c[] = { "abc" }: the string fills c whole */
        check_string(t, item, var);
        if (item->next != NULL)
            initializer_error(var, item->next->tok, "has more items than the object takes");
        if (t->size == NULL && item->etype != NULL)
            list->etype = t = sized_array(t->base, item->etype->size->value, list->tok);
        return t;
    }
    ps.list = NULL;
    ps.len = 0;
    push_place(&ps, first_place(t));
    for (; item != NULL; item = item->next) {
        value = item;
        if (item->kind == NODE_DESIGNATION) {
            ps.len = 1;
            ok = 1;
            for (d = item->lhs; d != NULL && ok; d = d->next) {
                ok = designate(s, &ps, d);
                if (ok && d->next != NULL)
                    push_place(&ps, first_place(place_type(&ps.list[ps.len - 1])));
            }
            value = item->rhs;
        }
        placed = ok ? fill_next(s, &ps, value, var) : -1;
        if (placed == 0)
            initializer_error(var, value->tok, "has more items than the object takes");
        if (placed != 1) {
            ok = 0;
            known = 0;
            continue;
        }
        /* the list's own element last filled: at the index, unless that has moved past it */
        filled = ps.len > 1 ? ps.list[0].index + 1 : ps.list[0].index;
        if (filled > count)
            count = filled;
    }
    free(ps.list);
    if (known && t->kind == TY_ARRAY && t->size == NULL)
        list->etype = t = sized_array(t->base, count, list->tok);
    return t;
}

/*
 * The initializer of the variable n (C99 6.7.8p11): a scalar, struct or union
 * given an expression takes it as if by assignment. Arrays are for
 * "Initializer design", and so are brace lists, which have no type to check.
 */
static void check_initializer(struct sema *s, struct node *n)
{
    struct type *t = n->type;
    struct node *d;
    const char *mismatch;

    /*
     * C99 6.7.8p3: its size is known only when run, so nothing could be checked
     * against it. GNU C's empty list, which only fills it with zeros, can be.
     */
    if (is_variable_length_array(s, t) && !(n->lhs->kind == NODE_INIT && n->lhs->lhs == NULL)) {
        error_at(n->tok, "'%.*s' is a variable length array, which can't be initialized", n->tok.len, n->tok.start);
        return;
    }
    for (d = n->redeclares; d != NULL && t->kind == TY_ARRAY && t->size == NULL && !is_error(d->type);
        d = d->redeclares)
        t = composite(t, d->type);  /* int a[3]; int a[] = { ... }; is filled as an int [3] */
    s->constant_init = n->static_storage;
    if (n->lhs->kind == NODE_INIT) {
        t = fill_braced(s, t, n->lhs, n);
    } else if (t->kind == TY_ARRAY && n->lhs->etype != NULL) {
        if (!is_string_for(t, n->lhs))
            initializer_error(n, n->tok, "gives an array neither a brace list nor a string");
        else
            check_string(t, n->lhs, n);
        if (t->size == NULL && n->lhs->kind == NODE_STRING)
            t = sized_array(t->base, n->lhs->etype->size->value, n->tok);
    } else if (t->kind != TY_ARRAY) {
        mismatch = assignment_mismatch(s, unqualified(t), n->lhs);
        if (mismatch != NULL)
            initializer_error(n, n->tok, mismatch);
        else
            check_constant(s, n->lhs, n);
    }
    s->constant_init = 0;
    if (n->type->kind == TY_ARRAY && n->type->size == NULL)
        n->type = qualified(t, n->type->quals);     /* complete now, for sizeof and what comes after */
}

/*
 * An asm statement, n (GNU C): the expression of each operand, and an output
 * is an lvalue, which the asm writes, so not a const one; an array may be one,
 * as GCC takes it. What the constraints say is the target's, left to the
 * compiler.
 */
static void check_asm(struct sema *s, struct node *n)
{
    struct node *op, *e;
    const struct type *t;

    for (op = n->rhs; op != NULL; op = op->next) {
        if (op->kind == NODE_ASM_GOTO) {    /* linked to its label, as a goto is, once the function is read */
            for (e = n->rhs; e != op; e = e->next) {
                if (e->kind == NODE_ASM_GOTO && e->tok.len == op->tok.len &&
                    memcmp(e->tok.start, op->tok.start, op->tok.len) == 0) {
                    error_at(op->tok, "'asm goto' lists the label '%.*s' twice", op->tok.len, op->tok.start);
                    break;
                }
            }
            note_goto(s, op);
            continue;
        }
        if (op->kind == NODE_ASM_CLOBBER)
            continue;
        e = op->rhs;
        check_expression(s, e);
        if (op->kind != NODE_ASM_OUTPUT)
            continue;
        if (e->etype == NULL)
            continue;
        if (!is_lvalue(e)) {
            error_at(e->tok, "an output operand of 'asm' must be an lvalue");
            continue;
        }
        for (t = e->etype; t->kind == TY_ARRAY; t = t->base)
            ;
        if (t->quals & Q_CONST)
            error_at(e->tok, "an output operand of 'asm' can't be const");
    }
}

/*
 * The type of the statement expression n (GNU C), once its block is checked:
 * that of its last statement's value, converted as a value is, if it is an
 * expression statement, or void. A label on that statement doesn't change
 * it, as GCC has it: ({ out: x; }) is x's. GCC takes one only in a
 * function's body.
 */
static struct type *statement_expression_type(struct sema *s, struct node *n)
{
    struct node *last;

    if (s->function == NULL)
        return no_type(n->tok, "a statement expression can only be inside a function");
    check_statement(s, n->lhs);
    for (last = n->lhs->lhs; last != NULL && last->next != NULL; last = last->next)
        ;
    while (last != NULL && last->kind == NODE_LABEL)
        last = last->lhs;
    if (last == NULL || last->kind != NODE_EXPR)
        return type_basic(TY_VOID);
    return last->lhs->etype != NULL ? converted(last->lhs->etype) : NULL;
}

/*
 * GNU C: the alignment the attributes attrs of a typedef, a member or a
 * struct give it, as GCC has it, or 0 if none of them is aligned, as in C,
 * where chk reads attributes only as far as the system headers need: aligned(n)
 * gives n, which must be an integer constant, a power of 2, and aligned alone
 * the biggest. Of several, with last the last, as GCC has it on a typedef,
 * else the largest. On a typedef it may lower the type's alignment as well as
 * raise it, as typedef int i2 __attribute__((aligned(2))) does. -1 if a
 * value that counts isn't known yet, nor then the alignment.
 */
static int attribute_alignment(struct sema *s, const struct node *attrs, int last)
{
    struct node *arg;
    unsigned long long v;
    struct token t;
    enum constness c;
    int align = 0, n;

    for (; attrs != NULL; attrs = attrs->next) {
        t = bare_attribute(attrs->tok);
        if (!(t.len == 7 && strncmp(t.start, "aligned", 7) == 0))
            continue;
        arg = attrs->lhs;
        if (arg == NULL) {
            n = BIGGEST_ALIGNMENT;
        } else {
            check_expression(s, arg);
            c = evaluate_constant(s, arg, &v);
            if (arg->etype == NULL)
                return -1;
            if (c == NOT_CONSTANT || !is_integer(arg->etype)) {
                error_at(arg->tok, "the alignment of 'aligned' must be an integer constant expression");
                return -1;
            }
            if (c == CONSTANT_LATER && !last)   /* the kernel's aligned(sizeof (struct S)), before S is laid out */
                return -1;
            if (c == CONSTANT_LATER) {
                align = -1;
                continue;
            }
            if (is_negative_value(s, v, converted(arg->etype)) || v == 0 ||
                (v & (v - 1)) != 0 || v > 1UL << 28) {
                error_at(arg->tok, "the alignment of 'aligned' must be a power of 2, at most 2^28");
                return -1;
            }
            n = (int)v;     /* no more than 2^28 */
        }
        if (last || n > align)
            align = n;
    }
    return align;
}

/*
 * A declaration's node: var, func, typedef, or the body of a struct, union or
 * enum, or an asm statement at file scope. A function's body is a statement,
 * and is checked by check().
 */
static void check_declaration(struct sema *s, struct node *n)
{
    struct node *item;
    int valid;
    /* __auto_type x = e: resolve_types checks e, as x's type is its value's: only once, or a label in it repeats */
    int checked = n->kind == NODE_VAR && n->type->kind == TY_TYPEOF && n->type->auto_type;

    if (n->type != NULL)
        resolve_types(s, n->type);
    /*
     * typeof (f) g declares a function, which the parser could only take for
     * an object, as f's type was not known: it is a func node from here on,
     * which holds what it returns as its type and its parameters in lhs, as
     * the parser makes one: they are f's parameter nodes. C99 6.7.8p3: a
     * function can't have an initializer, which the parser checks for others.
     */
    if (n->kind == NODE_VAR && n->type->kind == TY_FUNC) {
        if (n->lhs != NULL)
            error_at(n->tok, "'%.*s' is a function, which can't have an initializer", n->tok.len, n->tok.start);
        n->kind = NODE_FUNC;
        n->lhs = n->type->params;
        n->type = n->type->base;
    }
    switch (n->kind) {
    case NODE_VAR:
        n->static_storage = s->file_scope || n->storage.kind == TOK_STATIC || n->storage.kind == TOK_EXTERN;
        n->file_scope = s->file_scope;
        if (!s->file_scope && n->storage.kind == TOK_STATIC && is_modifiable_object(n->type))
            note_inline_use(s, n);
        check_storage(s, n);
        check_shape(s, n);
        check_complete(s, n);   /* before check_type, for a message that names n */
        if (!check_type(s, n->type))    /* before check_redeclaration, which compares its array sizes */
            fail_type(n);
        check_variable_size(s, n);
        check_redeclaration(s, n);
        if (n->lhs != NULL) {
            if (!checked)
                check_expression(s, n->lhs);
            if (!is_error(n->type))
                check_initializer(s, n);
        }
        break;
    case NODE_FUNC:
        n->file_scope = s->file_scope;
        check_storage(s, n);
        check_shape(s, n);
        if (!check_type(s, n->type) || !check_void_params(n->lhs))
            fail_type(n);
        for (item = n->lhs; item != NULL; item = item->next)
            check_param(s, item);
        check_variable_size(s, n);
        check_redeclaration(s, n);
        break;
    case NODE_TYPEDEF:
        check_storage(s, n);
        check_shape(s, n);
        if (!check_type(s, n->type))
            fail_type(n);
        note_transparent(n->type, n->attrs);
        if (s->gnu)
            n->aligned = attribute_alignment(s, n->attrs, 1);
        check_variable_size(s, n);
        check_redeclaration(s, n);
        break;
    case NODE_STRUCT:
    case NODE_UNION:
        valid = check_tag_node(s, n);
        if (n->kind == NODE_UNION && has_attribute_called(n->attrs, "transparent_union"))
            tag_of(n)->transparent = 1;
        check_members(s, n);
        for (item = n->lhs; item != NULL; item = item->next)
            check_declaration(s, item);
        check_flexible(s, n);
        if (n->has_body && valid) {     /* complete from its '}' on */
            tag_of(n)->complete = 1;
            lay_out(s, n, attribute_alignment(s, n->attrs, 1));   /* a type's: the last */
        }
        break;
    case NODE_FIELD:
        check_shape(s, n);
        if (n->type->kind == TY_FUNC) { /* C99 6.7.2.1p2 */
            report_type(n, "is a member of function type, which C doesn't allow");
            fail_type(n);
        }
        check_complete(s, n);
        if (!check_type(s, n->type))
            fail_type(n);
        check_variable_size(s, n);
        if (n->lhs != NULL)
            check_bit_field(s, n);
        n->aligned = attribute_alignment(s, n->attrs, 0);   /* the one it asks for, till lay_out */
        break;
    case NODE_ENUM:
        check_tag_node(s, n);
        check_enumerators(s, tag_of(n), n->lhs, has_attribute_called(n->attrs, "packed"));
        if (n->lhs != NULL)
            tag_of(n)->complete = 1;
        break;
    case NODE_STATIC_ASSERT:
        check_static_assert(s, n);
        break;
    case NODE_ASM:
        check_asm(s, n);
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

/* The function's label named by token t, or NULL if it has none so far. */
/* The innermost local label (GNU C) of the name t in scope, or NULL. */
static struct node *find_local_label(struct sema *s, struct token t)
{
    size_t i;

    for (i = s->nlocal_labels; i > 0; i--) {
        if (s->local_labels[i - 1]->tok.len == t.len && memcmp(s->local_labels[i - 1]->tok.start, t.start, t.len) == 0)
            return s->local_labels[i - 1];
    }
    return NULL;
}

/*
 * A goto g, a label asm goto may jump to, or a label's address, &&name (GNU
 * C), to link once the function is read. One whose name a __label__ in scope declares (GNU C) goes to that
 * one's label: it is linked to the label_decl for now.
 */
static void note_goto(struct sema *s, struct node *g)
{
    g->decl = find_local_label(s, g->tok);
    s->gotos = add_node(s->gotos, &s->ngotos, g);
}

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
    struct node *first, *local;

    local = find_local_label(s, label->tok);
    if (local != NULL) {    /* GNU C: the label of a __label__ of a block it is in */
        if (local->decl != NULL) {
            error_at(label->tok, "label '%.*s' is defined twice in the block that declares it: the first is "
                "on line %d", label->tok.len, label->tok.start, local->decl->tok.line);
            return;
        }
        local->decl = label;
        return;
    }
    first = find_label(s, label->tok);
    if (first != NULL) {
        error_at(label->tok, "label '%.*s' is defined twice in one function: the first is on line %d",
            label->tok.len, label->tok.start, first->tok.line);
        return;
    }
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
        if (g->decl != NULL) {  /* a local label's: see note_goto */
            if (g->decl->decl == NULL)
                error_at(g->tok, "label '%.*s' is declared with __label__ on line %d, but not defined in its block",
                    g->tok.len, g->tok.start, g->decl->tok.line);
            g->decl = g->decl->decl;
            continue;
        }
        g->decl = find_label(s, g->tok);
        if (g->decl == NULL)
            error_at(g->tok, "label '%.*s' is not defined in this function", g->tok.len, g->tok.start);
    }
}

/* Compare a and b, two values of the integer type t: below 0 if a < b, 0 if equal, above 0 if a > b. */
static int order_values(const struct sema *s, unsigned long long a, unsigned long long b, const struct type *t)
{
    if (is_negative_value(s, a, t) != is_negative_value(s, b, t))
        return is_negative_value(s, a, t) ? -1 : 1;
    return (a > b) - (a < b);   /* the same sign, so in two's complement as unsigned */
}

/*
 * C99 6.8.4.2: a case's value must be an integer constant expression, and no
 * two in one switch may have the same value once converted to the promoted
 * type of its controlling expression: with an unsigned one, case -1 and case
 * 0xffffffff are the same. A constant whose value isn't known yet is not
 * compared. GNU C's range, case 1 ... 3, is each value from its low end to
 * its high end, both converted, and none of them may be another case's; one
 * whose low end is above its high end has none, which GCC only warns about.
 */
static void check_case(struct sema *s, const struct node *n)
{
    const struct node *range = n->lhs->kind == NODE_RANGE ? n->lhs : NULL;
    unsigned long long v, high;
    enum constness c, c_high;
    size_t i;
    char text[22], text_high[22];

    c = evaluate_constant(s, range != NULL ? range->lhs : n->lhs, &v);
    c_high = range != NULL ? evaluate_constant(s, range->rhs, &high) : c;
    if (c == NOT_CONSTANT || c_high == NOT_CONSTANT)
        error_at(n->tok, "a case value must be an integer constant expression");
    if (c != CONSTANT || c_high != CONSTANT || s->switch_type == NULL)
        return;
    v = converted_value(s, v, s->switch_type);
    high = range != NULL ? converted_value(s, high, s->switch_type) : v;
    if (order_values(s, v, high, s->switch_type) > 0)
        return;     /* an empty range: no value to compare */
    for (i = 0; i < s->ncases; i++) {
        if (order_values(s, v, s->cases[i].high, s->switch_type) > 0 ||
            order_values(s, s->cases[i].value, high, s->switch_type) > 0)
            continue;
        format_value(v, is_signed_type(s, s->switch_type), text);
        if (range == NULL) {
            error_at(n->tok, "case value %s is already used on line %d", text, s->cases[i].label->tok.line);
            return;
        }
        format_value(high, is_signed_type(s, s->switch_type), text_high);
        error_at(n->tok, "case range %s ... %s overlaps the case on line %d", text, text_high,
            s->cases[i].label->tok.line);
        return;
    }
    if (may_be_full(s->ncases))
        s->cases = grow(s->cases, (s->ncases > 0 ? 2 * s->ncases : 1) * sizeof(*s->cases));
    s->cases[s->ncases].value = v;
    s->cases[s->ncases].high = high;
    s->cases[s->ncases].label = n;
    s->ncases++;
}

/*
 * The return statement n (C99 6.8.6.4): in a function returning void, it has
 * no value, not even a void one, but in GNU C, where one of type void, as the
 * kernel's return g(); is, may stand there; in any other, it has one,
 * converted as if by assignment to the return type, unqualified.
 */
static void check_return(struct sema *s, struct node *n)
{
    struct node *f = s->function;
    const char *mismatch;

    if (is_error(f->type))
        return;
    if (f->type->kind == TY_VOID) {
        if (n->lhs != NULL && !(s->gnu && n->lhs->etype != NULL && n->lhs->etype->kind == TY_VOID))
            error_at(n->tok, "'return' with a value, in '%.*s', which returns void", f->tok.len, f->tok.start);
        return;
    }
    if (n->lhs == NULL) {
        error_at(n->tok, "'return' with no value, in '%.*s', which returns one", f->tok.len, f->tok.start);
        return;
    }
    mismatch = assignment_mismatch(s, unqualified(f->type), n->lhs);
    if (mismatch != NULL)
        error_at(n->tok, "the return %s", mismatch);
}

/*
 * The controlling expression of the statement keyword, if, while, do or for:
 * a scalar, a number or a pointer, compared with 0 (C99 6.8.4.1, 6.8.5).
 */
static void check_condition(const struct node *n, const char *keyword)
{
    if (n->etype != NULL && !is_scalar(converted(n->etype)))
        error_at(n->tok, "the condition of '%s' must be a scalar: a number or a pointer", keyword);
}

/*
 * The declaration in a for header, a decl node (C99 6.8.5p3): it declares only
 * objects, and with no storage class but auto or register. The parser gives
 * the first thing declared that is no object as def, a tag even if only
 * mentioned: struct S *p declares S, where no S is in scope.
 */
static void check_for_declaration(const struct node *decl)
{
    const struct node *item, *d = decl->def;

    for (item = decl->lhs; item != NULL; item = item->next) {
        if (item->kind == NODE_VAR && (item->storage.kind == TOK_STATIC || item->storage.kind == TOK_EXTERN)) {
            error_at(item->tok, "'%.*s' can't be declared '%.*s' in a for header: only auto or register",
                item->tok.len, item->tok.start, item->storage.len, item->storage.start);
        }
    }
    if (d == NULL)
        return;
    if (d->kind == NODE_STRUCT || d->kind == NODE_UNION || d->kind == NODE_ENUM) {
        error_at(d->tok, "a for header declares the tag '%s %.*s', but may declare only objects",
            tag_kind_name(d->kind), d->tok.len, d->tok.start);
    } else {
        error_at(d->tok, "'%.*s' is declared in a for header, which may declare only objects", d->tok.len,
            d->tok.start);
    }
}

/*
 * A statement, and the statements, declarations and expressions inside it.
 * A declaration has no statement inside it, and nor has an expression.
 */
static void check_statement(struct sema *s, struct node *n)
{
    struct node *item;
    size_t outer, outer_block, i;
    struct node *outer_default;
    const struct type *outer_type;
    struct case_value *outer_cases;
    size_t outer_ncases;

    switch (n->kind) {
    case NODE_BLOCK:
        outer = s->nlocal_labels;   /* GNU C: its local labels are in scope until its end */
        outer_block = s->block_labels;
        s->block_labels = outer;
        for (item = n->lhs; item != NULL; item = item->next)
            check_statement(s, item);
        s->nlocal_labels = outer;
        s->block_labels = outer_block;
        break;
    case NODE_LABEL_DECL:
        for (i = s->block_labels; i < s->nlocal_labels; i++) {
            if (s->local_labels[i]->tok.len == n->tok.len &&
                memcmp(s->local_labels[i]->tok.start, n->tok.start, n->tok.len) == 0) {
                error_at(n->tok, "label '%.*s' is declared twice with __label__ in one block", n->tok.len,
                    n->tok.start);
                break;
            }
        }
        if (i == s->nlocal_labels)
            s->local_labels = add_node(s->local_labels, &s->nlocal_labels, n);
        break;
    case NODE_ASM:
        check_asm(s, n);
        break;
    case NODE_VAR:
    case NODE_FUNC:
    case NODE_TYPEDEF:
    case NODE_STRUCT:
    case NODE_UNION:
    case NODE_ENUM:
    case NODE_STATIC_ASSERT:
        check_declaration(s, n);
        break;
    case NODE_DECL:
        check_for_declaration(n);
        for (item = n->lhs; item != NULL; item = item->next)
            check_declaration(s, item);
        break;
    case NODE_EXPR:
        check_expression(s, n->lhs);
        break;
    case NODE_RETURN:
        if (n->lhs != NULL)
            check_expression(s, n->lhs);
        check_return(s, n);
        break;
    case NODE_IF:
        check_expression(s, n->lhs);
        check_condition(n->lhs, "if");
        check_statement(s, n->rhs);
        if (n->els != NULL)
            check_statement(s, n->els);
        break;
    case NODE_WHILE:
        check_expression(s, n->lhs);
        check_condition(n->lhs, "while");
        check_loop_body(s, n->rhs);
        break;
    case NODE_FOR:
        /* the header's three parts, each a declaration, an expression or empty */
        for (item = n->lhs; item != NULL; item = item->next)
            check_statement(s, item);
        if (n->lhs->next->kind == NODE_EXPR)    /* no condition is as good as 1 */
            check_condition(n->lhs->next->lhs, "for");
        check_loop_body(s, n->rhs);
        break;
    case NODE_DO:
        check_loop_body(s, n->lhs);
        check_expression(s, n->rhs);
        check_condition(n->rhs, "do");
        break;
    case NODE_SWITCH:
        check_expression(s, n->lhs);
        /* a switch inside it has a default and cases of its own */
        outer_default = s->default_label;
        outer_type = s->switch_type;
        outer_cases = s->cases;
        outer_ncases = s->ncases;
        s->default_label = NULL;
        s->switch_type = NULL;
        if (n->lhs->etype != NULL && is_integer(converted(n->lhs->etype)))
            s->switch_type = promoted(operand_type(s, n->lhs));
        s->cases = NULL;
        s->ncases = 0;
        s->switches++;
        check_statement(s, n->rhs);
        s->switches--;
        free(s->cases);
        s->default_label = outer_default;
        s->switch_type = outer_type;
        s->cases = outer_cases;
        s->ncases = outer_ncases;
        break;
    case NODE_CASE:
        /* C99 6.8.4.2: a case label is in a switch's body, however deep */
        if (s->switches == 0)
            error_at(n->tok, "'case' outside a switch");
        if (n->lhs->kind == NODE_RANGE) {
            check_expression(s, n->lhs->lhs);
            check_expression(s, n->lhs->rhs);
        } else {
            check_expression(s, n->lhs);
        }
        if (s->switches > 0)
            check_case(s, n);
        check_statement(s, n->rhs);
        break;
    case NODE_DEFAULT:
        if (s->switches == 0)
            error_at(n->tok, "'default' outside a switch");
        /* C99 6.8.4.2: at most one default in a switch */
        else if (s->default_label != NULL)
            error_at(n->tok, "a second 'default' in one switch: the first is on line %d", s->default_label->tok.line);
        else
            s->default_label = n;
        check_statement(s, n->lhs);
        break;
    case NODE_LABEL:
        check_label(s, n);
        check_statement(s, n->lhs);
        break;
    case NODE_GOTO:
        note_goto(s, n);
        break;
    case NODE_COMPUTED_GOTO:    /* GNU C: goto *p, to a pointer, which an array isn't before it is converted */
        check_expression(s, n->lhs);
        if (n->lhs->etype != NULL && n->lhs->etype->kind != TY_PTR)
            error_at(n->tok, "'goto *' needs a pointer");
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

void check(struct node *unit, const struct options *options)
{
    struct sema s;
    struct node *n;
    struct type *t;
    struct inline_use *u;
    size_t i;

    memset(&s, 0, sizeof(s));   /* every count 0 and every list empty, as alloc() leaves memory */
    s.target = options->target;
    s.gnu = options->gnu;
    for (n = unit->lhs; n != NULL; n = n->next) {
        s.file_scope = 1;
        check_declaration(&s, n);
        s.file_scope = 0;
        s.nlabels = 0;  /* each function has labels of its own */
        s.ngotos = 0;
        s.nundeclared = 0;
        if (n->kind == NODE_FUNC && n->rhs != NULL) {
            check_definition(n);
            s.function = n;
            check_statement(&s, n->rhs);
            s.function = NULL;
            link_gotos(&s);
        }
    }
    link_latest(unit);
    for (i = 0; i < s.ninline_uses; i++) {
        u = &s.inline_uses[i];
        if (!is_inline_definition(u->function))
            continue;
        if (u->at->kind == NODE_VAR) {
            error_at(u->at->tok, "'%.*s' is a modifiable static object, which the inline definition of '%.*s', "
                "of external linkage, can't define", u->at->tok.len, u->at->tok.start, u->function->tok.len,
                u->function->tok.start);
        } else {
            error_at(u->at->tok, "'%.*s' has internal linkage, which the inline definition of '%.*s', of external "
                "linkage, can't refer to", u->at->tok.len, u->at->tok.start, u->function->tok.len,
                u->function->tok.start);
        }
    }
    /* C99 6.7.4p6: a function declared inline at file scope, of external linkage, is defined in the file */
    for (n = unit->lhs; n != NULL; n = n->next) {
        if (n->kind == NODE_FUNC && n->is_inline && !is_internal(n) && !is_defined(n) && !is_gnu_inline(n)) {
            error_at(n->tok, "'%.*s' is declared inline, of external linkage, but never defined in the file",
                n->tok.len, n->tok.start);
        }
    }
    /* C99 6.9.2: a tentative definition takes its type as the file leaves it */
    for (i = 0; i < s.ntentative; i++) {
        t = s.tentative[i]->type;
        if (!is_complete(t)) {
            error_at(s.tentative[i]->tok, "'%.*s' has incomplete type '%s %.*s', which no body in the file completes",
                s.tentative[i]->tok.len, s.tentative[i]->tok.start, tag_kind_name(tag_node_kind(t->kind)), t->tag.len,
                t->tag.start);
        }
    }
    free(s.labels);
    free(s.undeclared);
    free(s.gotos);
    free(s.failed_nodes);
    free(s.tentative);
    free(s.members);
    free(s.inline_uses);
}
