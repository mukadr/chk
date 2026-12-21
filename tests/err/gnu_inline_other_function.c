/* options: -std=gnu11 */
/* expect: 'x' has internal linkage, which the inline definition of 'h', of external linkage, can't refer to */
/* gnu_inline counts only for the function it is on. */
static int x;
inline __attribute__((gnu_inline)) int f(void) { return x; }
inline int h(void) { return x; }
