/* expect: '.' needs a struct or union on its left */
struct T { int a[4]; };
unsigned long n = __builtin_offsetof(struct T, a.b);
