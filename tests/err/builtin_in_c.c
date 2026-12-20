/* expect: '__builtin_expect' undeclared */
/* GCC's built-ins are declared in GNU C only. */
int f(int x) { return __builtin_expect(x, 0); }
