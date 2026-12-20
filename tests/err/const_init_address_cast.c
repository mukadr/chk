/* expect: the initialization of 'u' is not a constant, which an object of static storage duration needs */
/* In C an address cast to an integer is no address constant (C99 6.6p9), even one as wide as a pointer. */
int x;
static unsigned long u = (unsigned long)&x;
