/* expect: the assignment mixes pointers to different types */
int *p;
long *lp;
void f(void) { p = lp; }
