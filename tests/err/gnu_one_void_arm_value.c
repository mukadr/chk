/* options: -std=gnu11 */
/* expect: the return uses the value of a void expression, which has none */
/* The whole is void, so it has no value to use. */
void v(void);
int c;
int f(void) { return c ? v() : 1; }
