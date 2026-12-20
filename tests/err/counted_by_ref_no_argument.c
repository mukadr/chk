/* options: -std=gnu11 */
/* expect: '__builtin_counted_by_ref' takes one argument */
/* And not nothing. */
void f(void) { __builtin_counted_by_ref(); }
