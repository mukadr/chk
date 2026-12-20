/* expect: expected identifier, found '*' */
/* So is goto *. */
void f(void *p) { goto *p; }
