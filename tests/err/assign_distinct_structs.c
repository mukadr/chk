/* expect: the assignment mixes types that don't convert to each other */
struct S { int x; } s;
struct T { int x; } t;
void f(void) { s = t; }         /* the same members, but two types */
