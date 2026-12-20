/* expect: 'p' has static or a qualifier in brackets, which only a parameter's outermost array can have */
void f(int (*p)[static 3]);             /* a pointer to an array, not an array */
