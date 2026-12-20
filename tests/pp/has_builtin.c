/* options: -std=gnu11 */
/* GNU C's __has_builtin is 1 for a GCC built-in chk knows, function or keyword, and 0 for any other name. */
#define EXPECT __builtin_expect
#if __has_builtin(__builtin_expect) && __has_builtin(EXPECT)
macros_are_expanded_first
#endif
#ifndef __has_builtin
no_has_builtin
#endif
__has_builtin(__builtin_offsetof) __has_builtin(__builtin_add_overflow) __has_builtin(__builtin_va_list)
__has_builtin(__builtin_alloca_uninitialized) __has_builtin(x)
