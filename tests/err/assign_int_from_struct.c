/* expect: the assignment mixes types that don't convert to each other */
struct S { int x; } s;
int i;
void f(void) { i = s; }
