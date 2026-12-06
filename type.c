#include "type.h"

/* One shared type per basic kind: every int is the same struct type. */
struct type *type_basic(enum type_kind kind)
{
    static struct type basic[TY_ULONG + 1];     /* TY_ULONG is the last basic kind */

    basic[kind].kind = kind;
    return &basic[kind];
}

/* The canonical spelling: long unsigned int and unsigned long both print as "unsigned long". */
const char *type_name(const struct type *t)
{
    switch (t->kind) {
    case TY_VOID:
        return "void";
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
    }
    return "?";
}
