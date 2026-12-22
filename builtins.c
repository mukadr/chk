#include <string.h>
#include "builtins.h"
#include "chk.h"

/*
 * The GCC built-ins that chk knows, in GNU C: those the Linux kernel uses, or
 * asks __has_builtin about (ROADMAP.md, "Linux kernel design"). GCC knows them
 * all, as __has_builtin(name) says; it knows many more, which chk doesn't yet.
 * Sorted by name, as strcmp orders them.
 *
 * Each has its prototype, as GCC declares it, in a code the parser reads (see
 * predeclare in parser.c): the return type's letter, a ':', then a letter for
 * each parameter, and a '.' for a '...'; "v:" takes nothing. A '?' for the
 * parameters declares it with no prototype, as for one that takes any type,
 * as __builtin_constant_p does, or any floating one, as __builtin_isnan does,
 * or whose type the semantic phase works out, as __builtin_counted_by_ref's.
 * The letters:
 *
 *     v void        b _Bool       i int         u unsigned int
 *     l long        L unsigned long   q long long   Q unsigned long long
 *     h unsigned short   U the 64-bit unsigned type, unsigned long or long long
 *     z size_t      p void *      P const void *      s const char *
 *     R unsigned long long *    f float       d double      D long double
 *
 * NULL is for one that is no function: a keyword to the parser, as it takes
 * a type (__builtin_offsetof, __builtin_va_arg, __builtin_types_compatible_p)
 * or has the type of the operand it chooses (__builtin_choose_expr), or takes
 * an attribute (__builtin_has_attribute);
 * one the parser declares in C too (__builtin_va_start and its kind); or one
 * chk doesn't know the type of yet.
 */
static const struct builtin builtins[] = {
    { "__builtin_add_overflow", "b?" }, { "__builtin_addcll", "Q:QQQR" }, { "__builtin_alloca", "p:z" },
    { "__builtin_bswap16", "h:h" }, { "__builtin_bswap32", "u:u" }, { "__builtin_bswap64", "U:U" },
    { "__builtin_choose_expr", NULL }, { "__builtin_clrsb", "i:i" }, { "__builtin_clrsbl", "i:l" },
    { "__builtin_clrsbll", "i:q" }, { "__builtin_clz", "i:u" }, { "__builtin_clzl", "i:L" },
    { "__builtin_clzll", "i:Q" }, { "__builtin_constant_p", "i?" }, { "__builtin_counted_by_ref", "p?" },
    { "__builtin_ctz", "i:u" }, { "__builtin_ctzl", "i:L" }, { "__builtin_ctzll", "i:Q" },
    { "__builtin_dynamic_object_size", "z:Pi" }, { "__builtin_expect", "l:ll" },
    { "__builtin_extract_return_addr", "p:p" }, { "__builtin_ffs", "i:i" }, { "__builtin_ffsl", "i:l" },
    { "__builtin_ffsll", "i:q" }, { "__builtin_frame_address", "p:u" }, { "__builtin_free", "v:p" },
    { "__builtin_has_attribute", NULL }, { "__builtin_huge_val", "d:" }, { "__builtin_huge_valf", "f:" },
    { "__builtin_huge_vall", "D:" }, { "__builtin_inf", "d:" }, { "__builtin_inff", "f:" },
    { "__builtin_infl", "D:" }, { "__builtin_isdigit", "i:i" }, { "__builtin_isfinite", "i?" },
    { "__builtin_isinf", "i?" }, { "__builtin_isinf_sign", "i?" }, { "__builtin_isnan", "i?" },
    { "__builtin_isnormal", "i?" }, { "__builtin_memcmp", "i:PPz" },
    { "__builtin_memcpy", "p:pPz" }, { "__builtin_memmove", "p:pPz" }, { "__builtin_memset", "p:piz" },
    { "__builtin_mul_overflow", "b?" }, { "__builtin_nan", "d:s" }, { "__builtin_nanf", "f:s" },
    { "__builtin_nanl", "D:s" }, { "__builtin_object_size", "z:Pi" }, { "__builtin_offsetof", NULL },
    { "__builtin_parity", "i:u" }, { "__builtin_parityl", "i:L" }, { "__builtin_parityll", "i:Q" },
    { "__builtin_popcount", "i:u" }, { "__builtin_popcountl", "i:L" }, { "__builtin_popcountll", "i:Q" },
    { "__builtin_prefetch", "v:P." }, { "__builtin_return_address", "p:u" },
    { "__builtin_signbit", "i?" }, { "__builtin_strcmp", "i:ss" },
    { "__builtin_strlen", "z:s" }, { "__builtin_sub_overflow", "b?" }, { "__builtin_subcll", "Q:QQQR" },
    { "__builtin_thread_pointer", "p:" }, { "__builtin_types_compatible_p", NULL }, { "__builtin_unreachable", "v:" },
    { "__builtin_va_arg", NULL }, { "__builtin_va_copy", NULL }, { "__builtin_va_end", NULL },
    { "__builtin_va_start", NULL },
};

/* Is the name of len characters one of chk's GCC built-ins? */
int is_gnu_builtin(const char *name, int len)
{
    size_t i;

    for (i = 0; i < ARRAY_SIZE(builtins); i++) {
        if (strncmp(builtins[i].name, name, len) == 0 && builtins[i].name[len] == '\0')
            return 1;
    }
    return 0;
}

/* The i-th of chk's GCC built-ins, in the order above, or NULL past the last. */
const struct builtin *gnu_builtin(size_t i)
{
    return i < ARRAY_SIZE(builtins) ? &builtins[i] : NULL;
}
