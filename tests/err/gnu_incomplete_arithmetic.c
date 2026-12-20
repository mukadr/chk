/* options: -std=gnu11 */
/* expect: arithmetic on a pointer to an incomplete type */
/* Only void and functions have a size in GNU C: a struct before its body has none still. */
struct S *sp;
void f(void) { sp = sp + 1; }
