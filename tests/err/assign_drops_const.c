/* expect: the assignment drops the 'const' of what the pointer points to */
int *p;
const int *cp;
void f(void) { p = cp; }
