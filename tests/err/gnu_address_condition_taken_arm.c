/* options: -std=gnu11 */
/* expect: the initialization of 'taken' is not a constant, which an object of static storage duration needs */
/* The arm taken must be a constant: (void *) 0 is false. */
extern int bad;
static int taken = (void *)0 ? 1 : bad;
