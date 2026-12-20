/* options: -std=gnu11 */
/* expect: the initialization of 'u' is not a constant, which an object of static storage duration needs */
/* An address may be moved by a constant, but not multiplied. */
int x;
static unsigned long u = (unsigned long)&x * 2;
