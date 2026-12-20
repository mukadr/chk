/* expect: the initialization of 'p' is not a constant, which an object of static storage duration needs */
int *gp;
int *p = gp;                            /* gp's value, not its address */
