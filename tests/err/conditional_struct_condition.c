/* expect: the first operand of '?:' must be a scalar: a number or a pointer */
struct S { int x; } s;
int f(void) { return s ? 1 : 2; }
