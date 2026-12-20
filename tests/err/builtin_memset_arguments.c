/* options: -std=gnu11 */
/* expect: '__builtin_memset' takes 3 arguments, not 2 */
/* The prototypes are checked as any other. */
void f(char *p) { __builtin_memset(p, 0); }
