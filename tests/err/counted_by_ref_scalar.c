/* options: -std=gnu11 */
/* expect: the argument of '__builtin_counted_by_ref' must be an array or a pointer */
/* A member that is neither counts nothing. */
struct F { unsigned char n; int a[] __attribute__((counted_by(n))); } *p;
void f(void) { __builtin_counted_by_ref(p->n); }
