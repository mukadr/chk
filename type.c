#include "alloc.h"
#include "type.h"

/* One shared type per basic kind: every int is the same struct type. */
struct type *type_basic(enum type_kind kind)
{
    static struct type basic[TY_PTR];   /* the basic kinds all come before TY_PTR */

    basic[kind].kind = kind;
    return &basic[kind];
}

/* The type of a declaration whose own type has an error, already reported: see fail_type in sema.c. */
struct type *type_error(void)
{
    static struct type error;

    error.kind = TY_ERROR;
    return &error;
}

/* A new type derived from base. Like nodes, types are never freed. */
static struct type *derived(enum type_kind kind, struct type *base)
{
    struct type *t;

    t = alloc(sizeof(*t));
    t->kind = kind;
    t->base = base;
    return t;
}

/*
 * t with the qualifiers quals added. t itself is never changed: a basic type is
 * shared by every use, and a typedef's type by every use of the name, so a
 * qualified one is a copy. An array is never qualified itself; its elements are
 * (C89 6.5.3): with typedef int A[3], const A a is const int a[3].
 */
struct type *qualified(struct type *t, int quals)
{
    struct type *q;

    if (quals == 0 || (t->kind != TY_ARRAY && (t->quals | quals) == t->quals))
        return t;
    q = derived(t->kind, t->base);
    *q = *t;
    if (t->kind == TY_ARRAY)
        q->base = qualified(t->base, quals);    /* the brackets' own fields stay as they are */
    else
        q->quals |= quals;
    return q;
}

/*
 * GNU C: t, as a use of the name of typedef_node gives it, when the typedef
 * has attributes: a copy that links to it, so that its aligned applies to
 * this use, as the kernel's typedef u64 __aligned_u64 __attribute__((aligned(8)))
 * is 8-aligned on i386 too. t itself is shared, a basic type by every use.
 */
struct type *named_type(struct type *t, struct node *typedef_node)
{
    struct type *u = derived(t->kind, t->base);

    *u = *t;
    u->named = typedef_node;
    return u;
}

/*
 * t with no qualifiers: at the top, and in an array's elements, as an array is
 * as qualified as they are (C23 6.2.5). What __typeof_unqual__ makes of it.
 */
struct type *without_quals(struct type *t)
{
    struct type *u;

    if (t->kind != TY_ARRAY && t->quals == 0)
        return t;
    u = derived(t->kind, t->base);
    *u = *t;
    if (t->kind == TY_ARRAY)
        u->base = without_quals(t->base);
    else
        u->quals = 0;
    return u;
}

/* A pointer to base. */
struct type *pointer_to(struct type *base)
{
    return derived(TY_PTR, base);
}

/* An array of base. size is the size expression, kept as written: it is not evaluated. */
struct type *array_of(struct type *base, struct node *size)
{
    struct type *t;

    t = derived(TY_ARRAY, base);
    t->size = size;
    return t;
}

/* A function returning base, with the given parameters. */
struct type *func_returning(struct type *base, struct node *params)
{
    struct type *t;

    t = derived(TY_FUNC, base);
    t->params = params;
    return t;
}

/*
 * A struct, union or enum type with the given tag. Every struct S makes a type of its
 * own, which the parser then links to the node of its tag, in decl.
 */
struct type *tagged_type(enum type_kind kind, struct token tag)
{
    struct type *t;

    t = derived(kind, NULL);
    t->tag = tag;
    return t;
}

/*
 * The type of the expression expr, as typeof names it, which only the semantic
 * phase knows: it writes that type over this one (see resolve_typeof in sema.c).
 * Each typeof makes a type of its own, so every use of it sees the result.
 */
struct type *typeof_type(struct node *expr, int unqual)
{
    struct type *t;

    t = derived(TY_TYPEOF, NULL);
    t->expr = expr;
    t->unqual = unqual;
    return t;
}

/* Is t named by a tag: a struct, a union or an enum? */
int is_tagged(const struct type *t)
{
    return t->kind == TY_STRUCT || t->kind == TY_UNION || t->kind == TY_ENUM;
}

/*
 * The canonical spelling of a basic type: long unsigned int and unsigned long
 * both print as "unsigned long". The dump spells pointers, arrays and
 * functions itself, the way C declares them.
 */
const char *type_name(const struct type *t)
{
    switch (t->kind) {
    case TY_VOID:
        return "void";
    case TY_BOOL:
        return "_Bool";
    case TY_CHAR:
        return "char";
    case TY_SCHAR:
        return "signed char";
    case TY_UCHAR:
        return "unsigned char";
    case TY_SHORT:
        return "short";
    case TY_USHORT:
        return "unsigned short";
    case TY_INT:
        return "int";
    case TY_UINT:
        return "unsigned int";
    case TY_LONG:
        return "long";
    case TY_ULONG:
        return "unsigned long";
    case TY_LLONG:
        return "long long";
    case TY_ULLONG:
        return "unsigned long long";
    case TY_INT128:
        return "__int128";
    case TY_UINT128:
        return "unsigned __int128";
    case TY_FLOAT:
        return "float";
    case TY_DOUBLE:
        return "double";
    case TY_LDOUBLE:
        return "long double";
    case TY_FLOAT32:
        return "_Float32";
    case TY_FLOAT64:
        return "_Float64";
    case TY_FLOAT32X:
        return "_Float32x";
    case TY_FLOAT64X:
        return "_Float64x";
    case TY_FLOAT128:
        return "_Float128";
    case TY_CFLOAT:
        return "float _Complex";
    case TY_CDOUBLE:
        return "double _Complex";
    case TY_CLDOUBLE:
        return "long double _Complex";
    case TY_VA_LIST:
        return "__builtin_va_list";
    case TY_PTR:
        return "pointer";
    case TY_ARRAY:
        return "array";
    case TY_FUNC:
        return "function";
    case TY_STRUCT:
        return "struct";
    case TY_UNION:
        return "union";
    case TY_ENUM:
        return "enum";
    case TY_TYPEOF:
        return "typeof";
    case TY_ERROR:
        return "error";
    }
    return "?";
}
