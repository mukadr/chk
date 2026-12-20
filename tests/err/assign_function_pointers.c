/* expect: the assignment mixes pointers to different types */
int (*fp)(void), (*fq)(int);
void f(void) { fp = fq; }
