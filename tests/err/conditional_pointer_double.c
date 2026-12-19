/* expect: the second and third operands of '?:' have types that don't go together */
int *p;
double d;
void f(void) { 1 ? p : d; }
