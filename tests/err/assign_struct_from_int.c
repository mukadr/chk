/* expect: the assignment mixes types that don't convert to each other */
struct S { int x; } s;
void f(void) { s = 1; }
