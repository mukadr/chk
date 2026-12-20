/* options: -std=gnu11 */
/* expect: 'missing' undeclared */
/* The operand not chosen is checked too. */
int v = __builtin_choose_expr(1, 2, missing);
