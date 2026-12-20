/* expect: 'takes' takes 1 argument, not 2 */
void takes(int *p);
int *p;
void f(void) { takes(p, p); }
