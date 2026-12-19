/* expect: 'f' can't be variably modified at file scope */
int n;
int (*f(void))[n];              /* a function returning a pointer to a variable length array */
