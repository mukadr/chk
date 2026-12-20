/* expect: argument 2 of 'some' uses the value of a void expression, which has none */
int some(const char *fmt, ...);
void g(void);
void f(void) { some("x", g()); }   /* past the parameters, an argument still can't be void */
