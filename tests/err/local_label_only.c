/* options: -std=gnu11 */
/* expect: expected a declaration or a statement after the labels, found '}' */
/* GCC wants something after the labels. */
void f(void) { __label__ out; }
