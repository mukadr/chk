#ifndef TARGET_H
#define TARGET_H

#include "type.h"

/*
 * The size of a type in bytes, and its alignment: the alignment is the one a
 * member of a struct gets, so on i386 a double member is aligned to 4, which
 * _Alignof gives. prefer is GCC's preferred alignment, which its __alignof__
 * gives, where it differs, else 0: on i386, 8 for long long and double.
 */
struct layout {
    int size;
    int align;
    int prefer;
};

/*
 * A floating format: the numbers a floating type can hold, as <float.h> gives
 * them (C99 5.2.4.2.2). max, epsilon and min are written as GCC writes them,
 * with no suffix: the type that has the format adds its own.
 */
struct float_format {
    int mant_dig;           /* digits of the significand, in base 2 */
    int dig;                /* decimal digits that survive a round trip through the type */
    int min_exp;            /* the exponent range, in base 2 and in base 10 */
    int min_10_exp;
    int max_exp;
    int max_10_exp;
    int decimal_dig;        /* decimal digits that tell any two values apart */
    const char *max;        /* the largest value */
    const char *epsilon;    /* the gap between 1 and the next value up */
    const char *min;        /* the smallest normalized value above 0 */
};

/*
 * What GCC's __builtin_va_list is, which decides whether a null pointer may be
 * one: see va_list_takes_null in sema.c.
 */
enum va_list_kind {
    VA_LIST_ARRAY,      /* an array of one struct, so a parameter of the type is a pointer */
    VA_LIST_POINTER,    /* a char * */
    VA_LIST_STRUCT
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
    enum va_list_kind va_list_kind;
    int function_align;         /* GNU C's __alignof__ of a function type, which GCC gives as its code's */
    int unnamed_bit_fields_align;   /* 1 if an unnamed bit-field's type aligns its struct, as on aarch64, not on x86 */
    int char_signed;            /* 1 if plain char is signed */
    enum type_kind size_type;   /* the type of sizeof, size_t */
    enum type_kind ptrdiff_type;    /* the type of a pointer difference, ptrdiff_t */
    enum type_kind wchar_type;  /* the type of L'x', wchar_t */
    const struct float_format *float_format;    /* the formats of float, double and long double */
    const struct float_format *double_format;
    const struct float_format *long_double_format;
    int flt_eval_method;        /* FLT_EVAL_METHOD: 2 if float and double are computed as long double */
    int clang_limits;           /* 1 to write the limits as Clang does, the system's compiler, and not as GCC */
    const char *const *macros;  /* the macros it predefines, as #define has them, then a NULL */
};

const struct target *find_target(const char *name);
const struct target *default_target(void);
int has_int128(const struct target *target);
int basic_size(const struct target *target, enum type_kind kind);
int basic_align(const struct target *target, enum type_kind kind, int preferred);

#endif
