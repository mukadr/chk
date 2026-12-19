/* expect: offsetof needs a struct or union */
unsigned long n = __builtin_offsetof(int, x);
