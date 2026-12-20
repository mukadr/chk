/* options: -std=gnu11 */
/* expect: expected type, found '1' */
/* Its operands are type names, not expressions. */
int a = __builtin_types_compatible_p(1, int);
