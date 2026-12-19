/* expect: the second and third operands of '?:' have types that don't go together */
int *p;
void f(void) { 1 ? p : 1; }     /* 1 is no null pointer constant */
