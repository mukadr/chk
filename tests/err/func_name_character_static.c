/* expect: the initialization of 'p' is not a constant, which an object of static storage duration needs */
/* __func__ is an address constant, but the value of one of its characters is no constant in C99's list, though GCC folds it, as it does "abc"[1]. */
void f(void) { static char p = __func__[0]; }
