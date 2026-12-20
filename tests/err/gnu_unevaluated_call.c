/* options: -std=gnu11 */
/* expect: 'a' can't be variably modified at file scope */
/* Only a ?: on __builtin_constant_p may have a call in the arm it doesn't take. */
int f(void);
int a[1 ? 1 : f()];
