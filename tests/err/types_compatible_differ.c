/* options: -std=gnu11 */
/* expect: static assertion failed */
/* int and long are distinct types, even where they have one size. */
_Static_assert(__builtin_types_compatible_p(int, long), "differ");
