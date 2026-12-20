#include <string.h>
#include "builtins.h"
#include "chk.h"

/*
 * The GCC built-ins that chk knows, in GNU C: those the Linux kernel uses, or
 * asks __has_builtin about (ROADMAP.md, "Linux kernel design"). GCC knows them
 * all, as __has_builtin(name) says; it knows many more, which chk doesn't yet.
 * Some are keywords to the parser, as they take a type: __builtin_offsetof,
 * __builtin_va_arg, __builtin_types_compatible_p. The rest are functions.
 * Sorted by name, as strcmp orders them.
 */
static const char *const builtins[] = {
    "__builtin_add_overflow", "__builtin_addcll", "__builtin_alloca", "__builtin_bswap16", "__builtin_bswap32",
    "__builtin_bswap64", "__builtin_choose_expr", "__builtin_clz", "__builtin_clzl", "__builtin_clzll",
    "__builtin_constant_p", "__builtin_counted_by_ref", "__builtin_ctz", "__builtin_ctzl", "__builtin_ctzll",
    "__builtin_dynamic_object_size", "__builtin_expect", "__builtin_extract_return_addr", "__builtin_ffs",
    "__builtin_frame_address", "__builtin_free", "__builtin_has_attribute", "__builtin_isdigit",
    "__builtin_memcmp", "__builtin_memcpy", "__builtin_memmove", "__builtin_memset", "__builtin_mul_overflow",
    "__builtin_object_size", "__builtin_offsetof", "__builtin_prefetch", "__builtin_return_address",
    "__builtin_strcmp", "__builtin_strlen", "__builtin_sub_overflow", "__builtin_subcll",
    "__builtin_thread_pointer", "__builtin_types_compatible_p", "__builtin_unreachable", "__builtin_va_arg",
    "__builtin_va_copy", "__builtin_va_end", "__builtin_va_start"
};

/* Is the name of len characters one of chk's GCC built-ins? */
int is_gnu_builtin(const char *name, int len)
{
    size_t i;

    for (i = 0; i < ARRAY_SIZE(builtins); i++) {
        if (strncmp(builtins[i], name, len) == 0 && builtins[i][len] == '\0')
            return 1;
    }
    return 0;
}
