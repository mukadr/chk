#ifndef TYPE_H
#define TYPE_H

#include "scanner.h"

/*
 * Types. A node with no type has a NULL type pointer. Types are never freed.
 * char, signed char and unsigned char are three different types in C.
 */

struct node;    /* an array's size and a function's parameters are nodes, see ast.h */

enum type_kind {
    TY_VOID,
    TY_BOOL,        /* _Bool (C99) */
    TY_CHAR,
    TY_SCHAR,
    TY_UCHAR,
    TY_SHORT,
    TY_USHORT,
    TY_INT,
    TY_UINT,
    TY_LONG,
    TY_ULONG,
    TY_LLONG,
    TY_ULLONG,
    TY_INT128,      /* __int128, GNU C's, on a target whose long is 8 bytes: see has_int128 */
    TY_UINT128,     /* unsigned __int128 */
    TY_FLOAT,
    TY_DOUBLE,
    TY_LDOUBLE,
    TY_FLOAT32,     /* GNU C's _Float32, float's format, but a type of its own: see arithmetic_type in sema.c */
    TY_FLOAT64,     /* _Float64, double's format */
    TY_FLOAT32X,    /* _Float32x, double's format too */
    TY_FLOAT64X,    /* _Float64x, long double's format */
    TY_FLOAT128,    /* _Float128, IEEE's quadruple precision */
    TY_CFLOAT,      /* float _Complex (C99) */
    TY_CDOUBLE,     /* double _Complex */
    TY_CLDOUBLE,    /* long double _Complex */
    TY_VA_LIST,     /* __builtin_va_list, GCC's: see predeclare in parser.c */
    TY_PTR,         /* the kinds from here on are allocated: keep the basic ones above this */
    TY_ARRAY,
    TY_FUNC,
    TY_STRUCT,
    TY_UNION,
    TY_ENUM,
    TY_TYPEOF,      /* typeof of an expression, until the semantic phase knows its type (GNU C) */
    TY_ERROR        /* of a declaration whose type has an error: compatible with any type */
};

/* The type qualifiers, as flags: a type can have any of them together. restrict is C99. */
enum {
    Q_CONST = 1,
    Q_VOLATILE = 2,
    Q_RESTRICT = 4,
    Q_SEG_GS = 8,           /* GNU C on x86: an object in the address space of the gs segment */
    Q_SEG_FS = 16           /* and of the fs segment */
};

struct type {
    enum type_kind kind;
    int quals;              /* any of Q_CONST, Q_VOLATILE, Q_RESTRICT, Q_SEG_GS and Q_SEG_FS, or 0 */
    struct type *base;      /* TY_PTR: the type pointed to; TY_ARRAY: the element type;
                               TY_FUNC: the return type */
    struct node *size;      /* TY_ARRAY: the size expression, or NULL for [] and [*] */
    int array_quals;        /* TY_ARRAY: the qualifiers inside the brackets, [const 3] (C99) */
    int array_static;       /* TY_ARRAY: 1 for [static 3] (C99) */
    int array_star;         /* TY_ARRAY: 1 for [*], a variable length array of unknown size (C99) */
    struct node *params;    /* TY_FUNC: a list of param nodes, or NULL for () */
    struct token tag;       /* TY_STRUCT, TY_UNION, TY_ENUM: the tag's name, or len 0 if untagged */
    struct node *decl;      /* TY_STRUCT, TY_UNION, TY_ENUM: the node of its tag: see "Tag design" */
    struct node *expr;      /* TY_TYPEOF: the expression whose type it is */
    int unqual;             /* TY_TYPEOF: 1 for __typeof_unqual__, which drops the qualifiers */
    int auto_type;          /* TY_TYPEOF: 1 for __auto_type, whose expression is its object's initializer,
                               converted as a value is */
    struct node *attrs;     /* TY_PTR: attribute nodes written after its '*', in GNU C, or NULL */
    struct node *named;     /* the typedef node whose name gave this type, if it has attributes, which
                               apply to the type too (GNU C), or NULL: see named_type */
};

struct type *type_basic(enum type_kind kind);
struct type *type_error(void);
struct type *qualified(struct type *t, int quals);
struct type *without_quals(struct type *t);
struct type *named_type(struct type *t, struct node *typedef_node);
struct type *pointer_to(struct type *base);
struct type *array_of(struct type *base, struct node *size);
struct type *func_returning(struct type *base, struct node *params);
struct type *tagged_type(enum type_kind kind, struct token tag);
struct type *typeof_type(struct node *expr, int unqual);
int is_tagged(const struct type *t);
const char *type_name(const struct type *t);

#endif
