/* expect: 'some' takes at least 2 arguments, not 1 */
int some(const char *fmt, int n, ...);
void f(void) { some("x"); }
