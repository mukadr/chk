/* expect: the assignment mixes pointers to different types */
int (*pa)[3], (*pb)[4];
void f(void) { pa = pb; }
