/* expect: 'a' can't be variably modified at file scope */
/* In C, a function the program declares with GCC's name is no built-in, and its call no constant. */
int __builtin_constant_p(int);
int a[__builtin_constant_p(1) ? 1 : 2];
