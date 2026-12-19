/* expect: '==' compares a pointer with an integer that is no null pointer constant */
int *p;
int f(void) { return p == (0, 0); }     /* a comma makes no constant */
