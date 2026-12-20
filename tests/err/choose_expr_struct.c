/* options: -std=gnu11 */
/* expect: the condition of '__builtin_choose_expr' must be an integer */
/* The condition is an integer constant expression. */
struct P { int x; } sp;
int v = __builtin_choose_expr(sp, 1, 2);
