/* options: -std=gnu11 */
/* expect: 'f' is declared inline, of external linkage, but never defined in the file */
/* GCC ignores gnu_inline on a declaration that isn't inline: f keeps C99's meaning, and must be defined. */
inline int f(void);
int f(void) __attribute__((gnu_inline));
