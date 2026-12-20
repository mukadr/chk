/* options: -std=gnu11 */
/* expect: the expression of '_Static_assert' must be an integer constant expression */
/* Only a string literal's length is folded: an array's contents may change. */
char g[4];
_Static_assert(__builtin_strlen(g) == 0, "");
