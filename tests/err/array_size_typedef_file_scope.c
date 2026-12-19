/* expect: 'T' can't be variably modified at file scope */
int n;
typedef int T[n];
