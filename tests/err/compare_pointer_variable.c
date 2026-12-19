/* expect: '==' compares a pointer with an integer that is no null pointer constant */
int *p, i;
int f(void) { return p == i; }
