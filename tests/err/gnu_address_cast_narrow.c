/* options: -std=gnu11 */
/* expect: the initialization of 'i' is not a constant, which an object of static storage duration needs */
/* An int is narrower than a pointer on x86_64: the address doesn't fit. */
int x;
static int i = (int)&x;
