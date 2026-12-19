/* expect: sizeof can't be applied to a function */
int f(void);
unsigned long n = sizeof f;     /* a function is not converted here: it has no size */
