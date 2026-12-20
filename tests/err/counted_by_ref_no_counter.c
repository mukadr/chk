/* options: -std=gnu11 */
/* expect: 'count' is not a member of 'struct F' */
/* The attribute must name a member of the struct. */
struct F { unsigned char n; int a[] __attribute__((counted_by(count))); } *p;
void f(void) { __builtin_counted_by_ref(p->a); }
