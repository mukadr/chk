/* options: -std=gnu11 */
/* expect: the first operand of '?:' must be a scalar: a number or a pointer */
/* It is a condition still. */
struct S { int x; } s;
void f(void) { (void) (s ?: s); }
