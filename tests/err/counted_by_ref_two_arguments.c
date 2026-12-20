/* options: -std=gnu11 */
/* expect: '__builtin_counted_by_ref' takes one argument */
/* It takes the member alone. */
struct F { unsigned char n; int a[] __attribute__((counted_by(n))); } *p;
void f(void) { __builtin_counted_by_ref(p->a, 1); }
