/* expect: 'struct S' is incomplete here: it has no members yet */
struct S;
unsigned long n = __builtin_offsetof(struct S, x);
