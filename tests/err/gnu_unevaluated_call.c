/* options: -std=gnu11 */
/* expect: 'a' can't be variably modified at file scope */
/* In an array size only a ?: on __builtin_constant_p may have a call in the arm it doesn't take, as GCC has it. */
int f(void);
int a[1 ? 1 : f()];
