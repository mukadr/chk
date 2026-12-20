/* options: -std=gnu11 */
/* expect: 'x' undeclared */
/* The name is declared after its initializer, which can't use it. */
void f(void) { __auto_type x = x + 1; }
