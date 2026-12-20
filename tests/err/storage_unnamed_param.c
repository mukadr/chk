/* expect: a parameter with no name can't be declared 'static': a parameter takes only register */
int (*fp)(static int);                  /* in a function type that isn't a declaration's own */
