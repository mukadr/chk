/* expect: the assignment mixes types that don't convert to each other */
int *p;
double d;
void f(void) { p = d; }
