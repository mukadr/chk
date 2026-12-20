/* expect: 'f' has restrict on a type that is no pointer to an object, which C doesn't allow */
int (*restrict f)(void);                /* a pointer, but to a function */
