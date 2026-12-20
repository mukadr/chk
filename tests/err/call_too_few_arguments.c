/* expect: 'takes' takes 1 argument, not 0 */
void takes(int *p);
void f(void) { takes(); }
