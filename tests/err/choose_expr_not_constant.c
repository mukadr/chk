/* options: -std=gnu11 */
/* expect: the condition of '__builtin_choose_expr' must be a constant */
/* What it chooses must be known as it is compiled. */
int f(int n)
{
    return __builtin_choose_expr(n, 1, 2);
}
