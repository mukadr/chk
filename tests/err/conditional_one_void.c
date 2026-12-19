/* expect: the second and third operands of '?:' have types that don't go together */
void g(void);
void f(void) { 1 ? g() : 1; }
