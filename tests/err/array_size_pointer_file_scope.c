/* expect: 'p' can't be variably modified at file scope */
int n;
int (*p)[n];                    /* a pointer to a variable length array */
