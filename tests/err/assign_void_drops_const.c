/* expect: the assignment drops the 'const' of what the pointer points to */
void *v;
const int *cp;
void f(void) { v = cp; }
