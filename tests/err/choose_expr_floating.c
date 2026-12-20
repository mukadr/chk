/* options: -std=gnu11 */
/* expect: the condition of '__builtin_choose_expr' must be an integer */
/* A floating constant is no integer constant expression either. */
int v = __builtin_choose_expr(1.0, 1, 2);
