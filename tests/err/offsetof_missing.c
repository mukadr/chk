/* expect: 'z' is not a member of 'struct T' */
struct T { int x; };
unsigned long n = __builtin_offsetof(struct T, z);
