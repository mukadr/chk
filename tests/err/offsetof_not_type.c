/* expect: expected type, found 'p' */
int p;
unsigned long o = __builtin_offsetof(p, x);
