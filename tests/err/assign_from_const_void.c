/* expect: the assignment drops the 'const' of what the pointer points to */
int *p;
const void *cv;
void f(void) { p = cv; }
