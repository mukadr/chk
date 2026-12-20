/* expect: 'a' is declared as an array of arrays of unknown size, which C doesn't allow */
extern int a[3][];                      /* the outer size doesn't help: the inner one is what's missing */
