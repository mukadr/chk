/* expect: the second and third operands of '?:' have types that don't go together */
struct S { int x; } s;
struct T { int x; } t;
void f(void) { 1 ? s : t; }
