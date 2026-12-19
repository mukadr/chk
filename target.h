#ifndef TARGET_H
#define TARGET_H

#include "type.h"

/*
 * The size of a type in bytes, and its alignment: the alignment is the one a
 * member of a struct gets, so on i386 a double member is aligned to 4.
 */
struct layout {
    int size;
    int align;
};

/*
 * A target, the machine a program is for: the sizes of its types, and the
 * macros that describe it. char, signed char and unsigned char are 1 byte
 * everywhere, as C says, and so is _Bool on every target chk knows. The signed
 * and unsigned types of a size are laid out alike. A complex type is two of its
 * real type, aligned as one.
 */
struct target {
    const char *name;           /* as given to --target, such as x86_64-linux */
    struct layout shorts;
    struct layout ints;
    struct layout longs;
    struct layout long_longs;
    struct layout pointers;
    struct layout floats;
    struct layout doubles;
    struct layout long_doubles;
    struct layout va_lists;     /* __builtin_va_list */
    int char_signed;            /* 1 if plain char is signed */
    enum type_kind size_type;   /* the type of sizeof, size_t */
    enum type_kind ptrdiff_type;    /* the type of a pointer difference, ptrdiff_t */
    enum type_kind wchar_type;  /* the type of L'x', wchar_t */
    const char *const *macros;  /* the macros it predefines, as #define has them, then a NULL */
};

const struct target *find_target(const char *name);
const struct target *default_target(void);
int basic_size(const struct target *target, enum type_kind kind);

#endif
