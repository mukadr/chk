/* expect: '__label__' undeclared */
/* In C, __label__ is a name, as chk takes GCC's keywords (see step 211). */
void f(void) { __label__; }
