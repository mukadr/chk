/* expect: argument 1 of the function called mixes pointers to different types */
int (*fp)(int *);
long *lp;
void f(void) { (*fp)(lp); }
