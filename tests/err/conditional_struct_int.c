/* expect: the second and third operands of '?:' have types that don't go together */
struct S { int x; } s;
void f(void) { 1 ? s : 1; }
