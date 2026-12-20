/* expect: the assignment makes a pointer from an integer that is no null pointer constant */
int *p, i;
void f(void) { p = i; }
