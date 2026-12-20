/* options: -std=gnu11 */
/* builtins.c's table is searched by name: the first and the last of it must be found, and a name between two of it not. */
#if !__has_builtin(__builtin_add_overflow) || !__has_builtin(__builtin_va_start) || __has_builtin(__builtin_bswap)
#error the table of built-ins is not searched right
#endif
