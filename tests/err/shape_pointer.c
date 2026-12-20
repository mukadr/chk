/* expect: 'p' is declared as a function returning an array, which C doesn't allow */
int (*p)(void)[3];                      /* a pointer to such a function */
