/* expect: only an array can be indexed in offsetof */
struct T { int x; };
unsigned long n = __builtin_offsetof(struct T, x[1]);
