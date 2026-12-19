/* expect: lvalue required as unary '&' operand */
int f(void);
int *p;
void g(void) { p = &f(); }
