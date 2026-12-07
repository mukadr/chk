/* expect: expected ')', found 'x' */
/* the name goes inside the declarator, before its suffixes: int *x[3] */
void f(int *[3] x);
