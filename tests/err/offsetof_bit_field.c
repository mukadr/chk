/* expect: offsetof can't be applied to a bit-field */
struct T { int x; int w : 3; };
unsigned long n = __builtin_offsetof(struct T, w);
