/* expect: '?:' has pointers to different types */
int *p;
long *lp;
void f(void) { 1 ? p : lp; }
