/* expect: expected expression, found '&&' */
/* Labels as values are GNU C's. */
void f(void) { void *p = &&out; out: ; }
