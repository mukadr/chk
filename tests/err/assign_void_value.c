/* expect: the assignment uses the value of a void expression, which has none */
void g(void);
int i;
void f(void) { i = g(); }
