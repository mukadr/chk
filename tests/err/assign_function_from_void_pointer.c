/* expect: the assignment mixes pointers to different types */
int (*fp)(void);
void *v;
void f(void) { fp = v; }        /* a void * holds objects, not functions */
