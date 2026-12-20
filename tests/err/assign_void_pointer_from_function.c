/* expect: the assignment mixes pointers to different types */
int (*fp)(void);
void *v;
void f(void) { v = fp; }
