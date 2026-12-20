/* options: -std=gnu11 */
/* expect: can't #undef '__has_builtin': GNU C predefines it */
/* In GNU C the name is GCC's own. */
#undef __has_builtin
