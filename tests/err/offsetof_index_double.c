/* expect: an index must be an integer */
struct T { int a[4]; };
unsigned long n = __builtin_offsetof(struct T, a[1.0]);
