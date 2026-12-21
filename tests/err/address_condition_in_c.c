/* expect: the initialization of 'x' is not a constant, which an object of static storage duration needs */
/* In C an address is no arithmetic constant, so it can't be a condition in a static initializer (C99 6.6p8), though GCC folds it even there. */
static int x = "f" ? 1 : 0;
