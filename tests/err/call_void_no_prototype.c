/* expect: argument 1 of 'old' uses the value of a void expression, which has none */
int old();
void g(void);
void f(void) { old(g()); }
