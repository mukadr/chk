/* expect: '__builtin_choose_expr' undeclared */
/* __builtin_choose_expr is GNU C's: in C it is a name, as any other. */
int v = __builtin_choose_expr(1, 2, 3);
