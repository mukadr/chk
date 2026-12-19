/* expect: '?:' has pointers to different types */
int (*fp)(void);
void *v;
void f(void) { 1 ? fp : v; }    /* a void * can't hold a function pointer */
