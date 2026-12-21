/* options: -std=gnu11 */
/* expect: the initialization of 'w' is not a constant, which an object of static storage duration needs */
/* A pointer variable's value is not known when the program is linked. */
int *ip;
static int w = ip ? 1 : 0;
