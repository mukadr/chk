/* expect: the initialization of 'p' is not a constant, which an object of static storage duration needs */
int g, a[4];
int *p = &a[g];
