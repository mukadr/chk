#ifndef TYPE_H
#define TYPE_H

/*
 * Types. A node with no type has a NULL type pointer. Types are never freed.
 * char, signed char and unsigned char are three different types in C.
 */

struct node;    /* an array's size is an expression, see ast.h */

enum type_kind {
    TY_VOID,
    TY_CHAR,
    TY_SCHAR,
    TY_UCHAR,
    TY_SHORT,
    TY_USHORT,
    TY_INT,
    TY_UINT,
    TY_LONG,
    TY_ULONG,
    TY_PTR,
    TY_ARRAY
};

struct type {
    enum type_kind kind;
    struct type *base;      /* TY_PTR: the type pointed to; TY_ARRAY: the element type */
    struct node *size;      /* TY_ARRAY: the size expression, or NULL for [] */
};

struct type *type_basic(enum type_kind kind);
struct type *pointer_to(struct type *base);
struct type *array_of(struct type *base, struct node *size);
const char *type_name(const struct type *t);

#endif
