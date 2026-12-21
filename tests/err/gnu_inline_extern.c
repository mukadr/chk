/* options: -std=gnu11 */
/* expect: 'x' has internal linkage, which the inline definition of 'f', of external linkage, can't refer to */
/* With gnu_inline, extern inline makes the inline definition, which may not refer to what has internal linkage: GCC warns. */
static int x;
extern inline __attribute__((gnu_inline)) int f(void) { return x; }
