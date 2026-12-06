#ifndef TYPE_H
#define TYPE_H

/*
 * Types. A node with no type has a NULL type pointer. Types are never freed.
 * char, signed char and unsigned char are three different types in C.
 */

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
    TY_PTR
};

struct type {
    enum type_kind kind;
    struct type *base;      /* TY_PTR: the type pointed to */
};

struct type *type_basic(enum type_kind kind);
struct type *pointer_to(struct type *base);
const char *type_name(const struct type *t);

#endif
