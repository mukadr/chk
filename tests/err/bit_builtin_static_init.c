/* options: -std=gnu11 */
/* expect: the initialization of 'v' is not a constant, which an object of static storage duration needs */
/* Nor is it a constant initializer then. */
unsigned g;
static int v = __builtin_popcount(g);
