/* expect: a parameter of type void must be the only one, with no name */
int (*fp)(int, void);                   /* in a function type that isn't a declaration's own */
