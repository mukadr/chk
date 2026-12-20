/* expect: argument 1 of 'takes' uses the value of a void expression, which has none */
void takes(int n);
void g(void);
void f(void) { takes(g()); }
