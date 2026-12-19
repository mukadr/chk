/* expect: 'a' can't be variably modified at file scope */
int a[(1, 2) + 1];              /* a comma makes no constant, even inside the size */
