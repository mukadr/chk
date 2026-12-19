/* expect: '==' compares a pointer with an integer that is no null pointer constant */
int *p;
int f(void) { return p == 1 / 0 * 0; }  /* a division by zero makes no constant */
